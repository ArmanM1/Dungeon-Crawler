#ifndef HASH_HPP
#define HASH_HPP

#include <string>
#include "PriorityQueue.hpp"
#include <fstream>
#include <vector>

using namespace std;

struct node
{
	string characterName;
    PriorityQ pq;
    struct node* next;
    node(const std::string &cName, int PQcapacity)
      : characterName(cName),
        pq(PQcapacity),
        next(nullptr)
    {}
};

class HashTable
{
    int tableSize;  // No. of buckets (linked lists)
    int pqSize=10;

    // Pointer to an array containing buckets
    node* *table;
    
    node* createNode(string charName, node* next);
    
    int numCollision;
public:
    HashTable(int bsize);  // Constructor
    
    void buildBulk(string fname);
    
    void insertItem(ItemInfo item);

    
    unsigned int hashFunction(string key);

    int getNumCollision(){return numCollision;};
    

    node* searchCharacter(string character);
    
    void printTable();

	void deleteEntry(string characterName);
    ~HashTable();

    
    
};

#endif
