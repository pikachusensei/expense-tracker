#pragma once
#include <pqxx/pqxx>
#include "../../Service_layer.h"

class ExpenseRepoPg : public ExpenseRepository {
private:
    pqxx::connection* conn;

public:
    ExpenseRepoPg(pqxx::connection* c);
    ~ExpenseRepoPg() override;

    void save(Expense& expense) override;
};
