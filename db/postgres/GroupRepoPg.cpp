#include "GroupRepoPg.h"

GroupRepoPg::GroupRepoPg(pqxx::connection* c) {
    this->conn = c;
}

GroupRepoPg::~GroupRepoPg() = default;

// bool GroupRepoPg::exists_by_id(int group_id) {
//     pqxx::work txn(*conn);
//     auto r = txn.exec_params(
//         "SELECT 1 FROM groups WHERE id = $1",
//         group_id
//     );
//     return !r.empty();
// }

// Group GroupRepoPg::find_by_id(int group_id) {
//     pqxx::work txn(*conn);
//     auto r = txn.exec_params(
//         "SELECT id, name FROM groups WHERE id = $1",
//         group_id
//     );

//     if (r.empty()) {
//         throw runtime_error("Group not found");
//     }

//     return Group(
//         r[0]["id"].as<int>(),
//         r[0]["name"].as<string>()
//     );
// }

int GroupRepoPg::save_and_return_id(string name) {
    pqxx::work txn(*conn);

    pqxx::result r = txn.exec_params(
        "INSERT INTO groups (name) VALUES ($1) RETURNING id",
        name
    );

    txn.commit();

    return r[0]["id"].as<int>();   // SERIAL-generated id
}

Group GroupRepoPg::find_by_id(int group_id) {
    pqxx::work txn(*conn);

    pqxx::result r = txn.exec_params(
        "SELECT id, name FROM groups WHERE id = $1",
        group_id
    );

    if (r.empty()) {
        throw runtime_error("Group not found");
    }

    return Group(
        r[0]["id"].as<int>(),
        r[0]["name"].as<string>()
    );
}