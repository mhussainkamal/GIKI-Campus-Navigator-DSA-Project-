//CampusNavigator.h - main class, owns all the data structures and the menus
//the code is split into CampusNavigator.cpp, StudentMenu.cpp and AdminMenu.cpp
#ifndef CAMPUSNAVIGATOR_H
#define CAMPUSNAVIGATOR_H

#include <string>
#include "Utils.h"
#include "Place.h"
#include "HashTable.h"
#include "BST.h"
#include "Sorting.h"
#include "Graph.h"
#include "HistoryStack.h"
#include "RequestQueue.h"
#include "FileHandler.h"
using namespace std;

class CampusNavigator{
private:
    HashTable users; //Feature 1
    PlaceList places; //Feature 2
    BST searchTree; //Feature 3
    Graph campusMap; //Features 5, 6
    RequestQueue requests; //Feature 8

 //start-up and saving(CampusNavigator.cpp)
    void loadAllData(); //10.5
    void saveAllData(); //10.6
    void saveMapData();
    void insertPlaceEverywhere(const Place& p); //list + tree + graph together
    void removePlaceEverywhere(int id);

 //accounts(CampusNavigator.cpp)
    void registerUser(); //1.2 - 1.4
    UserNode* loginUser(); //1.5
    void changePassword(UserNode* user); //1.7

 //student side(StudentMenu.cpp)
    void studentMenu(UserNode* user);
    void showPlaceNames()const;
    Place* askPlaceByName(const string& prompt) const;
    void printRoute(const int path[], int pathLength) const;
    void viewPlaceDetails();
    void searchByName(HistoryStack& history);
    void searchByPrefix(HistoryStack& history);
    void showSortedByName()const;
    void showSortedByDistance()const;
    void showByCategory()const;
    void compareSearches()const;
    void shortestRoute(HistoryStack& history);
    void fewestRoadsRoute(HistoryStack& history);
    void nearbyPlaces()const;
    void historyMenu(HistoryStack& history);
    void sendRequest(UserNode* user);

 //admin side(AdminMenu.cpp)
    void adminMenu(UserNode* admin);
    Place* askPlaceById(const string& prompt) const;
    int askCategory()const;
    void addPlace();
    void editPlace();
    void removePlace();
    void addRoad();
    void removeRoad();
    void viewMap()const;
    void viewUsers()const;
    void deleteUser(UserNode* admin);
    void processNextRequest();
    void showStatistics()const;

public:
    CampusNavigator();
    void run();
};

#endif
