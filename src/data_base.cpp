#include "../include/data_base.h"
#include<iostream>

data_base::data_base(const std::string& name,const char *req) :m_data_base_name(name) {
    if (sqlite3_open(name.c_str(), &m_db)!=SQLITE_OK){
        std::cerr<<sqlite3_errmsg(m_db);
    }
    create_tables_if_needed(req);
}

data_base::~data_base() {
    if ( sqlite3_close(m_db)){
        std::cerr<<sqlite3_errmsg(m_db);
    }
}


void data_base::create_tables_if_needed(const char * req) {
    char* error_message;
    if (sqlite3_exec(m_db, req, nullptr, nullptr, &error_message) != SQLITE_OK) {
        std::cerr << "Error creating tables: " << error_message << std::endl;
        sqlite3_free(error_message);
    }
}

sqlite3* data_base::get_db() const{
    return m_db;
}
