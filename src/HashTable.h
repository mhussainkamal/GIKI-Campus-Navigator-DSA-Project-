//HashTable.h - Feature 1, user accounts
//array of buckets, collisions are chained in a linked list. key= username
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Utils.h"
using namespace std;

const int TABLE_SIZE= 13; //prime, spreads the keys better

struct UserNode{
    string username;
    string password;
    string fullName;
    string role; //Student or Admin
    UserNode* next;

    UserNode(const string& u, const string& p, const string& f, const string& r)
        : username(u), password(p), fullName(f), role(r), next(NULL){}
};

class HashTable{
private:
 //no copying, same reason as PlaceList
    HashTable(const HashTable&);
    HashTable& operator=(const HashTable&);

    UserNode* table[TABLE_SIZE];
    int count;

public:
    HashTable(): count(0){
        for(int i= 0; i < TABLE_SIZE; i++){
            table[i]= NULL;
        }
    }

    ~HashTable(){
        for(int i= 0; i < TABLE_SIZE; i++){
            UserNode* current= table[i];
            while(current != NULL){
                UserNode* toDelete= current;
                current= current->next;
                delete toDelete;
            }
            table[i]= NULL;
        }
    }

 //1.4 - each char is multiplied by its position so "abc" and "cba" differ, then % table size
    static int hashFunction(const string& key){
        int sum= 0;
        for(size_t i= 0; i < key.length(); i++){
            sum +=(int)((unsigned char)key[i]) *(int)(i + 1);
        }
        return sum % TABLE_SIZE;
    }

 //1.3 - NULL if not found
    UserNode* search(const string& username) const{
        int index= hashFunction(username);
        UserNode* current= table[index];
        while(current != NULL){
            if(current->username== username){
                return current;
            }
            current= current->next;
        }
        return NULL;
    }

 //1.2 / 1.4 - false if the username is taken
    bool insert(const string& username, const string& password,
                const string& fullName, const string& role){
        if(search(username) != NULL){
            return false;
        }
        int index= hashFunction(username);
        UserNode* newNode= new UserNode(username, password, fullName, role);
        newNode->next= table[index]; //goes in at the front of the chain
        table[index]= newNode;
        count++;
        return true;
    }

 //1.7
    bool changePassword(const string& username, const string& newPassword){
        UserNode* user= search(username);
        if(user== NULL){
            return false;
        }
        user->password= newPassword;
        return true;
    }

 //9.7
    bool remove(const string& username){
        int index= hashFunction(username);
        UserNode* previous= NULL;
        UserNode* current= table[index];
        while(current != NULL && current->username != username){
            previous= current;
            current= current->next;
        }
        if(current== NULL){
            return false;
        }
        if(previous== NULL){
            table[index]= current->next;
        } else{
            previous->next= current->next;
        }
        delete current;
        count--;
        return true;
    }

 //9.7
    void displayAll()const{
        if(count== 0){
            cout<<"  No users are registered.\n";
            return;
        }
        cout<<left<<setw(8)<<"Bucket"<<setw(16)<<"Username"
            <<setw(26)<<"Full Name"<<setw(10)<<"Role"<<"\n";
        printLine('-', 60);
        for(int i= 0; i < TABLE_SIZE; i++){
            UserNode* current= table[i];
            while(current != NULL){
                cout<<left<<setw(8)<<i<<setw(16)<<current->username
                    <<setw(26)<<current->fullName<<setw(10)<<current->role<<"\n";
                current= current->next;
            }
        }
        cout<<"  Total: "<<count<<" user(s)\n";
    }

    int getCount()const{
        return count;
    }

 //used by FileHandler to save the users
    UserNode* getBucket(int index) const{
        return table[index];
    }
};

#endif
