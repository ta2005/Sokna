#ifndef USER_DB_H
#define USER_DB_H

#include "data_base.h"

class  user_db : public data_base{
    public :
        user_db();
	    void user_add(const std::string& name,const std::string& email,sqlite3* db);
};

#endif
