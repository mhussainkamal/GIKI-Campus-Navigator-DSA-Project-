//StudentMenu.cpp - everything a student can do
#include <iomanip>
#include "CampusNavigator.h"

//history is a new stack for every login(Req 7.1), it's gone after logout
void CampusNavigator::studentMenu(UserNode* user){
    HistoryStack history;
    bool loggedIn= true;

    while(loggedIn){
        printTitle("STUDENT MENU - " + user->fullName);
        cout<<"  --- Places ---\n";
        cout<<"   1. View all places\n";
        cout<<"   2. View details of a place(by ID)\n";
        cout<<"   3. Search a place by full name\n";
        cout<<"   4. Search places by name prefix\n";
        cout<<"   5. View places in alphabetical order(tree)\n";
        cout<<"   6. View places sorted by name(Merge Sort)\n";
        cout<<"   7. View places sorted by distance from Main Gate(Insertion Sort)\n";
        cout<<"   8. Filter places by category\n";
        cout<<"   9. Compare linear search and binary search\n";
        cout<<"  --- Routes ---\n";
        cout<<"  10. Shortest route between two places\n";
        cout<<"  11. Route with the fewest roads\n";
        cout<<"  12. Nearby and reachable places\n";
        cout<<"  --- My account ---\n";
        cout<<"  13. Search history\n";
        cout<<"  14. Send feedback / request to the admin\n";
        cout<<"  15. Change password\n";
        cout<<"   0. Logout\n";

        int choice= readInt("Enter your choice: ", 0, 15);
        cout<<"\n";

        switch(choice){
            case 1:  places.display(); break;
            case 2:  viewPlaceDetails(); break;
            case 3:  searchByName(history); break;
            case 4:  searchByPrefix(history); break;
            case 5:  searchTree.displayInOrder(); break;
            case 6:  showSortedByName(); break;
            case 7:  showSortedByDistance(); break;
            case 8:  showByCategory(); break;
            case 9:  compareSearches(); break;
            case 10: shortestRoute(history); break;
            case 11: fewestRoadsRoute(history); break;
            case 12: nearbyPlaces(); break;
            case 13: historyMenu(history); break;
            case 14: sendRequest(user); break;
            case 15: changePassword(user); break;
            default:
                loggedIn= false;
                cout<<"  You have been logged out.\n";
                break;
        }
        if(loggedIn && choice != 13){
            pauseScreen();
        }
    }
}

//prints all the names so the student knows what to type
void CampusNavigator::showPlaceNames()const{
    Place arr[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    cout<<"  Available places: ";
    for(int i= 0; i < n; i++){
        cout<<arr[i].name;
        if(i < n - 1){
            cout<<", ";
        }
    }
    cout<<"\n";
}

//5.4 - asks for a name and checks it with the BST
Place* CampusNavigator::askPlaceByName(const string& prompt) const{
    string name= readLine(prompt);
    if(name.empty()){
        cout<<"  The name cannot be empty.\n";
        return NULL;
    }
    Place* p= searchTree.search(name);
    if(p== NULL){
        cout<<"  Place \""<<name<<"\" was not found. "
            <<"Use option 4 to search by the first letters of a name.\n";
    }
    return p;
}

//prints the path as A -> B -> C and then every step with its length
void CampusNavigator::printRoute(const int path[], int pathLength) const{
    cout<<"  Path: ";
    for(int i= 0; i < pathLength; i++){
        cout<<campusMap.getName(path[i]);
        if(i < pathLength - 1){
            cout<<" -> ";
        }
    }
    cout<<"\n";
    for(int i= 0; i + 1 < pathLength; i++){
        cout<<"    " <<(i + 1)<<". "<<campusMap.getName(path[i])<<" --> "
            <<campusMap.getName(path[i + 1])<<" ("
            <<campusMap.getWeight(path[i], path[i + 1])<<" m)\n";
    }
}

void CampusNavigator::viewPlaceDetails(){
    int id= readInt("Enter the place ID(1-50): ", 1, MAX_PLACES);
    Place* p= places.findById(id); //linear search in the list
    if(p== NULL){
        cout<<"  No place has the ID "<<id<<".\n";
        return;
    }
    cout<<"\n";
    printPlaceDetails(*p);
}

//3.3
void CampusNavigator::searchByName(HistoryStack& history){
    string name= readLine("Enter the full name of the place: ");
    if(name.empty()){
        cout<<"  The name cannot be empty.\n";
        return;
    }
    Place* p= searchTree.search(name);
    if(p== NULL){
        cout<<"  Place \""<<name<<"\" was not found.\n";
        return;
    }
    cout<<"\n  Place found:\n";
    printPlaceDetails(*p);
    history.push("Searched place: " + p->name); //3.8
}

//3.4
void CampusNavigator::searchByPrefix(HistoryStack& history){
    string prefix= readLine("Enter the first letters of the name: ");
    if(prefix.empty()){
        cout<<"  Please type at least one letter.\n";
        return;
    }
    cout<<"\n";
    int found= searchTree.searchPrefix(prefix);
    if(found== 0){
        cout<<"  No place name starts with \""<<prefix<<"\".\n";
        return;
    }
    cout<<"  "<<found<<" place(s) found.\n";
    history.push("Prefix search: \"" + prefix + "\"(" + intToString(found) + " found)");
}

//4.1 - 4.4: copy to array, merge sort, print
void CampusNavigator::showSortedByName()const{
    Place arr[MAX_PLACES + 1];
    Place temp[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    mergeSortByName(arr, temp, 0, n - 1);
    cout<<"Places sorted by name(Merge Sort):\n";
    printPlaceArray(arr, n);
}

//4.1, 4.3, 4.4
void CampusNavigator::showSortedByDistance()const{
    Place arr[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    insertionSortByDistance(arr, n);
    cout<<"Places sorted by distance from the Main Gate(Insertion Sort):\n";
    printPlaceArray(arr, n);
}

void CampusNavigator::showByCategory()const{
    cout<<"Categories:\n";
    for(int i= 0; i < NUM_CATEGORIES; i++){
        cout<<"  " <<(i + 1)<<". "<<CATEGORY_NAMES[i]<<"\n";
    }
    int choice= readInt("Choose a category: ", 1, NUM_CATEGORIES);

    Place arr[MAX_PLACES + 1];
    Place result[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    int found= filterByCategory(arr, n, CATEGORY_NAMES[choice - 1], result); //4.5
    cout<<"\nPlaces in category \""<<CATEGORY_NAMES[choice - 1]<<"\":\n";
    printPlaceArray(result, found);
}

//4.6 - binary search vs linear search
void CampusNavigator::compareSearches()const{
    string name= readLine("Enter the full name of the place: ");
    if(name.empty()){
        cout<<"  The name cannot be empty.\n";
        return;
    }
    Place arr[MAX_PLACES + 1];
    Place temp[MAX_PLACES + 1];
    int n= places.copyToArray(arr);
    mergeSortByName(arr, temp, 0, n - 1); //binary search needs a sorted array

    int linearComparisons= 0;
    int binaryComparisons= 0;
    int linearIndex= linearSearchByName(arr, n, name, linearComparisons);
    int binaryIndex= binarySearchByName(arr, n, name, binaryComparisons);

    cout<<"\n  Searching for \""<<name<<"\" among "<<n<<" places:\n";
    if(linearIndex== -1){
        cout<<"  Not found. Linear search used "<<linearComparisons
            <<" comparisons, binary search used "<<binaryComparisons<<" comparisons.\n";
        return;
    }
    cout<<"  Found at position " <<(binaryIndex + 1)<<" of the sorted list: "
        <<arr[binaryIndex].name<<"\n";
    cout<<"  Linear search : "<<linearComparisons<<" comparison(s)  (up to n= "<<n<<")\n";
    cout<<"  Binary search : "<<binaryComparisons<<" comparison(s)  (up to about log2(n))\n";
}

//Feature 5 - dijkstra
void CampusNavigator::shortestRoute(HistoryStack& history){
    showPlaceNames();
    Place* from= askPlaceByName("Enter the starting place: ");
    if(from== NULL){
        return;
    }
    Place* to= askPlaceByName("Enter the destination place: ");
    if(to== NULL){
        return;
    }
    if(from->id== to->id){
        cout<<"  The starting place and the destination are the same place.\n";
        return;
    }

    int path[MAX_PLACES + 1];
    int pathLength= 0;
    int totalDistance= 0;
    if(!campusMap.shortestPath(from->id, to->id, path, pathLength, totalDistance)){ //5.5
        cout<<"  No route exists between "<<from->name<<" and "<<to->name
            <<"(they are not connected by roads).\n";
        return;
    }

    cout<<"\n  SHORTEST ROUTE: "<<from->name<<" to "<<to->name<<"\n";
    printRoute(path, pathLength); //5.7
    cout<<"  Total distance        : "<<totalDistance<<" meters\n";
    double minutes= totalDistance / WALKING_SPEED; //5.8
    cout<<"  Estimated walking time: "<<fixed<<setprecision(1)<<minutes
        <<" minutes\n";
    cout.unsetf(ios::fixed);

    history.push("Route(shortest): " + from->name + " -> " + to->name +
                 ", " + intToString(totalDistance) + " m");
}

//Feature 6 - BFS
void CampusNavigator::fewestRoadsRoute(HistoryStack& history){
    showPlaceNames();
    Place* from= askPlaceByName("Enter the starting place: ");
    if(from== NULL){
        return;
    }
    Place* to= askPlaceByName("Enter the destination place: ");
    if(to== NULL){
        return;
    }
    if(from->id== to->id){
        cout<<"  The starting place and the destination are the same place.\n";
        return;
    }

    int path[MAX_PLACES + 1];
    int pathLength= 0;
    if(!campusMap.fewestRoadsPath(from->id, to->id, path, pathLength)){ //6.1
        cout<<"  No route exists between "<<from->name<<" and "<<to->name<<".\n";
        return;
    }

    int stops= pathLength - 1; //6.2
    int distance= campusMap.getPathDistance(path, pathLength);
    cout<<"\n  FEWEST-ROADS ROUTE: "<<from->name<<" to "<<to->name<<"\n";
    printRoute(path, pathLength);
    cout<<"  Number of roads(stops): "<<stops<<"\n";
    cout<<"  Length of this route   : "<<distance<<" meters\n";

    history.push("Route(fewest roads): " + from->name + " -> " + to->name +
                 ", " + intToString(stops) + " road(s)");
}

//6.5(neighbours) and6.3(DFS)
void CampusNavigator::nearbyPlaces()const{
    showPlaceNames();
    Place* p= askPlaceByName("Enter a place name: ");
    if(p== NULL){
        return;
    }
    cout<<"\n";
    campusMap.displayNeighbours(p->id);

    int order[MAX_PLACES + 1];
    int visited= campusMap.dfsReachable(p->id, order);
    cout<<"\n  All places reachable from "<<p->name<<"(Depth-First Search order):\n";
    if(visited <= 1){
        cout<<"   (none)\n";
        return;
    }
    for(int i= 1; i < visited; i++){ //order[0] is the place itself
        cout<<"    "<<i<<". "<<campusMap.getName(order[i])<<"\n";
    }
}

//Feature 7 -7.3 to 7.6
void CampusNavigator::historyMenu(HistoryStack& history){
    bool back= false;
    while(!back){
        printTitle("SEARCH HISTORY");
        cout<<"  1. View history(newest first)\n";
        cout<<"  2. Show the latest entry(peek)\n";
        cout<<"  3. Undo - remove the latest entry(pop)\n";
        cout<<"  4. Clear the whole history\n";
        cout<<"  0. Back\n";
        int choice= readInt("Enter your choice: ", 0, 4);
        cout<<"\n";

        string entry;
        if(choice== 1){
            history.display();
        } else if(choice== 2){
            if(history.peek(entry)){
                cout<<"  Latest entry: "<<entry<<"\n";
            } else{
                cout<<"  Your search history is empty.\n";
            }
        } else if(choice== 3){
            if(history.pop(entry)){
                cout<<"  Removed: "<<entry<<"\n";
            } else{
                cout<<"  Your search history is empty.\n";
            }
        } else if(choice== 4){
            history.clear();
            cout<<"  History cleared.\n";
        } else{
            back= true;
        }
        if(!back){
            pauseScreen();
        }
    }
}

//8.1, 8.2
void CampusNavigator::sendRequest(UserNode* user){
    printTitle("SEND FEEDBACK / REQUEST");
    cout<<"  1. Feedback\n";
    cout<<"  2. Missing Place\n";
    cout<<"  3. Missing Road\n";
    int choice= readInt("Choose the type: ", 1, 3);
    string type=(choice== 1) ? "Feedback" :(choice== 2) ? "Missing Place" : "Missing Road";

    string message= readNonEmpty("Type your message(max 100 characters): ", 100);
    requests.enqueue(user->username, type, message);
    saveRequests(requests);
    cout<<"  Thank you! Your request was sent. Pending requests in the queue: "
        <<requests.getCount()<<"\n";
}
