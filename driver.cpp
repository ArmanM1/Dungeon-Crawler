#include<iostream>
#include <vector>
#include<fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <sstream>

#include "hash.hpp"
#include "PriorityQueue.hpp"
#include "enemy_graph.hpp"

using namespace std;
using namespace std::chrono;

void displayMenu()//keep it in starter code
{
    cout<<"------------------"<<endl;
    cout<<"1: Build the datastructure (call it only once)"<<endl;
    cout<<"2: Add a new item"<<endl;
    cout<<"3: Peek most powerful item from character"<<endl;
    cout<<"4: Pop most powerful item from character"<<endl;
    cout<<"5: Print all items for character"<<endl;
    cout<<"6: Get number of collisions"<<endl;
    cout<<"7: Print the table"<<endl;
	cout<<"8: Find easiest route through dungeon"<<endl;
    cout<<"9: Exit"<<endl;
    cout<<"------------------"<<endl;

}

int main(int argc, char* argv[])
{
    if (argc <3)
    {
        cout<<"need correct num of arg"<<endl;
    }
    string fname =argv[1];
    int tableSize = stoi(argv[2]);
    
    int ch = 0;
    string chs;
    HashTable ht(tableSize);
    bool built = false;
    while(ch!=9)
    {
        displayMenu();
        cout<<"Give your choice >> ";
        getline(cin, chs);
        ch =stoi(chs);
        switch (ch)
        {
            case 1:{ // bulk build (should only build on first call)
				// TODO
                if (built) {
                    cout<<"Already built once; cannot rebuild."<<endl;
                } else {
                    ht.buildBulk(fname);
                    built = true;
                }
                break;
            }
            case 2:{ // Insert new items from console
				// TODO
                cout<<"CharacterName: ";
                string c;
                getline(cin,c);
                cout<<"ItemName: ";
                string i;
                getline(cin,i);
                cout<<"Damage: ";
                string d;
                getline(cin,d);
                cout<<"Comment: ";
                string cm;
                getline(cin,cm);
                ItemInfo item;
                item.characterName = c;
                item.itemName=i;
                item.damage=stoi(d);
                item.comment=cm;
                ht.insertItem(item);
                break;
            }
            case 3:{ // Peek 
				//TODO
                cout<<"Character name: ";
                string c; 
                getline(cin,c);
                node* n = ht.searchCharacter(c);
                if (!n) {
                    cout<<"no record found"<<endl;
                } else {
                    ItemInfo* top = n->pq.peek();
                    if (!top) {
                        cout<<"PQ empty for "<<c<<endl;
                    } else {
                        cout<<"retrieved result"<<endl;
                        cout<<"Character: "<<c<<endl;
                        cout<<"Item: "<<top->itemName<<endl;
                        cout<<"Damage: "<<top->damage<<endl;
                        cout<<"Comment: "<<top->comment<<endl;
                    }
                }
                break;
			}
            case 4:{ // Pop
				// TODO
                cout<<"Character name: ";
                string c; getline(cin,c);
                node* n = ht.searchCharacter(c);
                if (!n) {
                    cout<<"no record found"<<endl;
                } else {
                    if(n->pq.peek()==nullptr){
                        cout<<"Priority Queue is empty nothing left"<<endl;
                    }
                    ht.deleteEntry(c);
                }
                break;
            }
            case 5:{ // Print all items for character
				// TODO
                cout<<"Character name: ";
                string c; getline(cin,c);
                node* n = ht.searchCharacter(c);
                if (!n) {
                    cout<<"no record found"<<endl;
                } else {
                    cout<<"Character: "<<c<<endl;
                    n->pq.print();
                }
                break;
			}
            case 6: { // Display collisions
				// TODO
                cout<<"Number of collision: "<< ht.getNumCollision() <<endl;
                break;
			}
            case 7: { // Print table
				// TODO
                ht.printTable();
                break;
			}
			case 8:{ // Find easiest path through dungeon
				cout << "Input dungeon(file name): " << endl;
				string dungeonFile;
				getline(cin, dungeonFile);
				EnemyGraph G;
				G.buildGraphFromFile(dungeonFile);
				G.findEasiestPath(ht);
				break;
			}
			case 9:
				cout << "Goodbye..." << endl;
				return 0;
       
            default:
                cout<<"Give a valid entry"<<endl;
                break;
        }
    }
}
