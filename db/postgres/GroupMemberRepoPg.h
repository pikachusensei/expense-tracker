#pragma once
#include <pqxx/pqxx>
#include "../../Service_layer.h"

class GroupMemberRepoPg : public GroupMemberRepository {
private:
    pqxx::connection* conn;

public:
    GroupMemberRepoPg(pqxx::connection* c);
    ~GroupMemberRepoPg() override;
    vector<int> findGroupsByUser(int userId) override;
    bool isMember(int groupId, int userId) override;
    void save(Group_Member member) override;
    vector<int> findUsersByGroup(int groupId) override;
};
