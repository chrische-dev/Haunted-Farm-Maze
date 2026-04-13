/***************************************************************
 *  File: node.h
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file defines a templated Node class used by the Doubly
 *  Linked List (DLL) to store maze objects (Child, Teen, Adult).
 *  Each node contains one object of type T and pointers to the
 *  next and previous nodes, allowing bi-directional traversal.
 *
 *  Features:
 *  - Template-based to support multiple maze object types
 *  - Contains references to both next and previous nodes
 *  - Provides accessors and mutators for links and stored data
 *  - Works with DLL to manage insertion, traversal, and deletion
 *
 *  Note:
 *  The Node class stores a T object rather than inheriting from it,
 *  making it reusable across all maze types without rewriting DLL
 *  logic for each one.
 ***************************************************************/

#ifndef NODE_H    
#define NODE_H

template <typename T> //Template T so we can insert any maze here and work with the nodes
class node
{
    public:
    node();
    node(const T & object, int index);
    ~node();
    void set_next(node<T> *& next);
    void set_prev(node<T> *& prev);
    node<T> *& get_next();
    node<T> *& get_prev();
    T & get_class();
    int get_index();

    protected:
    T class_data; //node will have a T object inside of it 
    int position;              //node isn't a T object but has the T object inside of it
                  //this way we can access any class rather than inheriting only one class
                  //if we inherited only one maze class we cant use this node template for any other mazes
                  //thats why we have a T object inside of the node so we can reuse this node, and not have to write 3 different DLL 

    private:
    node<T> * next;
    node<T> * prev;
};

#include "node.tpp"

#endif
