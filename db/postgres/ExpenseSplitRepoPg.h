#pragma once
#include <pqxx/pqxx>
#include "../../Service_layer.h"

class ExpenseSplitRepoPg : public ExpenseSplitRepository {
private:
    pqxx::connection* conn;

public:
    ExpenseSplitRepoPg(pqxx::connection* c);
    ~ExpenseSplitRepoPg() override;

    void save_all(vector<Expense_Split>& splits) override;
};
