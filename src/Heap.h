//Heap.h - min heap, used as the priority queue in dijkstra
//stored in an array: parent=(i-1)/2, children= 2i+1 and 2i+2
#ifndef HEAP_H
#define HEAP_H

#include "Utils.h"

//worst case is one push per directed road + the start node
const int HEAP_CAPACITY= 2 * MAX_ROADS + 10;

struct HeapNode{
    int vertex; //place id
    int dist; //best distance found so far
};

class MinHeap{
private:
    HeapNode data[HEAP_CAPACITY];
    int size;

    void swapNodes(int a, int b){
        HeapNode temp= data[a];
        data[a]= data[b];
        data[b]= temp;
    }

 //bubble up while smaller than the parent
    void siftUp(int i){
        while(i > 0){
            int parent=(i - 1) / 2;
            if(data[i].dist < data[parent].dist){
                swapNodes(i, parent);
                i= parent;
            } else{
                break;
            }
        }
    }

 //sink down while a child is smaller
    void siftDown(int i){
        while(true){
            int left= 2 * i + 1;
            int right= 2 * i + 2;
            int smallest= i;
            if(left < size && data[left].dist < data[smallest].dist){
                smallest= left;
            }
            if(right < size && data[right].dist < data[smallest].dist){
                smallest= right;
            }
            if(smallest== i){
                break;
            }
            swapNodes(i, smallest);
            i= smallest;
        }
    }

public:
    MinHeap(): size(0){}

    bool isEmpty()const{
        return size== 0;
    }

 //O(log n)
    bool push(int vertex, int dist){
        if(size >= HEAP_CAPACITY){
            return false;
        }
        data[size].vertex= vertex;
        data[size].dist= dist;
        siftUp(size);
        size++;
        return true;
    }

 //removes and returns the smallest, O(log n)
    HeapNode pop(){
        HeapNode top= data[0];
        size--;
        if(size > 0){
            data[0]= data[size]; //last item goes to the top and sinks down
            siftDown(0);
        }
        return top;
    }
};

#endif
