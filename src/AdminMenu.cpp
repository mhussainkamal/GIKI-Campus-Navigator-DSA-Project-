//AdminMenu.cpp - Feature 9, admin panel
//only users with the Admin role get here(see run()in CampusNavigator.cpp)
#include "CampusNavigator.h"

//9.1
void CampusNavigator::adminMenu(UserNode* admin){
    bool loggedIn= true;

    while(loggedIn){
        printTitle("ADMIN MENU - " + admin->fullName);
        cout<<"  --- Places and roads ---\n";
        cout<<"   1. View all places\n";
        cout<<"   2. Add a new place\n";
        cout<<"   3. Edit a place\n";
        cout<<"   4. Remove a place\n";
        cout<<"   5. Add a road\n";
        cout<<"   6. Remove a road\n";
        cout<<"   7. View the campus map(adjacency list and matrix)\n";
        cout<<"   8. Check map connectivity\n";
        cout<<"  --- Users and requests ---\n";
        cout<<"   9. View all registered users\n";
        cout<<"  10. Delete a user\n";
        cout<<"  11. View pending requests\n";
        cout<<"  12. Process the next request\n";
        cout<<"  --- System ---\n";
        cout<<"  13. System statistics\n";
        cout<<"  14. Change password\n";
        cout<<"   0. Logout\n";

        int choice= readInt("Enter your choice: ", 0, 14);
        cout<<"\n";

        switch(choice){
            case 1:  places.display(); break;
            case 2:  addPlace(); break;
            case 3:  editPlace(); break;
            case 4:  removePlace(); break;
            case 5:  addRoad(); break;
            case 6:  removeRoad(); break;
            case 7:  viewMap(); break;
            case 8:  campusMap.checkConnectivity(); break; //6.4
            case 9:  viewUsers(); break;
            case 10: deleteUser(admin); break;
            case 11: requests.display(); break; //8.3
            case 12: processNextRequest(); break;
            case 13: showStatistics(); break;
            case 14: changePassword(admin); break;
            default:
                loggedIn= false;
                cout<<"  You have been logged out.\n";
                break;
        }
        if(loggedIn){
            pauseScreen();
        }
    }
}

//returns the place, or NULL if that id doesn't exist
Place* CampusNavigator::askPlaceById(const string& prompt) const{
    int id= readInt(prompt, 1, MAX_PLACES);
    Place* p= places.findById(id);
    if(p== NULL){
        cout<<"  No place has the ID "<<id<<".\n";
    }
    return p;
}

//shows the categories and returns the chosen one(1..5)
int CampusNavigator::askCategory()const{
    cout<<"  Categories:\n";
    for(int i= 0; i < NUM_CATEGORIES; i++){
        cout<<"    " <<(i + 1)<<". "<<CATEGORY_NAMES[i]<<"\n";
    }
    return readInt("  Choose the category: ", 1, NUM_CATEGORIES);
}

//9.2 - adds to the list, the tree and the graph
void CampusNavigator::addPlace(){
    printTitle("ADD A NEW PLACE");
    if(places.getCount()>= MAX_PLACES){
        cout<<"  The system is full("<<MAX_PLACES<<" places). Remove a place first.\n";
        return;
    }
    int id= readInt("Place ID(1-50): ", 1, MAX_PLACES);
    if(places.findById(id) != NULL){
        cout<<"  This ID is already used by another place.\n";
        return;
    }
    string name= readNonEmpty("Place name(max 25 letters): ", MAX_NAME_LENGTH);
    if(searchTree.search(name) != NULL){
        cout<<"  A place with this name already exists.\n";
        return;
    }
    int category= askCategory();
    int distance= readInt("Distance from the Main Gate in meters(0-10000): ", 0, 10000);
    string description= readNonEmpty("Short description(max 80 characters): ", 80);

    Place newPlace(id, name, CATEGORY_NAMES[category - 1], distance, description);
    insertPlaceEverywhere(newPlace);
    saveMapData(); //10.6
    cout<<"\n  \""<<name<<"\" was added to the list, the search tree and the map.\n";
    cout<<"  It has no roads yet - use option 5 to connect it.\n";
    campusMap.checkConnectivity(); //9.9 - warn if the map gets split
}

//9.4 - category, description or distance
void CampusNavigator::editPlace(){
    printTitle("EDIT A PLACE");
    places.display();
    Place* p= askPlaceById("\nEnter the ID of the place to edit: ");
    if(p== NULL){
        return;
    }
    cout<<"\n";
    printPlaceDetails(*p);
    cout<<"\n  What do you want to change?\n";
    cout<<"    1. Category\n";
    cout<<"    2. Description\n";
    cout<<"    3. Distance from the Main Gate\n";
    int choice= readInt("  Your choice: ", 1, 3);

    if(choice== 1){
        p->category= CATEGORY_NAMES[askCategory()- 1];
    } else if(choice== 2){
        p->description= readNonEmpty("  New description(max 80 characters): ", 80);
    } else{
        p->distance= readInt("  New distance in meters(0-10000): ", 0, 10000);
    }
    saveMapData();
    cout<<"\n  The place was updated:\n";
    printPlaceDetails(*p);
}

//9.3 - removes the place and all its roads
void CampusNavigator::removePlace(){
    printTitle("REMOVE A PLACE");
    places.display();
    Place* p= askPlaceById("\nEnter the ID of the place to remove: ");
    if(p== NULL){
        return;
    }
    int id= p->id;
    string name= p->name; //copy, the node is deleted below
    int roads= campusMap.getDegree(id);

    string answer= readLine("Remove \"" + name + "\" and its " + intToString(roads) + " road(s)?(y/n): ");
    if(toLower(answer) != "y"){
        cout<<"  Cancelled. Nothing was removed.\n";
        return;
    }
    removePlaceEverywhere(id);
    saveMapData();
    cout<<"\n  \""<<name<<"\" and its roads were removed.\n";
    campusMap.checkConnectivity();
}

//9.5
void CampusNavigator::addRoad(){
    printTitle("ADD A ROAD");
    places.display();
    Place* a= askPlaceById("\nID of the first place: ");
    if(a== NULL){
        return;
    }
    Place* b= askPlaceById("ID of the second place: ");
    if(b== NULL){
        return;
    }
    if(a->id== b->id){
        cout<<"  A road must connect two different places.\n";
        return;
    }
    if(campusMap.hasEdge(a->id, b->id)){
        cout<<"  A road between "<<a->name<<" and "<<b->name
            <<" already exists("<<campusMap.getWeight(a->id, b->id)<<" m).\n";
        return;
    }
    int distance= readInt("Length of the road in meters(1-5000): ", 1, 5000);
    campusMap.addEdge(a->id, b->id, distance);
    saveMapData();
    cout<<"\n  Road added: "<<a->name<<" <-> "<<b->name<<"("<<distance<<" m).\n";
    campusMap.checkConnectivity();
}

//9.6
void CampusNavigator::removeRoad(){
    printTitle("REMOVE A ROAD");
    campusMap.displayAdjacencyList();
    cout<<"\n";
    Place* a= askPlaceById("ID of the first place: ");
    if(a== NULL){
        return;
    }
    Place* b= askPlaceById("ID of the second place: ");
    if(b== NULL){
        return;
    }
    if(!campusMap.removeEdge(a->id, b->id)){
        cout<<"  There is no road between "<<a->name<<" and "<<b->name<<".\n";
        return;
    }
    saveMapData();
    cout<<"\n  Road removed: "<<a->name<<" <-> "<<b->name<<".\n";
    campusMap.checkConnectivity();
}

//5.3 / 9.7
void CampusNavigator::viewMap()const{
    campusMap.displayAdjacencyList();
    cout<<"\n";
    campusMap.displayAdjacencyMatrix();
}

//9.7
void CampusNavigator::viewUsers()const{
    users.displayAll();
}

void CampusNavigator::deleteUser(UserNode* admin){
    printTitle("DELETE A USER");
    users.displayAll();
    string username= readLine("\nEnter the username to delete: ");
    UserNode* user= users.search(username);
    if(user== NULL){
        cout<<"  No user has the username \""<<username<<"\".\n";
        return;
    }
    if(user->role== "Admin" || user== admin){
        cout<<"  Admin accounts cannot be deleted.\n";
        return;
    }
    string answer= readLine("Delete the user \"" + username + "\"?(y/n): ");
    if(toLower(answer) != "y"){
        cout<<"  Cancelled. Nothing was deleted.\n";
        return;
    }
    users.remove(username);
    saveUsers(users);
    cout<<"  User \""<<username<<"\" was deleted.\n";
}

//8.4, 8.5 - takes the oldest request out of the queue and shows it
void CampusNavigator::processNextRequest(){
    string username;
    string type;
    string message;
    if(!requests.dequeue(username, type, message)){
        cout<<"  There are no pending requests.\n"; //8.5
        return;
    }
    saveRequests(requests);
    cout<<"  Processing the oldest request:\n";
    cout<<"    From    : "<<username<<"\n";
    cout<<"    Type    : "<<type<<"\n";
    cout<<"    Message : "<<message<<"\n";
    cout<<"\n  The request was removed from the queue. Pending requests left: "
        <<requests.getCount()<<"\n";
    if(type== "Missing Place"){
        cout<<"  Tip: use option 2 to add the missing place.\n";
    } else if(type== "Missing Road"){
        cout<<"  Tip: use option 5 to add the missing road.\n";
    }
}

//9.8
void CampusNavigator::showStatistics()const{
    printTitle("SYSTEM STATISTICS");
    cout<<"  Registered users        : "<<users.getCount()<<"\n";
    cout<<"  Places                  : "<<places.getCount()<<"\n";
    cout<<"  Roads                   : "<<campusMap.getEdgeCount()<<"\n";
    cout<<"  Search tree height      : "<<searchTree.height()<<" level(s)\n";
    cout<<"  Pending requests        : "<<requests.getCount()<<"\n";
}
