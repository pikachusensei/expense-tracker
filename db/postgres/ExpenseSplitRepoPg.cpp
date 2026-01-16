#include "ExpenseSplitRepoPg.h"

ExpenseSplitRepoPg::ExpenseSplitRepoPg(pqxx::connection* c) {
    this->conn = c;
}

ExpenseSplitRepoPg::~ExpenseSplitRepoPg() = default;

void ExpenseSplitRepoPg::save_all(vector<Expense_Split>& splits) {
    pqxx::work txn(*conn);

    for (auto& s : splits) {
        txn.exec_params(
            "INSERT INTO expense_splits (expense_id, user_id, amount, split_type) "
            "VALUES ($1, $2, $3, $4)",
            s.get_expense_id(),
            s.get_user_id(),
            s.get_split_amount(),
            "EQUAL"   // for now
        );
    }

    txn.commit();
}
