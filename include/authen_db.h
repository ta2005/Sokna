#ifndef AUTHEN_DB_H
#define AUTHEN_DB_H
#include "data_base.h"

class authen_db : public data_base {
    public:
	authen_db();
	void authen_add(const std::string& uni,const std::string& ext);
};

#endif
