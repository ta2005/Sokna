#ifndef DATA_BASE_H
#define DATA_BASE_H

#include <sqlite3.h>
#include <string>

class data_base {
    protected :
	std::string m_data_base_name;
	sqlite3* m_db;

    public :
    sqlite3* get_db() const;
	data_base(const std::string& name,const char * req);
	~data_base();
	int add_element(const char* request);
	void create_tables_if_needed(const char *) ;
};

#endif
