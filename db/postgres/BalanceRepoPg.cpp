#include "BalanceRepoPg.h"

// constructor
BalanceRepoPg::BalanceRepoPg(pqxx::connection* c) {
    this->conn = c;
}

// destructor
BalanceRepoPg::~BalanceRepoPg() = default;

// insert or increment balance
void BalanceRepoPg::upsert_balance(int from_user,
                                   int to_user,
                                   int g_id,
                                   int amount) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "INSERT INTO balances (from_user, to_user, group_id, amount) "
        "VALUES ($1, $2, $3, $4) "
        "ON CONFLICT (from_user, to_user, group_id) "
        "DO UPDATE SET amount = balances.amount + EXCLUDED.amount",
        from_user,
        to_user,
        g_id,
        amount
    );

    txn.commit();
}

// fetch current balance
int BalanceRepoPg::show_balance(int from_user,
                                int to_user,
                                int g_id) {
    pqxx::work txn(*conn);

    pqxx::result r = txn.exec_params(
        "SELECT amount FROM balances "
        "WHERE from_user = $1 AND to_user = $2 AND group_id = $3",
        from_user,
        to_user,
        g_id
    );

    if (r.empty()) {
        return 0;
    }

    return r[0]["amount"].as<int>();
}

// update balance directly
void BalanceRepoPg::update_balance(int from_user,
                                   int to_user,
                                   int g_id,
                                   int amount) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "UPDATE balances SET amount = $4 "
        "WHERE from_user = $1 AND to_user = $2 AND group_id = $3",
        from_user,
        to_user,
        g_id,
        amount
    );

    txn.commit();
}

// delete balance entry
void BalanceRepoPg::delete_balance(int from_user,
                                   int to_user,
                                   int g_id) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "DELETE FROM balances "
        "WHERE from_user = $1 AND to_user = $2 AND group_id = $3",
        from_user,
        to_user,
        g_id
    );

    txn.commit();
}

vector<Balance> BalanceRepoPg::find_by_group(int group_id) {
    pqxx::work txn(*conn);

    pqxx::result r = txn.exec_params(
        "SELECT from_user, to_user, amount, group_id "
        "FROM balances WHERE group_id = $1",
        group_id
    );


    vector<Balance> res;
    for (auto row : r) {
        res.emplace_back(
            row["from_user"].as<int>(),
            row["to_user"].as<int>(),
            row["amount"].as<int>(),
            row["group_id"].as<int>()
        );
    }
    return res;
}

