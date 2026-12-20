//CampusNavigator.cpp - start-up, loading/saving files, register and login
#include "CampusNavigator.h"

CampusNavigator::CampusNavigator(){
    loadAllData();
}

//a place must be in the list, the tree AND the graph, so these two functions
//change all three together(Req 9.2, 9.4)
void CampusNavigator::insertPlaceEverywhere(const Place& p){
    Place* stored= places.insertAtEnd(p);
    searchTree.insert(stored); //tree keeps the address
    campusMap.addVertex(stored->id, stored->name);
}

void CampusNavigator::removePlaceEverywhere(int id){
    Place* p= places.findById(id);
    if(p== NULL){
        return;
    }
    string name= p->name; //copy the name before the node is deleted
    searchTree.remove(name); //tree first, it points into the list node
    campusMap.removeVertex(id);
    places.removeById(id); //list last, this frees the node
}

//10.5 - read all the files at start-up and build the structures
void CampusNavigator::loadAllData(){
    bool needSave= false; //set when a file was missing and has to be created

    int userCount= loadUsers(users);
    if(userCount < 0){
        cout<<"  "<<USERS_FILE<<" not found. A new file will be created.\n";
        needSave= true;
    }
    if(users.search("admin")== NULL){ //2.1 - default admin account
        users.insert("admin", "admin123", "Administrator", "Admin");
        needSave= true;
    }

    Place placeArray[MAX_PLACES + 1];
    bool usedDefaults= false;
    int placeCount= loadPlaces(placeArray, MAX_PLACES);
    if(placeCount < 0){ //10.7 - file missing
        cout<<"  "<<PLACES_FILE<<" not found. Loading the default campus data.\n";
        placeCount= createDefaultPlaces(placeArray);
        usedDefaults= true;
        needSave= true;
    }
    for(int i= 0; i < placeCount; i++){
        bool badId= placeArray[i].id < 1 || placeArray[i].id > MAX_PLACES;
        if(badId || places.findById(placeArray[i].id) != NULL ||
            searchTree.search(placeArray[i].name) != NULL){
            cout<<"  Warning: place \""<<placeArray[i].name
                <<"\" skipped(invalid or duplicate ID/name).\n";
            continue;
        }
        insertPlaceEverywhere(placeArray[i]);
    }

    int roadA[MAX_ROADS];
    int roadB[MAX_ROADS];
    int roadW[MAX_ROADS];
    int roadCount= 0;
    if(usedDefaults){
        roadCount= createDefaultRoads(roadA, roadB, roadW);
    } else{
        roadCount= loadRoads(roadA, roadB, roadW, MAX_ROADS);
        if(roadCount < 0){
            cout<<"  "<<ROADS_FILE<<" not found. Starting with no roads.\n";
            roadCount= 0;
            needSave= true;
        }
    }
    for(int i= 0; i < roadCount; i++){
        if(!campusMap.addEdge(roadA[i], roadB[i], roadW[i])){
            cout<<"  Warning: road "<<roadA[i]<<" - "<<roadB[i]<<" skipped(invalid).\n";
        }
    }

    int requestCount= loadRequests(requests);
    if(requestCount < 0){
        cout<<"  "<<REQUESTS_FILE<<" not found. A new file will be created.\n";
        needSave= true;
    }

    if(needSave){
        saveAllData();
    }
}

//10.6
void CampusNavigator::saveMapData(){
    savePlaces(places);
    saveRoads(campusMap);
}

void CampusNavigator::saveAllData(){
    saveUsers(users);
    saveMapData();
    saveRequests(requests);
}

//1.1 - front screen
void CampusNavigator::run(){
    bool running= true;
    while(running){
        printTitle("GIKI CAMPUS NAVIGATOR");
        cout<<"  1. Login\n";
        cout<<"  2. Register(new student)\n";
        cout<<"  0. Exit\n";
        int choice= readInt("Enter your choice: ", 0, 2);

        if(choice== 1){
            UserNode* user= loginUser();
            if(user != NULL){
                if(user->role== "Admin"){ //1.6 / 9.1 - role decides the menu
                    adminMenu(user);
                } else{
                    studentMenu(user);
                }
            }
        } else if(choice== 2){
            registerUser();
        } else{
            running= false;
        }
    }
    saveAllData(); //10.6 - save on exit
    cout<<"\nAll data saved. Thank you for using GIKI Campus Navigator. Goodbye!\n";
}

//1.2 - 1.4
void CampusNavigator::registerUser(){
    printTitle("REGISTER A NEW STUDENT ACCOUNT");

    string fullName= readNonEmpty("Full name(max 25 letters): ", 25);

    string username;
    while(true){
        username= readNonEmpty("Choose a username(3-15 letters/digits, no spaces): ", 15);
        if(username.length()< 3 || containsSpace(username)){
            cout<<"  The username must be at least 3 characters and have no spaces.\n";
        } else if(users.search(username) != NULL){ //1.3 - already taken?
            cout<<"  This username is already taken. Please choose another one.\n";
        } else{
            break;
        }
    }

    string password;
    while(true){
        password= readNonEmpty("Choose a password(4-15 characters, no spaces): ", 15);
        if(password.length()< 4 || containsSpace(password)){
            cout<<"  The password must be at least 4 characters and have no spaces.\n";
        } else{
            break;
        }
    }

    if(users.insert(username, password, fullName, "Student")){
        saveUsers(users);
        cout<<"\n  Registration successful! Your account is stored in bucket "
            <<HashTable::hashFunction(username)<<" of the hash table.\n";
        cout<<"  You can now log in.\n";
    } else{
        cout<<"  Registration failed.\n";
    }
}

//1.5 - max 3 attempts
UserNode* CampusNavigator::loginUser(){
    printTitle("LOGIN");
    for(int attempt= 1; attempt <= 3; attempt++){
        string username= readLine("Username: ");
        string password= readLine("Password: ");

        UserNode* user= users.search(username);
        if(user != NULL && user->password== password){
            cout<<"\n  Login successful. Welcome, "<<user->fullName
                <<"("<<user->role<<")!\n";
            return user;
        }
        cout<<"  Wrong username or password. Attempt "<<attempt<<" of 3.\n";
    }
    cout<<"  Too many failed attempts. Returning to the main screen.\n";
    return NULL;
}

//1.7
void CampusNavigator::changePassword(UserNode* user){
    printTitle("CHANGE PASSWORD");
    string oldPassword= readLine("Enter your current password: ");
    if(oldPassword != user->password){
        cout<<"  Wrong current password. Password not changed.\n";
        return;
    }
    string newPassword= readNonEmpty("Enter the new password(4-15 characters, no spaces): ", 15);
    if(newPassword.length()< 4 || containsSpace(newPassword)){
        cout<<"  The password must be at least 4 characters and have no spaces.\n";
        return;
    }
    string again= readLine("Enter the new password again: ");
    if(again != newPassword){
        cout<<"  The two passwords do not match. Password not changed.\n";
        return;
    }
    users.changePassword(user->username, newPassword);
    saveUsers(users);
    cout<<"  Password changed successfully.\n";
}
