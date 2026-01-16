#include "UserRepoPg.h"

UserRepoPg::UserRepoPg(pqxx::connection* c) {
    this->conn = c;
}

UserRepoPg::~UserRepoPg() = default;


bool UserRepoPg::exists_by_email(string email) {
    pqxx::work txn(*conn);
    pqxx::result r =
        txn.exec_params(
            "SELECT 1 FROM users WHERE email = $1",
            email
        );
    return !r.empty();
}

bool UserRepoPg::exists_by_id(int user_id) {
    pqxx::work txn(*conn);
    pqxx::result r =
        txn.exec_params(
            "SELECT 1 FROM users WHERE id = $1",
            user_id
        );
    return !r.empty();
}


User UserRepoPg::find_by_id(int user_id) {
    pqxx::work txn(*conn);
    pqxx::result r =
        txn.exec_params(
            "SELECT id, email, name FROM users WHERE id = $1",
            user_id
        );

    if (r.empty()) {
        throw runtime_error("User not found");
    }

    return User(
        r[0]["id"].as<int>(),
        r[0]["email"].as<string>(),
        r[0]["name"].as<string>()
    );
}

void UserRepoPg::save(User user) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "INSERT INTO users (id, email, name) "
        "VALUES ($1, $2, $3) "
        "ON CONFLICT (id) DO UPDATE "
        "SET email = EXCLUDED.email, "
        "name = EXCLUDED.name",
        user.get_id(),
        user.get_email(),
        user.get_name()
    );

    txn.commit();
}
