#include <iostream>
#include <pqxx/pqxx>

#include "db/postgres/UserRepoPg.h"
#include "db/postgres/GroupRepoPg.h"
#include "db/postgres/GroupMemberRepoPg.h"
#include "db/postgres/ExpenseRepoPg.h"
#include "db/postgres/ExpenseSplitRepoPg.h"
#include "db/postgres/BalanceRepoPg.h"
#include "Service_layer.h"

using namespace std;

int main() {
    try {
        // 1️⃣ Connect to DB
        pqxx::connection conn(
            "dbname=splitwise user=splitwise_user "
            "password=splitwise_pass host=localhost port=5432"
        );

        cout << "DB connected\n";

        // 2️⃣ Setup repo + service
        // UserRepository* userRepo = new UserRepoPg(&conn);
        // UserService userService(userRepo);

        // // 3️⃣ Create user
        // userService.create_user(4, "test5@mail.com", "Shreyansh");

        // cout << "User created\n";

        // // 4️⃣ Fetch user
        // User user = userRepo->find_by_id(1);

        // cout << "Fetched user:\n";
        // cout << user.get_id() << " "
        //      << user.get_email() << " "
        //      << user.get_name() << endl;

        // GroupRepository* groupRepo = new GroupRepoPg(&conn);
        // GroupService groupService(groupRepo);

        // groupService.create_group(2, "Trip to bgkr");

        // Group group = groupRepo->find_by_id(1);
        // cout << "Group: " << group.get_id() << " " << group.get_name() << endl;


        // GroupMemberRepository* gmRepo = new GroupMemberRepoPg(&conn);
        // GroupMemberService gmService(userRepo, groupRepo, gmRepo);

        // // add user to group
        // gmService.addUserToGroup(2, 1);
        // cout << "User added to group\n";

        // // check membership
        // bool isMember = gmRepo->isMember(1, 2);
        // cout << "Is member? " << isMember << endl;

        // // list users in group
        // auto users = gmRepo->findUsersByGroup(1);
        // cout << "Users in group: ";
        // for (int uid : users) cout << uid << " ";
        // cout << endl;


        // ExpenseRepository* expenseRepo = new ExpenseRepoPg(&conn);

        // // create an expense
        // Expense expense(
        //     2,      // expense_id
        //     1,      // group_id
        //     2,      // paid_by user_id
        //     1000,   // amount
        //     "Hotel booking"
        // );

        // expenseRepo->save(expense);

        // cout << "Expense saved\n";

        // ExpenseSplitRepository* splitRepo = new ExpenseSplitRepoPg(&conn);

        // vector<Expense_Split> splits;
        // splits.push_back(Expense_Split(1, 2, 500, SPLIT_TYPE::EQUAL));
        // splits.push_back(Expense_Split(1, 3, 500, SPLIT_TYPE::EQUAL));

        // splitRepo->save_all(splits);

        // cout << "Expense splits saved\n";

        BalanceRepository* balanceRepo = new BalanceRepoPg(&conn);

        // user 3 owes user 2 ₹500
        balanceRepo->upsert_balance(3, 2, 1, 500);
        cout << "Balance inserted\n";

        // check balance
        int bal = balanceRepo->show_balance(3, 2, 1);
        cout << "Balance 3 -> 2 = " << bal << endl;

        // settle ₹200
        balanceRepo->update_balance(3, 2, 1, bal - 200);
        cout << "Balance updated\n";

        // check again
        cout << "Balance now = "
             << balanceRepo->show_balance(3, 2, 1) << endl;

        // full settle
        balanceRepo->delete_balance(3, 2, 1);
        cout << "Balance cleared\n";

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
