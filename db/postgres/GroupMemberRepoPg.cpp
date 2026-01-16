#include "GroupMemberRepoPg.h"

GroupMemberRepoPg::GroupMemberRepoPg(pqxx::connection* c) {
    this->conn = c;
}

GroupMemberRepoPg::~GroupMemberRepoPg() = default;

bool GroupMemberRepoPg::isMember(int groupId, int userId) {
    pqxx::work txn(*conn);
    auto r = txn.exec_params(
        "SELECT 1 FROM group_members WHERE group_id = $1 AND user_id = $2",
        groupId,
        userId
    );
    return !r.empty();
}

void GroupMemberRepoPg::save(Group_Member member) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "INSERT INTO group_members (group_id, user_id) VALUES ($1, $2)",
        member.get_grp_id(),
        member.get_user_id()
    );

    txn.commit();
}

vector<int> GroupMemberRepoPg::findUsersByGroup(int groupId) {
    pqxx::work txn(*conn);
    auto r = txn.exec_params(
        "SELECT user_id FROM group_members WHERE group_id = $1",
        groupId
    );

    vector<int> users;
    for (auto row : r) {
        users.push_back(row["user_id"].as<int>());
    }

    return users;
}

vector<int> GroupMemberRepoPg::findGroupsByUser(int userId) {
    pqxx::work txn(*conn);
    auto r = txn.exec_params(
        "SELECT group_id FROM group_members WHERE user_id = $1",
        userId
    );

    vector<int> groups;
    for (auto row : r) {
        groups.push_back(row["group_id"].as<int>());
    }
    return groups;
}
