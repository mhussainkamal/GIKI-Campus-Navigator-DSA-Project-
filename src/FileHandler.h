//FileHandler.h - Feature 10, saving and loading
//one record per line, fields separated by '|'
//users.txt     username|password|full name|role
//places.txt    id|name|category|distance|description
//roads.txt     placeId1|placeId2|distance
//requests.txt  username|type|message
//load functions return the number of records read(-1 if the file can't be opened)
#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <fstream>
#include <string>
#include "Utils.h"
#include "Place.h"
#include "HashTable.h"
#include "Graph.h"
#include "RequestQueue.h"
using namespace std;

const string USERS_FILE= "users.txt";
const string PLACES_FILE= "places.txt";
const string ROADS_FILE= "roads.txt";
const string REQUESTS_FILE= "requests.txt";

//splits "a|b|c" into parts[], stops splitting after maxParts, returns how many parts
inline int splitLine(const string& line, string parts[], int maxParts){
    int count= 0;
    string current= "";
    for(size_t i= 0; i < line.length(); i++){
        if(line[i]== '|' && count < maxParts - 1){
            parts[count]= current;
            count++;
            current= "";
        } else{
            current += line[i];
        }
    }
    parts[count]= current;
    count++;
    return count;
}

inline int loadUsers(HashTable& users){
    ifstream file(USERS_FILE.c_str());
    if(!file.is_open()){
        return -1;
    }
    string line;
    string parts[4];
    int loaded= 0;
    while(getline(file, line)){
        line= trim(line);
        if(line.empty()){
            continue;
        }
        if(splitLine(line, parts, 4) != 4 || parts[0].empty()||
           (parts[3] != "Student" && parts[3] != "Admin")){
            cout<<"  Warning: skipped an invalid line in "<<USERS_FILE<<"\n";
            continue;
        }
        if(users.insert(parts[0], parts[1], parts[2], parts[3])){
            loaded++;
        }
    }
    file.close();
    return loaded;
}

inline bool saveUsers(const HashTable& users){
    ofstream file(USERS_FILE.c_str());
    if(!file.is_open()){
        cout<<"  Error: could not write "<<USERS_FILE<<"\n";
        return false;
    }
    for(int i= 0; i < TABLE_SIZE; i++){
        for(UserNode* u= users.getBucket(i); u != NULL; u= u->next){
            file<<u->username<<"|"<<u->password<<"|"
                <<u->fullName<<"|"<<u->role<<"\n";
        }
    }
    file.close();
    return true;
}

inline int loadPlaces(Place arr[], int maxCount){
    ifstream file(PLACES_FILE.c_str());
    if(!file.is_open()){
        return -1;
    }
    string line;
    string parts[5];
    int loaded= 0;
    while(getline(file, line)){
        line= trim(line);
        if(line.empty()){
            continue;
        }
        int id= 0;
        int distance= 0;
        if(splitLine(line, parts, 5) != 5 || !stringToInt(parts[0], id) ||
            !stringToInt(parts[3], distance) || parts[1].empty()){
            cout<<"  Warning: skipped an invalid line in "<<PLACES_FILE<<"\n";
            continue;
        }
        if(loaded >= maxCount){
            cout<<"  Warning: too many places in "<<PLACES_FILE<<" - extra lines ignored.\n";
            break;
        }
        arr[loaded]= Place(id, parts[1], parts[2], distance, parts[4]);
        loaded++;
    }
    file.close();
    return loaded;
}

inline bool savePlaces(const PlaceList& places){
    ofstream file(PLACES_FILE.c_str());
    if(!file.is_open()){
        cout<<"  Error: could not write "<<PLACES_FILE<<"\n";
        return false;
    }
    Place arr[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    for(int i= 0; i < n; i++){
        file<<arr[i].id<<"|"<<arr[i].name<<"|"<<arr[i].category<<"|"
            <<arr[i].distance<<"|"<<arr[i].description<<"\n";
    }
    file.close();
    return true;
}

inline int loadRoads(int a[], int b[], int w[], int maxCount){
    ifstream file(ROADS_FILE.c_str());
    if(!file.is_open()){
        return -1;
    }
    string line;
    string parts[3];
    int loaded= 0;
    while(getline(file, line)){
        line= trim(line);
        if(line.empty()){
            continue;
        }
        int x= 0;
        int y= 0;
        int weight= 0;
        if(splitLine(line, parts, 3) != 3 || !stringToInt(parts[0], x) ||
            !stringToInt(parts[1], y) || !stringToInt(parts[2], weight)){
            cout<<"  Warning: skipped an invalid line in "<<ROADS_FILE<<"\n";
            continue;
        }
        if(loaded >= maxCount){
            break;
        }
        a[loaded]= x;
        b[loaded]= y;
        w[loaded]= weight;
        loaded++;
    }
    file.close();
    return loaded;
}

inline bool saveRoads(const Graph& map){
    ofstream file(ROADS_FILE.c_str());
    if(!file.is_open()){
        cout<<"  Error: could not write "<<ROADS_FILE<<"\n";
        return false;
    }
    int a[MAX_ROADS];
    int b[MAX_ROADS];
    int w[MAX_ROADS];
    int n= map.getEdges(a, b, w, MAX_ROADS);
    for(int i= 0; i < n; i++){
        file<<a[i]<<"|"<<b[i]<<"|"<<w[i]<<"\n";
    }
    file.close();
    return true;
}

inline int loadRequests(RequestQueue& requests){
    ifstream file(REQUESTS_FILE.c_str());
    if(!file.is_open()){
        return -1;
    }
    string line;
    string parts[3];
    int loaded= 0;
    while(getline(file, line)){
        line= trim(line);
        if(line.empty()){
            continue;
        }
        if(splitLine(line, parts, 3) != 3){
            cout<<"  Warning: skipped an invalid line in "<<REQUESTS_FILE<<"\n";
            continue;
        }
        requests.enqueue(parts[0], parts[1], parts[2]); //file order= queue order
        loaded++;
    }
    file.close();
    return loaded;
}

inline bool saveRequests(const RequestQueue& requests){
    ofstream file(REQUESTS_FILE.c_str());
    if(!file.is_open()){
        cout<<"  Error: could not write "<<REQUESTS_FILE<<"\n";
        return false;
    }
    for(RequestNode* r= requests.getFront(); r != NULL; r= r->next){
        file<<r->username<<"|"<<r->type<<"|"<<r->message<<"\n";
    }
    file.close();
    return true;
}

//sample data, only used on the first run when places.txt doesn't exist yet
//edit places.txt / roads.txt or use the admin menu to match the real campus
inline int createDefaultPlaces(Place arr[]){
    int n= 0;
    arr[n++]= Place(1,  "Main Gate",       "Services", 0,    "Main entrance of the campus");
    arr[n++]= Place(2,  "Admin Block",     "Services", 150,  "University administration offices");
    arr[n++]= Place(3,  "Library",         "Academic", 400,  "Central library and reading halls");
    arr[n++]= Place(4,  "FCSE Block",      "Academic", 550,  "Faculty of Computer Science and Engineering");
    arr[n++]= Place(5,  "FEE Block",       "Academic", 600,  "Faculty of Electrical Engineering");
    arr[n++]= Place(6,  "FME Block",       "Academic", 720,  "Faculty of Mechanical Engineering");
    arr[n++]= Place(7,  "Auditorium",      "Services", 500,  "Hall for seminars and events");
    arr[n++]= Place(8,  "Mosque",          "Services", 450,  "Campus mosque");
    arr[n++]= Place(9,  "Cafeteria",       "Food",     500,  "Snacks and tea");
    arr[n++]= Place(10, "Student Mess",    "Food",     750,  "Main dining hall");
    arr[n++]= Place(11, "Boys Hostel 1",   "Hostel",   800,  "Residence block for boys");
    arr[n++]= Place(12, "Boys Hostel 2",   "Hostel",   900,  "Residence block for boys");
    arr[n++]= Place(13, "Girls Hostel",    "Hostel",   920,  "Residence block for girls");
    arr[n++]= Place(14, "Sports Complex",  "Sports",   1100, "Gym, courts and sports ground");
    arr[n++]= Place(15, "Medical Center",  "Services", 350,  "Campus medical center");
    return n;
}

inline int createDefaultRoads(int a[], int b[], int w[]){
    const int data[][3]={
{1, 2, 150},{1, 15, 350},{2, 3, 250},{2, 7, 350},{2, 8, 300},
{3, 4, 150},{3, 5, 200},{4, 5, 100},{5, 6, 120},{3, 9, 100},
{9, 10, 250},{8, 9, 120},{9, 11, 300},{10, 11, 150},{10, 12, 250},
{11, 12, 100},{11, 13, 120},{12, 14, 200},{13, 14, 250},{7, 8, 100}
    };
    int n= 20;
    for(int i= 0; i < n; i++){
        a[i]= data[i][0];
        b[i]= data[i][1];
        w[i]= data[i][2];
    }
    return n;
}

#endif
