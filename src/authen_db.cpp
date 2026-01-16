#include "../include/authen_db.h"
#include <iostream>
#include <sqlite3.h>

char authen_string_create[] = "CREATE TABLE if not EXISTS Authen( "
                              "id INTEGER PRIMARY KEY  AUTOINCREMENT,"
                              "uni_name TEXT, "
                              "uni_extension TEXT);";

authen_db::authen_db()
    : data_base("authen.db", authen_string_create) {}

void authen_db::authen_add(const std::string &uni, const std::string &ext) {
    const char *sql = "INSERT INTO  Authen(uni_name,uni_extension)"
                	"VALUES (?, ?);";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
	std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(m_db)
	    << std::endl;
	return;
    }

    sqlite3_bind_text(stmt, 1, uni.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, ext.c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
	std::cerr << "Failed to execute statement: " << sqlite3_errmsg(m_db)
	    << std::endl;
    }
    sqlite3_finalize(stmt);
}
