#pragma once
#include <pqxx/pqxx>
#include "../../Service_layer.h"

class UserRepoPg : public UserRepository {
private:
    pqxx::connection* conn;

public:
    UserRepoPg(pqxx::connection* c);
    bool exists_by_id(int user_id) override;
    bool exists_by_email(string email) override;
    User find_by_id(int user_id) override;
    void save(User user) override;
    ~UserRepoPg() override;
};
