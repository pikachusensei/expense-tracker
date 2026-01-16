#include <iostream>
#include <pqxx/pqxx>
#include<cctype>
#include<stdexcept>>

#include "external/httplib.h"
#include "Service_layer.h"

// Postgres repos
#include "db/postgres/UserRepoPg.h"
#include "db/postgres/GroupRepoPg.h"
#include "db/postgres/GroupMemberRepoPg.h"
#include "db/postgres/ExpenseRepoPg.h"
#include "db/postgres/ExpenseSplitRepoPg.h"
#include "db/postgres/BalanceRepoPg.h"

using namespace std;

/* ----------------- naive JSON helpers ----------------- */
string extract(const string& body, const string& key) {
    auto pos = body.find(key);
    if (pos == string::npos)
        throw runtime_error("Missing field: " + key);

    pos = body.find(":", pos);
    if (pos == string::npos)
        throw runtime_error("Invalid JSON for key: " + key);

    pos = body.find("\"", pos);
    if (pos == string::npos)
        throw runtime_error("Invalid JSON for key: " + key);

    pos++; // move after opening quote
    auto end = body.find("\"", pos);
    if (end == string::npos)
        throw runtime_error("Invalid JSON for key: " + key);

    return body.substr(pos, end - pos);
}

int extract_int(const string& body, const string& key) {
    auto pos = body.find(key);
    if (pos == string::npos)
        throw runtime_error("Missing field: " + key);

    pos = body.find(":", pos);
    if (pos == string::npos)
        throw runtime_error("Invalid JSON for key: " + key);

    pos++; // after ':'

    // skip spaces
    while (pos < body.size() && isspace(body[pos])) pos++;

    size_t end = pos;
    while (end < body.size() && isdigit(body[end])) end++;

    if (pos == end)
        throw runtime_error("Invalid integer for key: " + key);

    string num = body.substr(pos, end - pos);

    // DEBUG (temporary)
    cout << "Parsed int for key [" << key << "] = " << num << endl;

    return stoi(num);
}
int main() {
    try {
        cout << "SERVER VERSION: 2026-01-16-REGISTER-NO-ID\n";

        cout << "Starting API server...\n";

        // DB
        pqxx::connection conn(
            "dbname=splitwise user=splitwise_user "
            "password=splitwise_pass host=localhost port=5432"
        );
        cout << "DB connected\n";

        // Repositories
        UserRepository* userRepo = new UserRepoPg(&conn);
        GroupRepository* groupRepo = new GroupRepoPg(&conn);
        GroupMemberRepository* groupMemberRepo = new GroupMemberRepoPg(&conn);
        ExpenseRepository* expenseRepo = new ExpenseRepoPg(&conn);
        ExpenseSplitRepository* splitRepo = new ExpenseSplitRepoPg(&conn);
        BalanceRepository* balanceRepo = new BalanceRepoPg(&conn);

        // Services
        UserService userService(userRepo);
        GroupService groupService(groupRepo);
        GroupMemberService groupMemberService(
            userRepo, groupRepo, groupMemberRepo
        );
        ExpenseService expenseService(
            userRepo, groupRepo, groupMemberRepo,
            expenseRepo, splitRepo, balanceRepo
        );

        // HTTP Server
        httplib::Server server;

        /* ================= CORS FIX ================= */

        // Allow browser requests
        server.set_default_headers({
            {"Access-Control-Allow-Origin", "*"},
            {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
            {"Access-Control-Allow-Headers", "Content-Type"}
        });

        // Handle preflight (OPTIONS) requests
        server.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
            res.status = 200;
        });

        server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
            res.set_content("OK\n", "text/plain");
        });

        //register
        server.Post("/users", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                cout << "RAW BODY: " << req.body << endl;

                // int id = extract_int(req.body, "id");
                string email = extract(req.body, "email");
                string name = extract(req.body, "name");

                userService.create_user(email, name);

                res.status = 201;
                res.set_content("User created\n", "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });

        // GET USER BY EMAIL
        server.Get("/users/by-email", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                if (!req.has_param("email")) {
                    throw runtime_error("Missing email param");
                }
            
                string email = req.get_param_value("email");
            
                // find user by scanning DB (via repo)
                // we already know email is unique
                pqxx::work txn(conn);
                auto r = txn.exec_params(
                    "SELECT id, email, name FROM users WHERE email = $1",
                    email
                );
            
                if (r.empty()) {
                    res.status = 404;
                    res.set_content("User not found", "text/plain");
                    return;
                }
                int id = r[0]["id"].as<int>();
                string user_email = r[0]["email"].as<string>();
                string name = r[0]["name"].as<string>();
                
                string response =
                    "{"
                        "\"id\": " + to_string(id) + ", "
                        "\"email\": \"" + user_email + "\", "
                        "\"name\": \"" + name + "\""
                    "}";
            
                res.set_content(response, "application/json");
            }
            catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });
        //all groups user belong to
        server.Get(R"(/users/(\d+)/groups)", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                int userId = stoi(req.matches[1]);
            
                auto groupIds = groupMemberRepo->findGroupsByUser(userId);
            
                string output;
                for (int gid : groupIds) {
                    Group g = groupRepo->find_by_id(gid);
                    output += to_string(g.get_id()) + "," + g.get_name() + "\n";
                }
            
                res.set_content(output, "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });



        //create group 
        server.Post("/groups", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                cout << "BODY: " << req.body << endl;

                // int id = extract_int(req.body, "id");
                int creatorId = extract_int(req.body, "creator_id");
                string name = extract(req.body, "name");
            
                // create group
                int group_id=groupService.create_group(name);
            
                //add creator as member
                groupMemberService.addUserToGroup(creatorId, group_id);
            
                res.status = 201;
                res.set_content("Group created with id: " + to_string(group_id) + "\n", "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });


        //add user to group
        server.Post(R"(/groups/(\d+)/users)", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                int groupId = stoi(req.matches[1]);
                int userId = extract_int(req.body, "user_id");

                groupMemberService.addUserToGroup(userId, groupId);

                res.status = 201;
                res.set_content("User added to group\n", "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });

        //expenses
        server.Post("/expenses", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                int expenseId = extract_int(req.body, "expense_id");
                int groupId = extract_int(req.body, "group_id");
                int paidBy = extract_int(req.body, "paid_by");
                int amount = extract_int(req.body, "amount");

                vector<int> users = groupMemberRepo->findUsersByGroup(groupId);

                expenseService.add_expense(
                    expenseId, groupId, paidBy,
                    amount, users, SPLIT_TYPE::EQUAL
                );

                res.status = 201;
                res.set_content("Expense added\n", "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });

        //settle
        server.Post("/settle", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                int from = extract_int(req.body, "from_user");
                int to = extract_int(req.body, "to_user");
                int amount = extract_int(req.body, "amount");
                int groupId = extract_int(req.body, "group_id");

                expenseService.settle(from, to, amount, groupId);

                res.status = 200;
                res.set_content("Balance settled\n", "text/plain");
            } catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });

        server.Get(R"(/groups/(\d+)/balances)", [&](const httplib::Request& req, httplib::Response& res) {
            try {
                int groupId = stoi(req.matches[1]);

                auto balances = expenseService.get_group_balances(groupId);

                if (balances.empty()) {
                    res.set_content("No balances\n", "text/plain");
                    return;
                }

                string output;
                for (auto& b : balances) {
                    output +=
                        "User " + to_string(b.get_from_user()) +
                        " owes User " + to_string(b.get_to_user()) +
                        " : " + to_string(b.get_amount()) + "\n";
                }

                res.set_content(output, "text/plain");
            }
            catch (const exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });

        cout << "Server running on port 8080\n";
        server.listen("0.0.0.0", 8080);
    }
    catch (const exception& e) {
        cerr << "Fatal error: " << e.what() << endl;
    }

    return 0;
}
