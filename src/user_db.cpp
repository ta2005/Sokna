#include "../include/user_db.h"
#include <iostream>
#include <algorithm>
#include <regex>

char user_string_create[] = "CREATE TABLE if not EXISTS User( "
                            "id INTEGER PRIMARY KEY  AUTOINCREMENT,"
                            "name TEXT, "
                            "email TEXT); ";
user_db::user_db() : data_base("user.db", user_string_create) {}

const char *validate_email(const std::string &email) {
    const std::regex pattern( "(\\w+)(\\.|_)?(\\w*)@(\\w+)(\\.(\\w+))+");
    if (!std::regex_match(email,pattern)){
        return nullptr;
    }
    auto at = std::find(email.begin(), email.end(), '@');
    return (at-email.begin())+email.c_str()+1;
}

bool check_user_in_auth(const std::string &email,sqlite3 *m_db) {

  const char *pos = validate_email(email);
  if (!pos) {
      return false;
  }
  const char *check_text = "SELECT 1 FROM Authen "
                           "WHERE Authen.full_extension = ? "
                           "LIMIT 1;";
  sqlite3_stmt *stmt;
  if (sqlite3_prepare_v2(m_db, check_text, -1, &stmt, NULL) != SQLITE_OK) {
    std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(m_db)
              << std::endl;
    return false;
  }
  sqlite3_bind_text(stmt, 1,pos, -1, SQLITE_TRANSIENT);
  if (sqlite3_step(stmt) != SQLITE_ROW) {
      sqlite3_finalize(stmt);
      return false;
  }
  sqlite3_finalize(stmt);
  return true;
}

void user_db::user_add(const std::string &user, const std::string &email,sqlite3* db) {
    if (!check_user_in_auth(email, db)) {
        std::cout << "the user is not in a registered univeristy" << '\n';
        return;
    }

    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO User(name,email)"
        "VALUES (?, ?);";
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(m_db)
            << std::endl;
        return;
    }
    sqlite3_bind_text(stmt, 1, user.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, email.c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "Failed to execute statement: " << sqlite3_errmsg(m_db)
            << std::endl;
    }
    sqlite3_finalize(stmt);
}
