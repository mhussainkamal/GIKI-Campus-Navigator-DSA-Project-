//BST.h - Feature 3
//key= place name in lower case, each node also keeps the address of the Place in the linked list
//smaller names go left, bigger go right. most functions are recursive
#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "Utils.h"
#include "Place.h"
using namespace std;

struct BSTNode{
    string key;
    Place* place; //points into the linked list
    BSTNode* left;
    BSTNode* right;

    BSTNode(const string& k, Place* p) : key(k), place(p), left(NULL), right(NULL){}
};

class BST{
private:
 //no copying, same reason as PlaceList
    BST(const BST&);
    BST& operator=(const BST&);

    BSTNode* root;
    int nodeCount;

 //3.2
 //'inserted' tells the caller if a node was really added
    BSTNode* insertRec(BSTNode* node, const string& key, Place* p, bool& inserted){
        if(node== NULL){
            inserted= true;
            return new BSTNode(key, p);
        }
        if(key < node->key){
            node->left= insertRec(node->left, key, p, inserted);
        } else if(key > node->key){
            node->right= insertRec(node->right, key, p, inserted);
        } else{
            inserted= false; //duplicate name
        }
        return node;
    }

 //3.3
    Place* searchRec(BSTNode* node, const string& key) const{
        if(node== NULL){
            return NULL;
        }
        if(key== node->key){
            return node->place;
        }
        if(key < node->key){
            return searchRec(node->left, key);
        }
        return searchRec(node->right, key);
    }

 //3.5 - left, node, right= alphabetical
    void inorderRec(BSTNode* node) const{
        if(node== NULL){
            return;
        }
        inorderRec(node->left);
        printPlaceRow(*(node->place));
        inorderRec(node->right);
    }

 //3.4
 //names with the same prefix sit next to each other, so subtrees that can't match are skipped
    void prefixRec(BSTNode* node, const string& prefix, int& found) const{
        if(node== NULL){
            return;
        }
        if(startsWith(node->key, prefix)){
            prefixRec(node->left, prefix, found);
            if(found== 0){ //header only once
                printPlaceHeader();
            }
            printPlaceRow(*(node->place));
            found++;
            prefixRec(node->right, prefix, found);
        } else if(prefix < node->key){
            prefixRec(node->left, prefix, found);
        } else{
            prefixRec(node->right, prefix, found);
        }
    }

    BSTNode* findMin(BSTNode* node) const{
        while(node->left != NULL){
            node= node->left;
        }
        return node;
    }

 //3.6 - leaf, one child, two children
    BSTNode* removeRec(BSTNode* node, const string& key, bool& removed){
        if(node== NULL){
            return NULL;
        }
        if(key < node->key){
            node->left= removeRec(node->left, key, removed);
        } else if(key > node->key){
            node->right= removeRec(node->right, key, removed);
        } else{
            removed= true;
            if(node->left== NULL){
                BSTNode* rightChild= node->right;
                delete node;
                return rightChild;
            }
            if(node->right== NULL){
                BSTNode* leftChild= node->left;
                delete node;
                return leftChild;
            }
 //two children: copy the smallest node of the right subtree here, then delete that one
            BSTNode* successor= findMin(node->right);
            string successorKey= successor->key; //copy first, the node is deleted below
            node->key= successorKey;
            node->place= successor->place;
            bool ignored= false;
            node->right= removeRec(node->right, successorKey, ignored);
        }
        return node;
    }

 //3.7 - empty= 0, only root= 1
    int heightRec(BSTNode* node) const{
        if(node== NULL){
            return 0;
        }
        int leftHeight= heightRec(node->left);
        int rightHeight= heightRec(node->right);
        return 1 +(leftHeight > rightHeight ? leftHeight : rightHeight);
    }

 //post-order so the children go first
    void destroyRec(BSTNode* node){
        if(node== NULL){
            return;
        }
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    BST(): root(NULL), nodeCount(0){}

    ~BST(){
        destroyRec(root);
    }

 //3.2
    bool insert(Place* p){
        bool inserted= false;
        root= insertRec(root, toLower(p->name), p, inserted);
        if(inserted){
            nodeCount++;
        }
        return inserted;
    }

 //3.3 - not case sensitive
    Place* search(const string& name) const{
        return searchRec(root, toLower(name));
    }

 //3.4 - prints the matches, returns how many
    int searchPrefix(const string& prefix) const{
        int found= 0;
        prefixRec(root, toLower(prefix), found);
        return found;
    }

 //3.5
    void displayInOrder()const{
        if(root== NULL){
            cout<<"  The search tree is empty.\n";
            return;
        }
        printPlaceHeader();
        inorderRec(root);
        cout<<"  Total: "<<nodeCount<<" place(s)\n";
    }

 //3.6
    bool remove(const string& name){
        bool removed= false;
        root= removeRec(root, toLower(name), removed);
        if(removed){
            nodeCount--;
        }
        return removed;
    }

 //3.7
    int height()const{
        return heightRec(root);
    }

    int getCount()const{
        return nodeCount;
    }
};

#endif
