#pragma once
#include <pqxx/pqxx>
#include "../../Service_layer.h"

class GroupRepoPg : public GroupRepository {
private:
    pqxx::connection* conn;

public:
    GroupRepoPg(pqxx::connection* c);
    ~GroupRepoPg() override;

    // bool exists_by_id(int group_id) override;
    Group find_by_id(int group_id) override;
    int save_and_return_id(const string& name) override;
    // void save(Group group) override;
};
