//HistoryStack.h - Feature 7, search history
//array stack, top= index of the newest entry(-1 when empty)
#ifndef HISTORYSTACK_H
#define HISTORYSTACK_H

#include <iostream>
#include <string>
using namespace std;

const int HISTORY_CAPACITY= 10; //7.1 - max 10 entries

class HistoryStack{
private:
    string items[HISTORY_CAPACITY];
    int top;

public:
    HistoryStack(): top(-1){}

    bool isEmpty()const{
        return top== -1;
    }

    bool isFull()const{
        return top== HISTORY_CAPACITY - 1;
    }

    int size()const{
        return top + 1;
    }

 //7.2 - if full, the oldest entry(index 0) is dropped by shifting everything down
    void push(const string& entry){
        if(isFull()){
            for(int i= 1; i <= top; i++){
                items[i - 1]= items[i];
            }
            top--;
        }
        top++;
        items[top]= entry;
    }

 //7.4 - undo
    bool pop(string& entry){
        if(isEmpty()){
            return false;
        }
        entry= items[top];
        top--;
        return true;
    }

 //7.5
    bool peek(string& entry) const{
        if(isEmpty()){
            return false;
        }
        entry= items[top];
        return true;
    }

 //7.3 - newest first
    void display()const{
        if(isEmpty()){
            cout<<"  Your search history is empty.\n";
            return;
        }
        int number= 1;
        for(int i= top; i >= 0; i--){
            cout<<"  "<<number<<". "<<items[i]<<"\n";
            number++;
        }
    }

 //7.6
    void clear(){
        top= -1;
    }
};

#endif
