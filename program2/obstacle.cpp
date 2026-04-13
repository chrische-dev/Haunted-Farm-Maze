/***************************************************************
 *  File: obstacle.cpp
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This file implements the member functions for the `obstacle`
 *  class and its derived maze classes. It handles construction,
 *  deep copying, destruction, and operator overloading to manage
 *  dynamically allocated character arrays and string data.
 *
 *  Features:
 *  - Implements deep copy logic for C-string members
 *  - Defines overloaded assignment and comparison operators
 *  - Manages dynamic memory with proper cleanup in destructors
 *  - Handles I/O stream operators for displaying and loading data
 *
 *  Note:
 *  Each derived maze class builds on these base behaviors to add
 *  its own specialized data and functionality, but memory safety
 *  always depends on proper handling here in the base class.
 ***************************************************************/

 #include "obstacle.h"

obstacle::obstacle() : location(nullptr), instruction(""), monster(""){}

obstacle::obstacle(const char * location_input, const string & instruction_input, const string  & monster_input) :
                   location(nullptr), instruction(instruction_input), monster(monster_input)
{
    location = new char[strlen(location_input)+1];
    strcpy(location, location_input);
}

obstacle::obstacle(const obstacle & object) : location(nullptr), instruction(object.instruction), monster(object.monster)
{
    location = new char[strlen(object.location)+1];
    strcpy(location, object.location);
}

obstacle::~obstacle()
{
    delete [] location;
    location = nullptr;
}

obstacle & obstacle::operator=(const obstacle & object)
{
    if(this == &object)
    {
        return *this;
    }

    delete [] location;

    if(object.location)
    {
        location = new char[strlen(object.location)+1];
        strcpy(location, object.location);
    }

    instruction = object.instruction;
    monster = object.monster;

    return *this;
}

ostream & operator<<(ostream & out, const obstacle & source)
{
    if(!source.location)
        return out;

    out << "The location is " << source.location <<endl;
    out << "The instruction is " <<source.instruction <<endl;
    out << "The monster you have encountered is " <<source.monster <<endl;
    return out;
}

istream & operator>>(istream & in, obstacle & source)
{
    string temp;

    cout << "Enter haunted location: " <<endl;
    getline(in, temp);
    delete [] source.location;
    source.location = new char[temp.length() + 1];
    strcpy(source.location, temp.c_str());


    cout << "Enter the instructions: " <<endl;
    getline(in, source.instruction);

    cout << "Enter the monster's name: " <<endl;
    getline(in, source.monster);

    return in;
}


bool obstacle::operator==(const char * location_input) const
{
    return(strcmp(location, location_input)== 0);
}

childMaze::childMaze() : candy(nullptr), candy_stock(0), toy(""), guardian_age(0){}

childMaze::childMaze(const char * location_input, const string & instruction_input, const string & monster_input, const char * candy_input, const int & stock_input, const string & toy_input, const int & guardian_input) : obstacle(location_input, instruction_input, monster_input), candy(nullptr),candy_stock(stock_input), toy(toy_input), guardian_age(guardian_input)
{
    candy = new char[strlen(candy_input)+1];
    strcpy(candy, candy_input);
}

childMaze::childMaze(const childMaze & object) : obstacle(object), candy(nullptr), candy_stock(object.candy_stock), toy(object.toy), guardian_age(object.guardian_age)
{
    candy = new char[strlen(object.candy)+1];
    strcpy(candy, object.candy);
}

childMaze::~childMaze()
{
    delete [] candy;
    candy = nullptr;
}

childMaze & childMaze::operator=(const childMaze & source)
{
    if(this == &source)
    {
        return *this;
    }

    delete [] source.candy;

    obstacle::operator=(source);
    
    if(source.candy)
    {
        candy = new char[strlen(source.candy)+1];
        strcpy(candy, source.candy);
    }

    toy = source.toy;
    guardian_age = source.guardian_age;

    return * this;
}

ostream & operator<<(ostream & out, const childMaze & source)
{
    out << static_cast<const obstacle&>(source);

    out<< "The candy you got is " <<source.candy <<endl;
    out << "Your toy reward is a " <<source.toy <<endl << endl;

    return out;
}

istream & operator>>(istream & in, childMaze & source)
{
    operator>>(in, static_cast<obstacle&>(source));

    string temp;

    cout << "Enter candy reward: ";
    getline(in, temp);
    delete [] source.candy;
    source.candy = new char[temp.length() + 1];
    strcpy(source.candy, temp.c_str());

    cout << "Enter the candy stock: " <<endl;
    in >> source.candy_stock;

    cout << "Enter the toy reward: " <<endl;
    getline(in, source.toy);

    cout << "Enter the age requirement: " <<endl;
    in >> source.guardian_age; 
    return in;
}
bool childMaze::operator-=(int & candy_total) //checks if child has more candy than the candy limit
{
    if(candy_stock == 0)
    {
        return true;
    }
    else
    {
        candy_stock -=1;
        ++candy_total;
        return false;
    }
    
}

bool childMaze::operator>=(const int & guardian_input)
{
    if(guardian_age > guardian_input)
    {
        cout << "Your guardian is too young to take you into the maze" <<endl;
        return false; 
    }

    return guardian_age >= guardian_input;
    
}

bool childMaze::operator<=(const int & guardian_input)
{
    if(guardian_age <= guardian_input)
    {
        cout << "Your guardian is over 18 you can enter!" <<endl;
        return true;
    }
        return guardian_age <= guardian_input;
}

teenMaze::teenMaze() : lost(0), scare_message(""), candy_type(""){}

teenMaze::teenMaze(const char * location_input, const string & instruction_input, const string & monster_input, const int & lost_input, const string & message_input, const string & type_input) : obstacle(location_input, instruction_input, monster_input), lost(lost_input), scare_message(message_input), candy_type(type_input)
{}

teenMaze::teenMaze(const teenMaze & object) : obstacle(object), lost(object.lost), scare_message(object.scare_message), candy_type(object.candy_type) {}


ostream & operator<<(ostream & out, const teenMaze & source)
{
    out << static_cast<const obstacle&>(source);

    out << source.scare_message <<endl;
    out << "you recieved " << source.candy_type <<endl <<endl;

    return out;
}

istream & operator>>(istream & in, teenMaze & source)
{

    cout << "What is the scare message: " << endl;
    getline(in, source.scare_message);
    
    cout << "What candy type do you want to give: " <<endl;
    getline(in, source.scare_message);

    return in;
}

int teenMaze::operator-(int & direction_sense)
{
    --lost; //just remove intuition and direction sense and just decrement lost till it reaches 0 

    return lost;
}

int teenMaze::get_candy(string candy_bag[], int & i)
{

    candy_bag[i] = candy_type;

    ++i;
    return i;
}

    
    
adultMaze::adultMaze() : scare_scream(""),  age_requirement(0){}

adultMaze::adultMaze(const char * location_input, const string & instruction_input, const string & monster_input, const string & scream_input, const int & age_input): obstacle(location_input, instruction_input, monster_input),  scare_scream(scream_input), age_requirement(age_input) {}

adultMaze::adultMaze(const adultMaze & object) : obstacle(object), scare_scream(object.scare_scream), age_requirement(object.age_requirement){}

ostream & operator<<(ostream & out, const adultMaze & source)
{
    out << static_cast<const obstacle&>(source);

    out << "The scary scream is" << source.scare_scream <<endl;
    
    return out;
}

istream & operator>>(istream & in, adultMaze & source)
{
    cout << "What is the scary scream: " <<endl;
    getline(in, source.scare_scream);

    cout << "What is the age requiremnt: " <<endl;
    in >> source.age_requirement;

    return in;
}

bool adultMaze::operator<=(const int & age_input)
{
    if(age_requirement <= age_input)
    {
        return true;
    }
    else
    {
        return false;
    }
    return false;
}
    



