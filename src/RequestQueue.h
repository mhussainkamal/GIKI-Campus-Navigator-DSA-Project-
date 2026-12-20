//RequestQueue.h - Feature 8, feedback queue(linked list, first in first out)
#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Utils.h"
using namespace std;

//8.2
struct RequestNode{
    string username;
    string type;
    string message; //max 100 chars
    RequestNode* next;

    RequestNode(const string& u, const string& t, const string& m)
        : username(u), type(t), message(m), next(NULL){}
};

class RequestQueue{
private:
 //no copying, same reason as PlaceList
    RequestQueue(const RequestQueue&);
    RequestQueue& operator=(const RequestQueue&);

    RequestNode* front; //oldest, leaves first
    RequestNode* rear; //newest
    int count;

public:
    RequestQueue(): front(NULL), rear(NULL), count(0){}

    ~RequestQueue(){
        while(front != NULL){
            RequestNode* toDelete= front;
            front= front->next;
            delete toDelete;
        }
    }

    bool isEmpty()const{
        return front== NULL;
    }

    int getCount()const{
        return count;
    }

 //8.2 - add at the rear
    void enqueue(const string& username, const string& type, const string& message){
        RequestNode* newNode= new RequestNode(username, type, message);
        if(rear== NULL){
            front= newNode;
            rear= newNode;
        } else{
            rear->next= newNode;
            rear= newNode;
        }
        count++;
    }

 //8.4 - take from the front
    bool dequeue(string& username, string& type, string& message){
        if(front== NULL){
            return false;
        }
        RequestNode* toDelete= front;
        username= toDelete->username;
        type= toDelete->type;
        message= toDelete->message;
        front= front->next;
        if(front== NULL){
            rear= NULL;
        }
        delete toDelete;
        count--;
        return true;
    }

 //8.3
    void display()const{
        if(front== NULL){
            cout<<"  There are no pending requests.\n";
            return;
        }
        cout<<left<<setw(5)<<"No."<<setw(14)<<"From"<<setw(16)<<"Type"
            <<"Message\n";
        printLine('-', 64);
        int number= 1;
        for(RequestNode* current= front; current != NULL; current= current->next){
            cout<<left<<setw(5)<<number<<setw(14)<<current->username
                <<setw(16)<<current->type<<current->message<<"\n";
            number++;
        }
        cout<<"  Pending requests: "<<count<<"\n";
    }

 //used by FileHandler to save the queue
    RequestNode* getFront()const{
        return front;
    }
};

#endif
