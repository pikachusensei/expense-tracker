#include "ExpenseRepoPg.h"

ExpenseRepoPg::ExpenseRepoPg(pqxx::connection* c) {
    this->conn = c;
}

ExpenseRepoPg::~ExpenseRepoPg() = default;

void ExpenseRepoPg::save(Expense& expense) {
    pqxx::work txn(*conn);

    txn.exec_params(
        "INSERT INTO expenses (id, group_id, paid_by, amount, description) "
        "VALUES ($1, $2, $3, $4, $5)",
        expense.get_expense_id(),
        expense.get_group_id(),
        expense.get_user_id(),
        expense.get_amount(),
        expense.get_description()
    );

    txn.commit();
}
