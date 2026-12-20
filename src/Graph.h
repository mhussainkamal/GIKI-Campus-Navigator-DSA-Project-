//Graph.h - Features 5 and 6
//the map is an undirected weighted graph: vertex= place id, edge= road, weight= meters
//adjacency list, so a road A-B is stored twice(in adj[A] and in adj[B])
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Utils.h"
#include "Heap.h"
using namespace std;

struct EdgeNode{
    int to;
    int weight; //meters
    EdgeNode* next;

    EdgeNode(int t, int w) : to(t), weight(w), next(NULL){}
};

//plain array queue for BFS. every vertex goes in at most once so no wrap-around is needed
class IntQueue{
private:
    int items[MAX_PLACES + 1];
    int front;
    int rear;

public:
    IntQueue(): front(0), rear(-1){}

    bool isEmpty()const{
        return front > rear;
    }

    void enqueue(int value){
        rear++;
        items[rear]= value;
    }

    int dequeue(){
        int value= items[front];
        front++;
        return value;
    }
};

class Graph{
private:
 //no copying, same reason as PlaceList
    Graph(const Graph&);
    Graph& operator=(const Graph&);

    EdgeNode* adj[MAX_PLACES + 1]; //index 0 not used
    bool exists[MAX_PLACES + 1];
    string names[MAX_PLACES + 1];
    int vertexCount;
    int edgeCount;

 //adds at the front of adj[from]
    void insertEdge(int from, int to, int weight){
        EdgeNode* newEdge= new EdgeNode(to, weight);
        newEdge->next= adj[from];
        adj[from]= newEdge;
    }

 //removes only from -> to
    bool removeEdgeOneWay(int from, int to){
        EdgeNode* previous= NULL;
        EdgeNode* current= adj[from];
        while(current != NULL && current->to != to){
            previous= current;
            current= current->next;
        }
        if(current== NULL){
            return false;
        }
        if(previous== NULL){
            adj[from]= current->next;
        } else{
            previous->next= current->next;
        }
        delete current;
        return true;
    }

 //6.3 - recursive DFS
    void dfsVisit(int v, bool visited[], int order[], int& count) const{
        visited[v]= true;
        order[count]= v;
        count++;
        for(EdgeNode* e= adj[v]; e != NULL; e= e->next){
            if(!visited[e->to]){
                dfsVisit(e->to, visited, order, count);
            }
        }
    }

public:
    Graph(): vertexCount(0), edgeCount(0){
        for(int i= 0; i <= MAX_PLACES; i++){
            adj[i]= NULL;
            exists[i]= false;
            names[i]= "";
        }
    }

    ~Graph(){
        for(int i= 0; i <= MAX_PLACES; i++){
            EdgeNode* current= adj[i];
            while(current != NULL){
                EdgeNode* toDelete= current;
                current= current->next;
                delete toDelete;
            }
            adj[i]= NULL;
        }
    }

    bool hasVertex(int id) const{
        return id >= 1 && id <= MAX_PLACES && exists[id];
    }

 //5.1
    bool addVertex(int id, const string& name){
        if(id < 1 || id > MAX_PLACES || exists[id]){
            return false;
        }
        exists[id]= true;
        names[id]= name;
        vertexCount++;
        return true;
    }

    bool hasEdge(int a, int b) const{
        if(!hasVertex(a) || !hasVertex(b)){
            return false;
        }
        for(EdgeNode* e= adj[a]; e != NULL; e= e->next){
            if(e->to== b){
                return true;
            }
        }
        return false;
    }

 //-1 if there is no road
    int getWeight(int a, int b) const{
        if(!hasVertex(a) || !hasVertex(b)){
            return -1;
        }
        for(EdgeNode* e= adj[a]; e != NULL; e= e->next){
            if(e->to== b){
                return e->weight;
            }
        }
        return -1;
    }

 //5.1 / 9.5 - a road is stored in both directions
    bool addEdge(int a, int b, int weight){
        if(!hasVertex(a) || !hasVertex(b) || a== b || weight <= 0){
            return false;
        }
        if(hasEdge(a, b)){
            return false;
        }
        insertEdge(a, b, weight);
        insertEdge(b, a, weight);
        edgeCount++;
        return true;
    }

 //9.6
    bool removeEdge(int a, int b){
        if(!hasEdge(a, b)){
            return false;
        }
        removeEdgeOneWay(a, b);
        removeEdgeOneWay(b, a);
        edgeCount--;
        return true;
    }

 //9.3 - removes the place and all its roads
    bool removeVertex(int id){
        if(!hasVertex(id)){
            return false;
        }
        EdgeNode* current= adj[id];
        while(current != NULL){
            removeEdgeOneWay(current->to, id); //other side of the road
            EdgeNode* toDelete= current;
            current= current->next;
            delete toDelete;
            edgeCount--;
        }
        adj[id]= NULL;
        exists[id]= false;
        names[id]= "";
        vertexCount--;
        return true;
    }

    int getVertexCount()const{
        return vertexCount;
    }

    int getEdgeCount()const{
        return edgeCount;
    }

    int getDegree(int id) const{
        int degree= 0;
        if(hasVertex(id)){
            for(EdgeNode* e= adj[id]; e != NULL; e= e->next){
                degree++;
            }
        }
        return degree;
    }

    string getName(int id) const{
        if(hasVertex(id)){
            return names[id];
        }
        return "";
    }

    int getPathDistance(const int path[], int pathLength) const{
        int total= 0;
        for(int i= 0; i + 1 < pathLength; i++){
            total += getWeight(path[i], path[i + 1]);
        }
        return total;
    }

 //every road once(a < b), used when saving roads.txt
    int getEdges(int a[], int b[], int w[], int maxCount) const{
        int count= 0;
        for(int u= 1; u <= MAX_PLACES; u++){
            if(!exists[u]){
                continue;
            }
            for(EdgeNode* e= adj[u]; e != NULL; e= e->next){
                if(u < e->to && count < maxCount){
                    a[count]= u;
                    b[count]= e->to;
                    w[count]= e->weight;
                    count++;
                }
            }
        }
        return count;
    }

 //6.5
    void displayNeighbours(int id) const{
        if(!hasVertex(id)){
            return;
        }
        if(adj[id]== NULL){
            cout<<"  "<<names[id]<<" has no roads yet.\n";
            return;
        }
        cout<<"  Places directly connected to "<<names[id]<<":\n";
        for(EdgeNode* e= adj[id]; e != NULL; e= e->next){
            cout<<"    - "<<left<<setw(26)<<names[e->to]
                <<right<<setw(6)<<e->weight<<" m\n";
        }
        cout<<left;
    }

 //5.2 / 9.7
    void displayAdjacencyList()const{
        cout<<"ADJACENCY LIST (place -> connected places with distance)\n";
        printLine('-', 64);
        for(int v= 1; v <= MAX_PLACES; v++){
            if(!exists[v]){
                continue;
            }
            cout<<"["<<v<<"] "<<names[v]<<" -> ";
            if(adj[v]== NULL){
                cout<<"(no roads)";
            }
            for(EdgeNode* e= adj[v]; e != NULL; e= e->next){
                cout<<names[e->to]<<"("<<e->weight<<" m)";
                if(e->next != NULL){
                    cout<<", ";
                }
            }
            cout<<"\n";
        }
        cout<<"Places: "<<vertexCount<<"   Roads: "<<edgeCount<<"\n";
    }

 //5.3
    void displayAdjacencyMatrix()const{
        int ids[MAX_PLACES];
        int n= 0;
        for(int v= 1; v <= MAX_PLACES; v++){
            if(exists[v]){
                ids[n]= v;
                n++;
            }
        }
        cout<<"ADJACENCY MATRIX (row/column= place ID, value= road length, 0= no road)\n";
        printLine('-', 64);
        if(n== 0){
            cout<<"  No places on the map.\n";
            return;
        }
        cout<<right<<setw(5)<<" ";
        for(int c= 0; c < n; c++){
            cout<<setw(5)<<ids[c];
        }
        cout<<"\n";
        for(int r= 0; r < n; r++){
            cout<<setw(5)<<ids[r];
            for(int c= 0; c < n; c++){
                int w= getWeight(ids[r], ids[c]);
                cout<<setw(5) <<(w== -1 ? 0 : w);
            }
            cout<<"\n";
        }
        cout<<left;
    }

 //5.5 / 5.6 - dijkstra with the min heap, false if dest can't be reached
    bool shortestPath(int src, int dest, int path[], int& pathLength, int& totalDistance) const{
        pathLength= 0;
        totalDistance= 0;
        if(!hasVertex(src) || !hasVertex(dest)){
            return false;
        }

        int dist[MAX_PLACES + 1];
        int parent[MAX_PLACES + 1];
        bool done[MAX_PLACES + 1]; //distance is final
        for(int i= 0; i <= MAX_PLACES; i++){
            dist[i]= INF;
            parent[i]= -1;
            done[i]= false;
        }

        MinHeap heap;
        dist[src]= 0;
        heap.push(src, 0);

        while(!heap.isEmpty()){
            HeapNode top= heap.pop();
            int u= top.vertex;
            if(done[u]){ //old heap entry, ignore it
                continue;
            }
            done[u]= true;
            for(EdgeNode* e= adj[u]; e != NULL; e= e->next){
                int v= e->to;
                if(!done[v] && dist[u] + e->weight < dist[v]){
                    dist[v]= dist[u] + e->weight;
                    parent[v]= u;
                    heap.push(v, dist[v]);
                }
            }
        }

        if(dist[dest]== INF){
            return false;
        }

 //path is built from dest back to src, then reversed
        int backwards[MAX_PLACES + 1];
        int count= 0;
        for(int v= dest; v != -1; v= parent[v]){
            backwards[count]= v;
            count++;
        }
        for(int i= 0; i < count; i++){
            path[i]= backwards[count - 1 - i];
        }
        pathLength= count;
        totalDistance= dist[dest];
        return true;
    }

 //6.1 - BFS, the first time it reaches dest it has used the fewest roads
    bool fewestRoadsPath(int src, int dest, int path[], int& pathLength) const{
        pathLength= 0;
        if(!hasVertex(src) || !hasVertex(dest)){
            return false;
        }
        bool visited[MAX_PLACES + 1];
        int parent[MAX_PLACES + 1];
        for(int i= 0; i <= MAX_PLACES; i++){
            visited[i]= false;
            parent[i]= -1;
        }

        IntQueue queue;
        visited[src]= true;
        queue.enqueue(src);

        while(!queue.isEmpty()){
            int u= queue.dequeue();
            if(u== dest){
                break;
            }
            for(EdgeNode* e= adj[u]; e != NULL; e= e->next){
                if(!visited[e->to]){
                    visited[e->to]= true;
                    parent[e->to]= u;
                    queue.enqueue(e->to);
                }
            }
        }

        if(!visited[dest]){
            return false;
        }
        int backwards[MAX_PLACES + 1];
        int count= 0;
        for(int v= dest; v != -1; v= parent[v]){
            backwards[count]= v;
            count++;
        }
        for(int i= 0; i < count; i++){
            path[i]= backwards[count - 1 - i];
        }
        pathLength= count;
        return true;
    }

 //fills order[](start first), returns how many places were visited
    int dfsReachable(int start, int order[]) const{
        if(!hasVertex(start)){
            return 0;
        }
        bool visited[MAX_PLACES + 1];
        for(int i= 0; i <= MAX_PLACES; i++){
            visited[i]= false;
        }
        int count= 0;
        dfsVisit(start, visited, order, count);
        return count;
    }

 //6.4 - DFS from the first place, anything not visited means the map is split
    bool checkConnectivity()const{
        if(vertexCount== 0){
            cout<<"  Map check: there are no places on the map yet.\n";
            return true;
        }
        int first= 0;
        for(int v= 1; v <= MAX_PLACES; v++){
            if(exists[v]){
                first= v;
                break;
            }
        }
        int order[MAX_PLACES + 1];
        int visitedCount= dfsReachable(first, order);

        if(visitedCount== vertexCount){
            cout<<"  Map check: OK - every place can be reached from every other place.\n";
            return true;
        }

        bool seen[MAX_PLACES + 1];
        for(int i= 0; i <= MAX_PLACES; i++){
            seen[i]= false;
        }
        for(int i= 0; i < visitedCount; i++){
            seen[order[i]]= true;
        }
        cout<<"  WARNING: " <<(vertexCount - visitedCount)
            <<" place(s) cannot be reached from "<<names[first]<<":\n";
        for(int v= 1; v <= MAX_PLACES; v++){
            if(exists[v] && !seen[v]){
                cout<<"    - "<<names[v]<<"(ID "<<v<<")\n";
            }
        }
        cout<<"  Add roads to connect them.\n";
        return false;
    }
};

#endif
