// #include<bits/stdc++.h>
#pragma once

#include<string>
#include<vector>
using namespace std;
//MCP Serber to regex the repo----
class User{
    int user_id;
    string email;
    string name;

    public:

    User(int id,string e,string n){
        this->user_id=id;
        this->email=e;
        this->name=n;
    }

    int get_id(){
        return user_id;
    }
    string get_name(){
        return name;
    }
    string get_email(){
        return email;
    }

        //should be in service not in entity

    void change_email(string new_email){
        //check if the new email aready exist via repo layer db call------todo
        email=new_email;
    }

};

class Group{
    int group_id;
    string group_name;
    //date to add-----------todo
    
    public:
    Group(int id,string name){
        this->group_id=id;
        this->group_name=name;
    }

    int get_id(){
        return group_id;
    }
    string get_name(){
        return group_name;
    }
    // void change_name(string new_name){
    //     //check if the new email aready exist via repo layer db call------todo
    //     group_name=new_name;
    // }

};

class Group_Member{
    int group_id;
    int user_id;
    //date joined at ----------todo

    public:
    Group_Member(int gid,int uid){
        this->group_id=gid;
        this->user_id=uid;
    }

    int get_grp_id(){
        return group_id;
    }

    int get_user_id(){
        return user_id;
    }

};


class Expense{
    int expense_id;
    int group_id;
    int user_id;
    int amount;
    time_t created_at;
    string description;

    public:
    Expense(int eid,int gid,int uid,int amount,string desc){
        this->expense_id=eid;
        this->group_id=gid;
        this->user_id=uid;
        this->amount=amount;
        this->description=desc;
    }

    int get_expense_id(){
        return expense_id;
    }
    int get_group_id(){
        return group_id;
    }
    int get_user_id(){
        return user_id;
    }
    int get_amount(){
        return amount;
    }
    string get_description(){
        return description;
    }

};

enum class SPLIT_TYPE{
    EQUAL,
    EXACT,
    PERCENTAGE,
};

class Expense_Split{
    int expense_id;
    int user_id;
    int split_amount;
    SPLIT_TYPE Split_type;

    public:
    Expense_Split(int eid,int uid,int sa,SPLIT_TYPE st){
        this->expense_id=eid;
        this->user_id=uid;
        this->split_amount=sa;
        this->Split_type=st;
    }

    int get_expense_id(){
        return expense_id;
    }
    int get_user_id(){
        return user_id;
    }
    int get_split_amount(){
        return split_amount;
    }
    SPLIT_TYPE get_split_type(){
        return Split_type;
    }

};

class Balance{
    int from_user_id;
    int to_user_id;
    int amount;
    int group_id;

    public:
    Balance(int fuid,int tuid,int amt,int gid){
        this->from_user_id=fuid;
        this->to_user_id=tuid;
        this->amount=amt;
        this->group_id=gid;
    }

    int get_from_user(){
        return from_user_id; 
    }
    int get_to_user(){
        return to_user_id;
    }
    int get_amount(){
        return amount;
    }

};


class UserRepository{
    public:
    virtual bool exists_by_email(string email)=0;   //for now used for checking if unique email exists or not
    virtual bool exists_by_id(int user_id)=0;       //for now used for grup memeber checking
    virtual User find_by_id(int user_id)=0;         //for now used for searching for the user and make the changes(like change mail)

    virtual void save(User user)=0;

    virtual ~UserRepository() = default;

    
};

class UserService{
    UserRepository* user_repo;

    public:
    UserService(UserRepository* u){
        this->user_repo=u;
    }

    void create_user(int user_id,string email,string name){
        if(user_repo->exists_by_email(email)){
            throw runtime_error("Email already exists");
        }
        User user(email,name);
        
        user_repo->save(user);
    }

    //change email
    void change_email(int user_id,string new_email){
        if(user_repo->exists_by_email(new_email)){
            // cout<<"Email already exists";
            throw runtime_error("Email exists");
        }
        //else we need to find user first then access its old mail to change to new one
        User user=user_repo->find_by_id(user_id);

        user.change_email(new_email);
        
        user_repo->save(user);
    }
};

class GroupRepository{
    public:
    virtual Group find_by_id(int group_id)=0;
    // virtual void save(Group group)=0;
    // virtual bool exists_by_id(int group_id)=0;
    virtual int save_and_return_id(const string& name) = 0;
    virtual ~GroupRepository() = default;
};

class GroupService{
    GroupRepository* grp_repo;

    public:
    GroupService(GroupRepository* g){
        this->grp_repo=g;
    }

    int create_group(const string& group_name) {
        return grp_repo->save_and_return_id(group_name);
    }

    //change name of the group
    // void change_name(int group_id,string new_name){
    //     if(!grp_repo->exists_by_id(group_id)){
    //         throw runtime_error("Group not exisits");
    //     }

    //     Group group=grp_repo->find_by_id(group_id);
    //     group.change_name(new_name);

    //     grp_repo->save(group);
    // }
};

class GroupMemberRepository {
public:
    virtual bool isMember(int groupId, int userId) = 0;
    virtual void save(Group_Member member) = 0;
    virtual vector<int> findUsersByGroup(int groupId) = 0;
    virtual vector<int> findGroupsByUser(int userId) = 0;// to find all groups in which user is

    virtual ~GroupMemberRepository() = default;

};


class GroupMemberService {
private:
    UserRepository* userRepo;
    GroupRepository* groupRepo;
    GroupMemberRepository* groupMemberRepo;

public:
    GroupMemberService(UserRepository* u,
                       GroupRepository* g,
                       GroupMemberRepository* gm)
        : userRepo(u), groupRepo(g), groupMemberRepo(gm) {}

    void addUserToGroup(int userId, int groupId) {
        if (!userRepo->exists_by_id(userId)) {
            throw runtime_error("User does not exist");
        }

        if (!groupRepo->exists_by_id(groupId)) {
            throw runtime_error("Group does not exist");
        }

        if (groupMemberRepo->isMember(groupId, userId)) {
            throw runtime_error("User already in group");
        }

        Group_Member member(groupId, userId);
        groupMemberRepo->save(member);
    }
};


class ExpenseRepository {
public:
    virtual void save(Expense& expense) = 0;
    virtual ~ExpenseRepository() = default;
};

class ExpenseSplitRepository {
public:
    virtual void save_all(vector<Expense_Split>& splits) = 0;
    virtual ~ExpenseSplitRepository() = default;
};

class BalanceRepository {
public:
    virtual void upsert_balance(int from_user, int to_user, int g_id,int amount) = 0;      //who owes how much to whom
    virtual int show_balance(int from_user,int to_user,int g_id)=0;
    virtual void update_balance(int from_user,int to_user,int g_id,int amount)=0;
    virtual void delete_balance(int from_user,int to_user,int g_id)=0;
    virtual vector<Balance> find_by_group(int group_id) = 0;
    virtual ~BalanceRepository() = default;
};

class ExpenseService {
    UserRepository* user_repo;
    GroupRepository* group_repo;
    GroupMemberRepository* group_member_repo;
    ExpenseRepository* expense_repo;
    ExpenseSplitRepository* expense_split_repo;
    BalanceRepository* balance_repo;

public:
    ExpenseService(UserRepository* u,GroupRepository* g,GroupMemberRepository* gm,ExpenseRepository* e,ExpenseSplitRepository* es,BalanceRepository* b) {
        this->user_repo = u;
        this->group_repo = g;
        this->group_member_repo = gm;
        this->expense_repo = e;
        this->expense_split_repo = es;
        this->balance_repo = b;
    }

    void add_expense(int e_id,int g_id,int paid_u_id,int amount,vector<int>split_users,SPLIT_TYPE split_type){   //slpit users willl store uid of all the users who are in the group to pay
        if(!group_repo->exists_by_id(g_id)){
            throw runtime_error("Group not exists");
        }
        if(!group_member_repo->isMember(g_id,paid_u_id)){
            throw runtime_error("Payer is not in the group");
        }
        if(!user_repo->exists_by_id(paid_u_id)){
            throw runtime_error("Payer not exists");
        }

        for(int uid:split_users){
            if(!group_member_repo->isMember(g_id,uid)){
                throw runtime_error("user not in the group");
            }
        }

        int split_amount=0;
        // if(split_type)
        //for now equal split
        int n=split_users.size();

        if(n==0){
            throw runtime_error("No expense to pay");
        }
        split_amount=amount/n;

        //save expense record
        Expense expense(e_id,g_id,paid_u_id,amount,"Expense description");
        expense_repo->save(expense);

        vector<Expense_Split>splits;

        for(int uid:split_users){
            Expense_Split expense_split(e_id,uid,split_amount,split_type);
            splits.push_back(expense_split);
        }

        expense_split_repo->save_all(splits);

        for(int uid:split_users){
            if(uid==paid_u_id)continue;//payer will not be paying itself
            balance_repo->upsert_balance(uid,paid_u_id,g_id,split_amount);
        }

    }

    void settle(int from_id, int to_id, int amount, int g_id){

        if(amount <= 0){
            throw runtime_error("Invalid settle amount");
        }

        int current_balance =balance_repo->show_balance(from_id, to_id, g_id);

        if(current_balance == 0){
            throw runtime_error("No balance exists");
        }

        if(amount > current_balance){
            throw runtime_error("Settle amount exceeds balance");
        }

        int remaining = current_balance - amount;

        if(remaining == 0){
            balance_repo->delete_balance(from_id, to_id, g_id);
        } 
        else{
            balance_repo->update_balance(
                from_id, to_id, g_id, remaining
            );
        }
    }

    vector<Balance> get_group_balances(int group_id) {
        return balance_repo->find_by_group(group_id);
    }



};
