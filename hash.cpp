// CPP program to implement hashing with chaining
#include<iostream>
#include "hash.hpp"
#include<sstream>
#include <vector>


using namespace std;


node* HashTable::createNode(string charName, node* nextNode)
{
	// TODO
	node *newNode= new node(charName,pqSize);
	newNode->next = nextNode;
    return newNode;

}


HashTable::HashTable(int bsize)
{
	// TODO
	tableSize=bsize;
	numCollision=0;
	table = new node*[tableSize];
	for(int i =0;i<tableSize;i++){
		table[i]=nullptr;
	}
}


void HashTable::printTable()
{
	// TODO
	for (int i = 0; i < tableSize; ++i) {
        cout << "table[" << i << "]:";
        node* cur = table[i];
        bool first = true;
        while (cur) {
            if (!first) cout << ", ";
            cout << " " << cur->characterName;
            first = false;
            cur = cur->next;
        }
        cout << "\n";
    }
	
}


//function to calculate hash function
unsigned int HashTable::hashFunction(string charName)
{
	// TODO
	unsigned int sum=0;
	for(char c:charName){
		sum+=c;//sums the ascie value of each character in the name of the character and then takes the modulus of that and the table size
	}
	return sum%tableSize;
}



node* HashTable::searchCharacter(string charName)
{
	// TODO
	int index=hashFunction(charName);
	node* current=table[index];
	while(current!=nullptr){
		if(current->characterName==charName){
			return current;
		}
		current=current->next;
	}
	return nullptr;

}



//function to insert
void HashTable::insertItem(ItemInfo newItem)
{
	// TODO
	unsigned int idx = hashFunction(newItem.characterName);
    node* found = searchCharacter(newItem.characterName);

    if (found) {
        // just add to its heap
        found->pq.insertElement(newItem);
    } else {
        // new character: collision if bucket nonempty
        if (table[idx] != nullptr)
            numCollision++;
        node* newNode = createNode(newItem.characterName, table[idx]);
        newNode->pq.insertElement(newItem);
        table[idx] = newNode;
    }
}


void HashTable:: buildBulk(string fname)
{
    // TODO
	ifstream iFile(fname);
	if(!iFile.is_open()){
		cout<<"Wrong File"<<endl;
		return;
	}
	string line;
	string _damage;
	while(getline(iFile,line)){
		stringstream ss (line);
		ItemInfo item;
		getline(ss,item.characterName,';');
		getline(ss,item.itemName,';');
		getline(ss,_damage,';');
		item.damage=stoi(_damage);
		getline(ss,item.comment,';');
		insertItem(item);
	}
	iFile.close();
}

void HashTable::deleteEntry(string charName) {
	// TODO
	unsigned int index;
	index=hashFunction(charName);
	node* prev=nullptr;//creates a var to track the previous node before the current node to maintain link list connection once deleted
	node* current=table[index];
	while(current!=nullptr && current->characterName!=charName){//go until either character name found or reach the end of the linked list
		prev=current;
		current=current->next;
	}
	if (current==nullptr) {
			cout << "no record found" << endl;
			return;
	}
	current->pq.pop();
	if(current->pq.peek()==nullptr){
		if (prev)
            prev->next = current->next;     // skip over current THIS IS THE IN THE MIDDLE OF THE LIST CASE
        else
            table[index] = current->next;     // deleting the head of the chain THIS IS IF CURRENT WAS THE FIRST ITEM IN THE LIST

        // Finally free the node’s memory
        delete current;
	}

}

HashTable::~HashTable() {
    // walk every bucket
    for (int i = 0; i < tableSize; ++i) {
        node* cur = table[i];
        while (cur) {
            node* next = cur->next;
            delete cur;       // node's destructor will free its PQ
            cur = next;
        }
    }
    delete[] table;
}
