//Sorting.h - Feature 4
//everything here works on a copy(array) of the places, so the list and the tree never change
#ifndef SORTING_H
#define SORTING_H

#include <string>
#include "Utils.h"
#include "Place.h"
using namespace std;

//4.2 - merges arr[left..mid] and arr[mid+1..right], temp is a helper array
inline void mergeHalves(Place arr[], Place temp[], int left, int mid, int right){
    int i= left;
    int j= mid + 1;
    int k= left;
    while(i <= mid && j <= right){
        if(toLower(arr[i].name) <= toLower(arr[j].name)){
            temp[k]= arr[i];
            i++;
        } else{
            temp[k]= arr[j];
            j++;
        }
        k++;
    }
    while(i <= mid){
        temp[k]= arr[i];
        i++;
        k++;
    }
    while(j <= right){
        temp[k]= arr[j];
        j++;
        k++;
    }
    for(int x= left; x <= right; x++){
        arr[x]= temp[x];
    }
}

inline void mergeSortByName(Place arr[], Place temp[], int left, int right){
    if(left >= right){
        return;
    }
    int mid= left +(right - left) / 2;
    mergeSortByName(arr, temp, left, mid);
    mergeSortByName(arr, temp, mid + 1, right);
    mergeHalves(arr, temp, left, mid, right);
}

//4.3
inline void insertionSortByDistance(Place arr[], int n){
    for(int i= 1; i < n; i++){
        Place key= arr[i];
        int j= i - 1;
        while(j >= 0 && arr[j].distance > key.distance){
            arr[j + 1]= arr[j];
            j--;
        }
        arr[j + 1]= key;
    }
}

//4.5 - linear search, copies the matching places into result[]
inline int filterByCategory(const Place arr[], int n, const string& category, Place result[]){
    int found= 0;
    for(int i= 0; i < n; i++){
        if(toLower(arr[i].category)== toLower(category)){
            result[found]= arr[i];
            found++;
        }
    }
    return found;
}

//returns the index or -1, and counts the comparisons
inline int linearSearchByName(const Place arr[], int n, const string& name, int& comparisons){
    string target= toLower(name);
    comparisons= 0;
    for(int i= 0; i < n; i++){
        comparisons++;
        if(toLower(arr[i].name)== target){
            return i;
        }
    }
    return -1;
}

//4.6 - array has to be sorted by name already
inline int binarySearchByName(const Place arr[], int n, const string& name, int& comparisons){
    string target= toLower(name);
    int low= 0;
    int high= n - 1;
    comparisons= 0;
    while(low <= high){
        int mid= low +(high - low) / 2;
        string midName= toLower(arr[mid].name);
        comparisons++;
        if(midName== target){
            return mid;
        }
        if(midName < target){
            low= mid + 1;
        } else{
            high= mid - 1;
        }
    }
    return -1;
}

#endif
