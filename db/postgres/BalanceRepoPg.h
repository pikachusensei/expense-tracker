#pragma once

#include <pqxx/pqxx>
#include "../../Service_layer.h"

class BalanceRepoPg : public BalanceRepository {
private:
    pqxx::connection* conn;

public:
    // constructor
    BalanceRepoPg(pqxx::connection* c);

    // destructor
    ~BalanceRepoPg() override;

    vector<Balance> find_by_group(int group_id) override;


    void upsert_balance(int from_user,int to_user,int g_id,int amount) override;

    int show_balance(int from_user,int to_user,int g_id) override;

    void update_balance(int from_user,int to_user,int g_id,int amount) override;

    void delete_balance(int from_user,int to_user,int g_id) override;
};
