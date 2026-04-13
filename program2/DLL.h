/***************************************************************
 *  File: dll.h
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file defines a templated Doubly Linked List (DLL) class
 *  used to manage maze objects (childMaze, teenMaze, adultMaze).
 *  The DLL supports recursive insertion, traversal, retrieval,
 *  and removal of dynamically allocated nodes.
 *
 *  Features:
 *  - Template-based to handle multiple maze types
 *  - Recursive functions for insert, display, and remove_all
 *  - Wrapper functions for safety and readability
 *  - Proper dynamic memory management to prevent leaks
 *
 *  Note:
 *  The DLL is the core data structure connecting all maze nodes.
 *  Each node contains an object and pointers to its next and
 *  previous nodes.
 ***************************************************************/

#ifndef DLL_H
#define DLL_H
#include "node.h"

template <typename T>
class DLL
{
    public:
    DLL();
    DLL(DLL & source);
    ~DLL();
    bool insert(const T & to_add);
    bool remove(const char * location_input);
    bool display_all();
    bool retrieve();  //display reward /scare message function call << operator;
    bool remove_all();

    bool move_forward();
    bool move_back();
    bool check_location();

    bool guest_age_check(const int & guardian_input); //kidmaze getter
    bool candy_stock_check(int & candy_total); //kid maze getter
    int direction_check(int & direction_sense); //teen maze getter
    bool adult_check(int & age_input); //adult maze getter
    bool get_candy_bag(string candy_bag[], int & i);


    private:
    node<T> * head;
    node<T> * tail;
    node<T> * current;

    int total_nodes;

    bool copy(node<T> *& dest, node<T> * head);  //these functions only get called if we are using recursion if not the base cases in the top functions take care 
    bool insert(node<T> *& head, const T & to_add, int & total_nodes);
    bool remove(node<T> *& head, const char * location_input);
    bool display_all(node<T> * head);
    bool remove_all(node<T> *& head);
};

#include "DLL.tpp"

#endif
