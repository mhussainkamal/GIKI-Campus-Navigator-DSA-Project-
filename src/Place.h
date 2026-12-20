//Place.h - Feature 2
//Place record + singly linked list of places(tail pointer so insert at end is O(1))
#ifndef PLACE_H
#define PLACE_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Utils.h"
using namespace std;

const int NUM_CATEGORIES= 5;
const string CATEGORY_NAMES[NUM_CATEGORIES]={
    "Hostel", "Academic", "Food", "Sports", "Services"
};

//2.1
class Place{
public:
    int id; //1..50
    string name;
    string category;
    string description;
    int distance; //meters from the main gate

    Place(): id(0), name(""), category(""), description(""), distance(0){}

    Place(int newId, const string& newName, const string& newCategory,
          int newDistance, const string& newDescription)
        : id(newId), name(newName), category(newCategory),
          description(newDescription), distance(newDistance){}
};

inline void printPlaceHeader(){
    cout<<left<<setw(5)<<"ID"<<setw(27)<<"Place Name"
        <<setw(12)<<"Category"<<right<<setw(10)<<"Dist(m)"<<"\n";
    printLine('-', 54);
}

inline void printPlaceRow(const Place& p){
    cout<<left<<setw(5)<<p.id<<setw(27)<<p.name
        <<setw(12)<<p.category<<right<<setw(10)<<p.distance<<"\n";
}

inline void printPlaceDetails(const Place& p){
    cout<<"  ID                      : "<<p.id<<"\n";
    cout<<"  Name                    : "<<p.name<<"\n";
    cout<<"  Category                : "<<p.category<<"\n";
    cout<<"  Distance from Main Gate : "<<p.distance<<" meters\n";
    cout<<"  Description             : "<<p.description<<"\n";
}

inline void printPlaceArray(const Place arr[], int n){
    if(n== 0){
        cout<<"  No places to show.\n";
        return;
    }
    printPlaceHeader();
    for(int i= 0; i < n; i++){
        printPlaceRow(arr[i]);
    }
    cout<<"  Total: "<<n<<" place(s)\n";
}

struct PlaceNode{
    Place data;
    PlaceNode* next; //NULL at the end

    PlaceNode(const Place& p) : data(p), next(NULL){}
};

class PlaceList{
private:
 //no copying(two lists would delete the same nodes), declared but never defined on purpose
    PlaceList(const PlaceList&);
    PlaceList& operator=(const PlaceList&);

    PlaceNode* head;
    PlaceNode* tail; //makes insert at end O(1)
    int count;

public:
    PlaceList(): head(NULL), tail(NULL), count(0){}

    ~PlaceList(){
        clear();
    }

 //2.2 - insert at the end using tail
 //returns the address of the stored Place because the BST keeps it
    Place* insertAtEnd(const Place& p){
        PlaceNode* newNode= new PlaceNode(p);
        if(head== NULL){
            head= newNode;
            tail= newNode;
        } else{
            tail->next= newNode;
            tail= newNode;
        }
        count++;
        return &(newNode->data);
    }

 //2.4 - linear search, NULL if not found
    Place* findById(int id) const{
        PlaceNode* current= head;
        while(current != NULL){
            if(current->data.id== id){
                return &(current->data);
            }
            current= current->next;
        }
        return NULL;
    }

 //2.6
    bool removeById(int id){
        PlaceNode* previous= NULL;
        PlaceNode* current= head;
        while(current != NULL && current->data.id != id){
            previous= current;
            current= current->next;
        }
        if(current== NULL){
            return false;
        }
        if(previous== NULL){
            head= current->next;
        } else{
            previous->next= current->next;
        }
        if(current== tail){ //removed the last node
            tail= previous;
        }
        delete current;
        count--;
        return true;
    }

 //2.3
    void display()const{
        if(head== NULL){
            cout<<"  No places are stored yet.\n";
            return;
        }
        printPlaceHeader();
        PlaceNode* current= head;
        while(current != NULL){
            printPlaceRow(current->data);
            current= current->next;
        }
        cout<<"  Total: "<<count<<" place(s)\n";
    }

 //2.5
    int getCount()const{
        return count;
    }

 //4.1 - copies the places into an array, returns how many
    int copyToArray(Place arr[]) const{
        int i= 0;
        PlaceNode* current= head;
        while(current != NULL){
            arr[i]= current->data;
            i++;
            current= current->next;
        }
        return i;
    }

    void clear(){
        while(head != NULL){
            PlaceNode* toDelete= head;
            head= head->next;
            delete toDelete;
        }
        tail= NULL;
        count= 0;
    }
};

#endif
