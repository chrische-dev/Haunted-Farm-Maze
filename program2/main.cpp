/***************************************************************
 *  Program 2: Haunted Farm Maze Game
 *  Class: CS302 - Data Structures
 *  Author: Chris Chen
 *  Date: November 2025
 *
 *  Description:
 *  This program simulates a haunted farm attraction featuring
 *  three different mazes — Child Maze, Teen Maze, and Adult Maze.
 *  Each maze type has its own unique challenges, monsters, and
 *  rewards. The program demonstrates the use of templates,
 *  dynamic memory management, recursion, and operator overloading
 *  with a doubly linked list (DLL) data structure
 Each maze type represents increasing difficulty and maturity
 *  level. Memory management and destructor behavior are crucial
 *  to ensure there are no leaks during runtime.
 ***************************************************************/

#include "obstacle.h"
#include "DLL.h"
#include <stdexcept>


int main()
{
    DLL<childMaze> list;
    int candy_total = 0;

    string candy_bag[100];


    childMaze c1("pizza room", "go forward", "chicken", "nerds", 3, "Iron Man", 18);
    childMaze c2("duck pond", "go back", "quack", "M&M's", 3, "lego batman", 18);
    childMaze c3("lego city", "go back", "Tommy", "skittles", 3, "legos", 18);
    childMaze c4("haunted classroom", "go forward", "shadow kid", "Twix", 3, "Spider-Man", 18);
    list.insert(c1);
    list.insert(c2);
    list.insert(c3);
    list.insert(c4);

    int i = 0;
    int direction_sense = 3;                           //this will all be for teen maze 
    DLL<teenMaze> list2;
    teenMaze t1("brawl", "get out", "el primo", 10, "BOO!", "gummies");
    teenMaze t2("graveyard", "watch your step", "Zombie", 8, "Brains!", "Skittles");
    teenMaze t3("haunted_house", "find the exit", "Ghost", 12, "Boo-hoo!", "Twix");
    teenMaze t4("dark_forest", "follow the light", "Werewolf", 15, "Howl!", "Snickers");
    teenMaze t5("pumpkin_patch", "collect the pumpkins", "Scarecrow", 6, "Boo Y'all!", "Reese’s");
    teenMaze t6("cemetery", "avoid the tombs", "Vampire", 9, "Bleh!", "KitKat");
    teenMaze t7("abandoned_school", "find the key", "Poltergeist", 11, "BOO!", "Milky Way");
    list2.insert(t1);
    list2.insert(t2);
    list2.insert(t3);
    list2.insert(t4);
    list2.insert(t5);
    list2.insert(t6);
    list2.insert(t7);

    DLL<adultMaze> list3;
    adultMaze a1("portland", "leave now!", "edp445", "AHAHASKSKJSJJAK!!!!", 18);
    adultMaze a2("catacombs", "find the hidden key!", "vampire", "HISSsssHH!!!", 21);
    adultMaze a3("abandoned factory", "shut down the power", "ghost worker", "CLANGGGG!", 25);
    adultMaze a4("haunted woods", "don’t lose the lantern!", "werewolf", "HOOOOOWL!!!", 30);
    adultMaze a5("graveyard", "dig for the truth", "skeleton", "RATTLERATTLE!!!", 27);
    adultMaze a6("burnt motel", "find your room number", "demon maid", "HEHEHEEEE!!!", 32);
    adultMaze a7("underground tunnel", "escape before it floods", "mutant", "SPLASHHHH!!!", 22);
    adultMaze a8("abandoned subway", "fix the rail switch", "shadow passenger", "SCREEEEE!!!", 28);
    adultMaze a9("castle dungeon", "break the chains", "executioner", "THUDDD!!", 35);
    adultMaze a10("forgotten asylum", "unlock the padded door", "mad doctor", "HAHAHAHA... SCALPEL TIME!!!", 40);
    list3.insert(a1);
    list3.insert(a2);
    list3.insert(a3);
    list3.insert(a4);
    list3.insert(a5);
    list3.insert(a6);
    list3.insert(a7);
    list3.insert(a8);
    list3.insert(a9);
    list3.insert(a10);

    int choice1 = 0;
    int choice = 0;

    srand(time(0));         
    int path = rand() % 3 + 1;  
    int hint = 3;



    while(choice1 !=4)
    {

        try {
            cout << "Welcome to the Haunted Farm!"<<endl;
            cout << "Below are the options of the mazes" <<endl;
            cout << "1. Child Maze" << endl;
            cout << "2. Teen Maze" <<endl;
            cout << "3. Adult Maze" <<endl;
            cout << "4. exit" <<endl <<endl;
            cout << "Which maze would you like to go into?: " <<endl;

            cin >>choice1;

            if(!cin)
            {
                cin.clear();
                cin.ignore (100,'\n');
                throw invalid_argument("Input must be a number between 1 and 4");
            }
        }
        catch(const invalid_argument &e)
        {
            cout << "Error: " << e.what() << endl;
            choice1 = 0;
        }

        if(choice1 == 1)
        {
            int guardian_input = 0;
            cout << "how old is your guardian" <<endl;
            cin >>guardian_input;

            if(!cin)
            {
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            if(list.guest_age_check(guardian_input) == false)
            {
                continue;
            }

            cout << "Welcome to the Child Maze! Eat lots of candy and have fun!" << endl << endl;

            choice = 0;               

            while(choice != 6)
            {
                try{
                    cout <<"1. go left" <<endl;
                    cout <<"2. go middle" <<endl;
                    cout <<"3. go right" <<endl;
                    cout <<"4. check location" <<endl;
                    cout <<"5. get a hint" <<endl;
                    cout <<"6. leave the maze" <<endl;
                    cout <<"choose your path: " ;

                    cin >> choice;

                    if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        throw invalid_argument("Input must be a number between 1 and 6");
                    }
                }
                catch(const invalid_argument &e)
                {
                    cout << "Error: " << e.what() << endl;
                    cin.clear();
                    cin.ignore(100, '\n');
                    choice = 0;
                    continue;
                }

                if(choice == path)
                {
                    cout<< "you picked the right path!" <<endl <<endl;

                    list.retrieve(); //displays current nodes info


                    cout <<endl;

                    if(list.candy_stock_check(candy_total) == true) //calls DLL getter function to check childs candy vs candy limit
                    {
                        cout << "You have reached the candy limit" <<endl; // operator function will increase candy_total each
                                                                           // time they get a answer right until limit  
                    }


                    if(list.move_forward() == true) choice = 6; //if reached end of list 
                    path = rand() % 3 + 1;  

                }
                else if(choice <= 3 && choice != path)
                {
                    cout << "You chose the wrong path!" <<endl <<endl;

                }

                else if(choice == 4)
                {
                    list.check_location();
                    cout <<endl;
                }

                else if(choice == 5 && hint != 0)
                {
                    --hint;

                    if(path == 1)
                    {
                        cout << "go left!" <<endl <<endl;
                    }

                    if(path == 2)
                    {
                        cout << "take the middle path!" <<endl <<endl;
                    }

                    if(path == 3)
                    {
                        cout << "go right!" <<endl <<endl;
                    }
                }

                else if(choice == 5 && hint == 0)
                {
                    cout << "You've run out of hints!" <<endl <<endl;
                }
            }
        }


        if(choice1 == 2)
        {
            choice = 0;

            cout << "Welcome to the Teen Maze have fun and try not to get too spooked!" <<endl;
            while(choice != 6)
            {
                try{
                    cout <<"1. go left" <<endl;
                    cout <<"2. go middle" <<endl;
                    cout <<"3. go right" <<endl;
                    cout <<"4. check location" <<endl;
                    cout <<"5. get a hint" <<endl;
                    cout <<"6. leave the maze" <<endl;
                    cout <<"7. check your candy" <<endl;
                    cout <<"choose your path: " ;

                    cin >> choice;
                    if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        throw invalid_argument("Input must be a number between 1 and 7");
                    }
                }
                catch(const invalid_argument &e)
                {
                    cout << "Error: " << e.what() << endl;
                    choice = 0;
                }



                if(choice == path)
                {
                    cout<< "you picked the right path!" <<endl <<endl;

                    list2.retrieve(); //displays current nodes info
                    list2.get_candy_bag(candy_bag, i);


                    if(list2.move_forward() == true) choice = 6; //if reached end of list 
                    path = rand() % 3 + 1;  

                }
                else if(choice <= 3 && choice != path)
                {
                    cout << "You chose the wrong path!" <<endl <<endl;
                    list2.move_back();
                    int intuition = list2.direction_check(direction_sense);


                    if(intuition == 0)
                    {
                        cout << "You are Lost get out soon or be stuck forever!" <<endl <<endl;
                    }

                }

                else if(choice == 4)
                {
                    list2.check_location();
                    cout <<endl;
                }

                else if(choice == 5 && hint != 0)
                {
                    --hint;

                    if(path == 1)
                    {
                        cout << "go left!" <<endl <<endl;
                    }

                    if(path == 2)
                    {
                        cout << "take the middle path!" <<endl <<endl;
                    }

                    if(path == 3)
                    {
                        cout << "go right!" <<endl <<endl;
                    }
                }

                else if(choice == 5 && hint == 0)
                {
                    cout << "You've run out of hints!" <<endl <<endl;
                }
                else if(choice == 7)
                { 

                    for(int i{0}; i < 30; ++i)
                    {
                        cout << candy_bag[i] << ", ";
                    }
                    cout << endl;
                }

            }
        }

        if(choice1 == 3)
        {
            int age_input = 0;
            cout << "What is your age?: " <<endl;
            cin >>age_input;
            if(!cin)
            {
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            if(list3.adult_check(age_input) == false)
            {
                cout << "only adults 18 and over can enter" <<endl <<endl;
                continue;
            }

            choice = 0;

            cout << "Welcome to the Adult Maze find your way out or be stuck in the maze for eternity!!!" <<endl;

            while(choice != 6)
            {
                try{
                    cout <<"1. go left" <<endl;
                    cout <<"2. go middle" <<endl;
                    cout <<"3. go right" <<endl;
                    cout <<"4. check location" <<endl;
                    cout <<"5. get a hint" <<endl;
                    cout <<"6. leave the maze" <<endl;
                    cout <<"choose your path: " ;

                    cin >> choice;

                    if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        throw invalid_argument("Input must be a number between 1 and 6");
                    }
                }

                catch(const invalid_argument &e)
                {
                    cout << "Error: " << e.what() << endl;
                    choice = 0;
                }

                if(choice == path)
                {
                    cout<< "you picked the right path!" <<endl <<endl;

                    list3.retrieve(); //displays current nodes info

                    if(list3.move_forward() == true) choice = 6; //if reached end of list 
                    path = rand() % 3 + 1;  

                }
                else if(choice <= 3 && choice != path)
                {
                    cout << "You chose the wrong path!" <<endl <<endl;
                    list3.move_back();

                }

                else if(choice == 4)
                {
                    list3.check_location();
                    cout <<endl;
                }

                else if(choice == 5 && hint != 0)
                {
                    --hint;

                    if(path == 1)
                    {
                        cout << "go left!" <<endl <<endl;
                    }

                    if(path == 2)
                    {
                        cout << "take the middle path!" <<endl <<endl;
                    }

                    if(path == 3)
                    {
                        {
                            cout << "go right!" <<endl <<endl;
                        }
                    }

                    else if(choice == 5 && hint == 0)
                    {
                        cout << "You've run out of hints!" <<endl <<endl;
                    }
                }
            }
        }       

    }

    cout << "Thanks for visiting the Haunted Farm don't let the monster's follow on your way out!" <<endl;









    return 0;
}
