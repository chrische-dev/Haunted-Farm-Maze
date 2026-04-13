/***************************************************************
 *  File: DLL.tpp
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file contains the templated function implementations for
 *  the Doubly Linked List (DLL) class. The DLL manages maze node
 *  objects (Child, Teen, Adult) dynamically, supporting copying,
 *  traversal, and recursive deletion.
 *
 *  Features:
 *  - Fully templated to support multiple data types (maze objects)
 *  - Deep copy implementation using recursion
 *  - Recursive removal of all nodes to prevent memory leaks
 *  - Destructor ensures full cleanup of dynamically allocated nodes
 *  - Maintains head, tail, and current pointers for navigation
 *
 *  Note:
 *  The DLL works closely with the `node` class template to store
 *  data of type T. It provides modular list operations while 
 *  ensuring proper memory management for each inserted object.
 ***************************************************************/

 #include "DLL.h"

template <typename T>
DLL<T>::DLL() : head(nullptr), tail(nullptr), total_nodes(0){}

template <typename T>
DLL<T>::DLL(DLL & src)
{
    copy(this->head, src.head);
}

template <typename T>
DLL<T>::~DLL() 
{
    remove_all();
    head = nullptr;
    tail = nullptr;
    current = nullptr;
}

template <typename T>
bool DLL<T>::copy(node<T>*& dest, node<T> * src)
{

    //list is empty
    if(!src) 
    {
        dest = nullptr;
        return true;

    }
    //will stop when you get to the last node
    if(!src->get_next()) 
    {
        dest = new node<T>(*src);
        dest->set_next(nullptr);
        dest->set_prev(nullptr);

        this->tail = dest;

        return true;

    }
    dest = new node<T>(*src);//sets the dests data = src data
    dest->set_prev(nullptr);

     copy(dest->get_next(), src->get_next());
}


template <typename T>
bool DLL<T>::insert(const T & to_add)  //as we insert we will keep track of how many nodes have been inserted
{
    node<T> * null = nullptr;

    if(!head)  //if list is empty
    {
        node<T> * newNode = new node<T>(to_add, total_nodes); //we can pass private total_nodes to node constructor since 
        newNode->set_next(null);                              //this function is public and has access to our owen privte data we can
        newNode->set_prev(null);                              //total nodes will update each time we make a new node and this is how we
        head = newNode;                                       //will keep track of the index we are on. ex.(when we make our first node we add 1 to
        current = head;                                       //total nodes so when we create new node we use total_node to initialize our index
        total_nodes +=1;
        return true;
    }

    return insert(head, to_add, total_nodes);
}

template <typename T>
bool DLL<T>::insert(node<T> *& head, const T & to_add, int & total_nodes)
{
    node<T> * null = nullptr;
    if(head->get_next()== nullptr) //if we are at the last node
    {
        node<T> * newNode = new node<T>(to_add, total_nodes);
        head->set_next(newNode);
        newNode->set_prev(head);
        newNode->set_next(null);
        total_nodes +=1;

        return true;
    }

    return insert(head->get_next(), to_add, total_nodes);
}

template <typename T>
bool DLL<T>::remove(const char * location_input)
{
    if(!head) //if there is not list, nothing to remove
        return false;

    if(head->get_next() == nullptr)
    {
        if(head->get_class() == location_input)
        {
            delete head;
            head = nullptr;
            return true;
        }
    }

    return remove(head, location_input);
}

template <typename T>
bool DLL<T>::remove(node<T> *& head, const char * location_input)
{
    if(!head)
        return true;

    if(head->get_next() == nullptr) //if we are at the last node
    {
        if(head->get_class() == location_input)
        {
            delete head;
            head = nullptr;
            return true;
        }
    }
    if(head->get_class() == location_input)
    {
        node<T> * temp = head;
        head = head->get_next();
        head->set_prev(temp->get_prev());
        delete temp;
        return true;
    }

    return remove(head->get_next(), location_input);
}

template <typename T>
bool DLL<T>::remove_all()
{
    if(!head) //if list is empty
        return false;

    if(head->get_next() == nullptr)  //if theres only one node in the list
    {
        delete head;
        head = nullptr;
    }

    return remove_all(head);
}

template <typename T>
bool DLL<T>::remove_all(node<T> *& head)
{
    if(!head) //if we are empty success
    {
        return true;
    }

        node<T> * temp = head;
        head = head->get_next();
        delete temp;
        temp = nullptr;

        return remove_all(head);

}

template <typename T>
bool DLL<T>::retrieve()  //function to display the current nodes info
{
    if(!current) return false; //if list it empty
    
    cout << current->get_class();
    return true;

}


template <typename T>
bool DLL<T>::display_all()
{
    if(!head) return false; //if list is empty

    if(head->get_next() == nullptr) //if there is only one node
    {
        cout << head->get_class();
        return true;
    }

    return display_all(head);
}

template <typename T>
bool DLL<T>::display_all(node<T> * head)
{
    if(!head) return true; //if no nodes left to display success

    cout << head->get_class();

    return display_all(head->get_next());
}

template <typename T>
bool DLL<T>::move_forward() // based on answer in main we will traverse using current towards the end of the list
{
    if(current->get_next() == nullptr) //if we have reaches the end of the list/maze
    {
        cout <<endl;
        cout << "Congradulations you have completed the Maze!" <<endl;
        return true;
    }
    
    else if(current != nullptr) //if we  are not at the last node
    {
        current = current->get_next();
        return false;
    }
    return false;
}

template <typename T>
bool DLL<T>::move_back() //based on answer in main we will traverse backwards if user is getting answer wrong
{
    if(current->get_prev() == nullptr) //if we are at the first node
    {
        cout <<"You are at the beginning of the maze" <<endl;
        return false;
    }

    else if(current->get_prev() != nullptr) //if we arent at the first node
    {
        current = current->get_prev();
        return true;
    }

    return true;
}


template <typename T>
bool DLL<T>::check_location()
{
   // if(current != nullptr)
    //{
        cout << "your location is " << current->get_index() <<endl;
        cout << "This maze has "<< total_nodes << " locations" <<endl;
        return true;
    //}

    //return false;
}

template <typename T>
bool DLL<T>::guest_age_check(const int & guardian_input)  //getter function calls <= and >= to check the guardians age vs required age
{

   if(head->get_class() <= guardian_input) //is our nodes guest age is <= to guardian's age from user
   {
       return true;
   }

   else if(head->get_class() >= guardian_input) //vice versa
   {
       return false;
   }

   return false;

}

template <typename T>
bool DLL<T>::candy_stock_check(int & candy_total) //getter function calls -= operator overload to check candy limit
{
   if(current->get_class() -= candy_total) return true; //if our candy stock has not reached zero return true

   else
       return false;

    return false;

}

template <typename T>
int DLL<T>::direction_check(int & direction_sense)
{
    int result = current->get_class() - direction_sense; //if user guesses incorrect their direction sense/ perception goes down

    return result;
}

template <typename T>
bool DLL<T>::adult_check(int & age_input)
{
    if(head->get_class() <= age_input) //if users age is greater or equal to 18
    {
        return true;
    }
    else
    {
        return false;
    }
    return false;
}

template <typename T>
bool DLL<T>::get_candy_bag(string candy_bag[], int & i)
{
    current->get_class().get_candy(candy_bag, i); //stores candy in array
    return true;
}





    


        

        
