#include "PriorityQueue.hpp"
#include <limits.h>
#include <vector>
using namespace std;

void swap(ItemInfo *a, ItemInfo *b)
{
	// TODO
	ItemInfo temp;
	temp=*a;
	*a=*b;
	*b=temp;

}

/*
Constructor for our MinHeap implementation
*/
PriorityQ::PriorityQ() {
    capacity    = 50;              
    currentSize = 0;
    heapArr     = new ItemInfo[capacity];
}
PriorityQ::PriorityQ(int _capacity)
{
	capacity=_capacity;
	heapArr=new ItemInfo[capacity];
	currentSize=0;
	



	// TODO
}

/*
Finds the parent of a node, given its index.
*/
int PriorityQ::parent(int index)
{
	// TODO
	return((index-1)/2);
}

/*
Returns the left child of a node.
*/
int PriorityQ::leftChild(int index)
{
	// TODO
	return((2*index)+1);
}

/*
Returns the right child of a node.
*/
int PriorityQ::rightChild(int index)
{
	// TODO
	return((2*index)+2);

}

ItemInfo* PriorityQ::peek()
{
	// TODO
	if(currentSize>0){
		return(&heapArr[0]);
	}
	else{
		return(nullptr);
	}
		

}

void PriorityQ::heapify(int i)//used for pop pretty much just sorts downwards after swapping the last index and the first index to ensure a proper max heap
{
	// TODO
	
	int lc= leftChild(i);int rc=rightChild(i); int templarge=i;//with recursion keeps setting the new right child and left children
	if(lc<currentSize && heapArr[lc].damage>heapArr[templarge].damage){//checks to see if left child exists and if the left child is larger than the parent change the parent index to left child
		templarge=lc;
	}
	if(rc<currentSize && heapArr[rc].damage>heapArr[templarge].damage){//if right child is bigger than left child swap again and make right child the new parent
		templarge=rc;
	}
	if(templarge!=i){//if templarge is different from parameter that means one of the children were bigger
		swap(&heapArr[i],&heapArr[templarge]);//we don't even have to change templarge since it represents where the original parent is swapped to
		heapify(templarge);
	}
}
 

void PriorityQ::insertElement(ItemInfo item)
{
	if(currentSize>=capacity){
		cout<<"Warning too many items. This item won't be added"<<endl;
		return;
	}
	int i=currentSize;
	heapArr[currentSize++]=item;//places item at the end of the heap then increment current size
	while(i>0&& heapArr[parent(i)].damage<heapArr[i].damage){//runs until either new item becomes the new head or until the new items parent it larger 
		swap(&heapArr[i],&heapArr[parent(i)]);
		i=parent(i);
	}
	

	// TODO
}

/*
Prints the elements in the heap
*/
void PriorityQ::print()
{
	for(int i =0; i<currentSize;i++){
		cout<<"\t"<<"Item: "<<heapArr[i].itemName<<endl;
		cout<<"\t"<<"Damage: "<<heapArr[i].damage <<endl;
		cout<<"\t"<<"Comment: "<<heapArr[i].comment <<endl;
		cout<<"\t"<<"================="<<endl;
	}
	// TODO
}

// Optional function, use if you need to
//void PriorityQ::popHelper(int i) {
	// TODO
//}

// Method to remove minimum element (or root) from min heap
void PriorityQ::pop()
{
	if(currentSize==0) return;
	swap(&heapArr[0], &heapArr[--currentSize]); 
	heapify(0);


	// TODO
}
PriorityQ::~PriorityQ() {
    delete[] heapArr;
}
