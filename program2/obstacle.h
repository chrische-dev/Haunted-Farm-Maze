/***************************************************************
 *  File: obstacle.h
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file defines the base class `obstacle` and its derived
 *  classes (`childMaze`, `teenMaze`, and `adultMaze`). Each maze
 *  type extends the base class to include unique properties and
 *  gameplay mechanics.
 *
 *  The `obstacle` class manages shared attributes like location,
 *  instructions, and monster names, while the child, teen, and
 *  adult maze classes add specialized data members such as candy
 *  rewards, scare levels, or age restrictions.
 *
 *  Features:
 *  - Demonstrates inheritance and operator overloading
 *  - Implements deep copy constructors and destructors
 *  - Uses dynamic memory for C-string management
 *  - Includes relational operators for gameplay validation
 *
 *  Note:
 *  This file serves as the foundation for all maze types. Proper
 *  destructor and copy semantics are required to prevent memory
 *  leaks due to dynamically allocated C-strings.
 ***************************************************************/

#include <iostream>
using namespace std;
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <vector>

//Chris Chen, chrische@pdx.edu, CS302program #2

class obstacle 
{
    public:
    obstacle();
    obstacle(const char * location_input, const string & instruction_input, const string & monster_input);
    obstacle(const obstacle & object);
    ~obstacle();
    obstacle & operator=(const obstacle & object);
    friend ostream & operator<<(ostream & out, const obstacle & source);
    friend istream & operator>>(istream & in, obstacle & source);
    bool operator==(const char * location_input) const;



    private:
    char * location;
    string instruction;
    string monster;
};

class childMaze : public obstacle
{
    public:
    childMaze();
    childMaze(const char * location_input, const string & instruction_input, const string & monster_input, 
              const char * candy_input, const int & candy_stock, const string & toy_input, const int & guardian_input);
    childMaze(const childMaze & object);
    ~childMaze();
    childMaze & operator=(const childMaze & source);
    friend ostream & operator<<(ostream & out, const childMaze & source);   //display function calls base class's too
    friend istream & operator >>(istream & in, childMaze & source);
    bool operator-=(int & candy_total);
    bool operator>=(const int & guardian_input); //check guardian age functions
    bool operator<=(const int & guardian_input);
    

    private:
    char * candy;
    int candy_stock;
    string toy;
    int guardian_age;
};

class teenMaze : public obstacle
{
    public:
    teenMaze();
    teenMaze(const char * location_input, const string & instruction_input, const string & monster_input, const int & lost_input,
             const string & message_input, const string & type_input);
    teenMaze(const teenMaze & object);
    
    friend ostream & operator<<(ostream & out, const teenMaze & source);
    friend istream & operator>>(istream & in, teenMaze & source);
    int operator-(int & direction_sense);
    int get_candy(string candy_bag[], int & i);
    

    private:
    int lost;
    string scare_message;
    string candy_type;
};


class adultMaze : public obstacle
{
    public:
    adultMaze();
    adultMaze(const char * location_input, const string & instruction_input, const string & monster_input, const string & scream_input, const int & age_input);
    adultMaze(const adultMaze & object);

    // == operator overload function to check age
    friend ostream & operator<<(ostream & out, const adultMaze & source);
    friend istream & operator>>(istream & in, adultMaze & source);
    bool operator<=(const int & age_input); //check guardian age functions
    //output to scare 

    

    private:
    string scare_scream;
    int age_requirement;
};


