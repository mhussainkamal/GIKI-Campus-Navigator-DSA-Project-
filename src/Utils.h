//Utils.h - constants and small helper functions used by all the other files
#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstddef>
#include <cctype>
#include <sstream>
using namespace std;

const int MAX_PLACES= 50; //ids go from 1 to 50
const int MAX_ROADS= MAX_PLACES *(MAX_PLACES - 1) / 2; //max possible roads
const int INF= 1000000000;
const double WALKING_SPEED= 80.0; //meters per minute
const int MAX_NAME_LENGTH= 25;

//so "library" and "Library" are treated as the same name
inline string toLower(const string& text){
    string result= text;
    for(size_t i= 0; i < result.length(); i++){
        result[i]=(char)tolower((unsigned char)result[i]);
    }
    return result;
}

inline string trim(const string& text){
    size_t start= 0;
    size_t end= text.length();
    while(start < end && isspace((unsigned char)text[start])){
        start++;
    }
    while(end > start && isspace((unsigned char)text[end - 1])){
        end--;
    }
    return text.substr(start, end - start);
}

//both strings should already be lower case
inline bool startsWith(const string& text, const string& prefix){
    if(prefix.length()> text.length()){
        return false;
    }
    return text.compare(0, prefix.length(), prefix)== 0;
}

inline bool containsSpace(const string& text){
    return text.find(' ') != string::npos;
}

inline string intToString(int value){
    ostringstream out;
    out<<value;
    return out.str();
}

//text -> int without exceptions, returns false if it isn't a valid number
inline bool stringToInt(const string& text, int& value){
    if(text.empty()){
        return false;
    }
    size_t i= 0;
    bool negative= false;
    if(text[0]== '-'){
        negative= true;
        i= 1;
    }
    if(i >= text.length()){
        return false;
    }
    int result= 0;
    for(; i < text.length(); i++){
        if(text[i] < '0' || text[i] > '9'){
            return false;
        }
        if(result > 99999999){ //too big, would overflow
            return false;
        }
        result= result * 10 +(text[i] - '0');
    }
    value= negative ? -result : result;
    return true;
}

//all input goes through this. '|' becomes '/' because | is the separator in the data files
inline string readLine(const string& prompt){
    cout<<prompt;
    string line;
    if(!getline(cin, line)){ //input closed(EOF)
        cout<<"\n\nInput ended. Closing the program.\n";
        exit(0);
    }
    line= trim(line);
    for(size_t i= 0; i < line.length(); i++){
        if(line[i]== '|'){
            line[i]= '/';
        }
    }
    return line;
}

//keeps asking until the number is in range
inline int readInt(const string& prompt, int minValue, int maxValue){
    while(true){
        string line= readLine(prompt);
        int value= 0;
        if(stringToInt(line, value) && value >= minValue && value <= maxValue){
            return value;
        }
        cout<<"  Invalid input. Please enter a number from "<<minValue
            <<" to "<<maxValue<<".\n";
    }
}

inline string readNonEmpty(const string& prompt, int maxLength){
    while(true){
        string line= readLine(prompt);
        if(line.empty()){
            cout<<"  This field cannot be empty.\n";
        } else if((int)line.length()> maxLength){
            cout<<"  Too long(maximum "<<maxLength<<" characters).\n";
        } else{
            return line;
        }
    }
}

inline void printLine(char ch= '=', int width= 64){
    cout<<string(width, ch)<<"\n";
}

inline void printTitle(const string& title){
    cout<<"\n";
    printLine('=');
    cout<<"  "<<title<<"\n";
    printLine('=');
}

inline void pauseScreen(){
    readLine("\nPress Enter to continue...");
}

#endif
