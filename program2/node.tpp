/***************************************************************
 *  File: node.tpp
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file contains the templated function implementations for
 *  the `node` class used in the Doubly Linked List (DLL). Each
 *  node holds a data object of type T (such as childMaze, teenMaze,
 *  or adultMaze) and maintains pointers to the next and previous
 *  nodes.
 *
 *  Features:
 *  - Fully templated for flexibility with multiple maze classes
 *  - Handles construction, deep copying, and cleanup of node links
 *  - Provides accessors and mutators for both next and previous nodes
 *  - Encapsulates a `class_data` object representing the maze type
 *
 *  Note:
 *  The node class does not handle dynamic memory for the T object
 *  itself. Instead, it relies on the DLL class for full list cleanup.
 *  This separation allows the node template to remain reusable across
 *  multiple object types and projects.
 ***************************************************************/

 #include "node.h"

template <typename T> //ALL functions need template declaration at the top so it is reuseable for any class we insert for T
node<T>::node() : next(nullptr), prev(nullptr){}

template <typename T>
node<T>::node(const T & object, int index) : class_data(object), position(index), next(nullptr), prev(nullptr){}  //we pass in any T object such as childMaze and we call the 
                                                                                //childMaze copy constructor and pass in the childMaze object from main to copy

template <typename T>
node<T>::~node()
{
    next = nullptr;
    prev = nullptr;
}

template <typename T>
void node<T>::set_next(node<T> *& next)
{
    this->next = next;
}

template <typename T>
void node<T>::set_prev(node<T> *& prev)
{
    this->prev = prev;
}

template <typename T>
node<T> *& node<T>::get_next()
{
    return next;
}

template <typename T>
node<T> *& node<T>::get_prev()
{
    return prev;
}

template <typename T>
T & node<T>::get_class()
{
    return class_data;
}
template <typename T>
int node<T>::get_index()
{
    return position; //returns the index
}
