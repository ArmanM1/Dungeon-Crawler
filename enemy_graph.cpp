#include "enemy_graph.hpp"
#include <iostream>
#include <vector>
#include <climits>

EnemyGraph::EnemyGraph() {
	return;
}

EnemyGraph::~EnemyGraph() {
    for (auto entry : vertices) {
        delete entry.second;
    }
    vertices.clear();
}

Vertex* EnemyGraph::addVertex(string id) {
    // Check for unique ID
    if (vertices.count(id) > 0) {
        cout << "ID already exists: " << id << endl;
        return nullptr;
    }
    Vertex* v = new Vertex();
    v->id = id;
	v->distance = 0;
	v->solved = false;
    vertices.insert({id, v});
    return v;
}

Vertex* EnemyGraph::searchVertex(string id) {
	Vertex* toReturn = nullptr;
	for (auto entry : vertices) {
		if (entry.first == id)
			return entry.second;
	}
	return toReturn;
}

/**
 * Adds an undirected edge between two vertices with specified IDs.
 */
void EnemyGraph::addEdge(string v1_id, string v2_id, string enemy_id) {
    // Verify that the IDs exist and are unique
    if (v1_id == v2_id) {
        cout << "v1_id and v2_id must be different!" << endl;
        return;
    }
    if (vertices.count(v1_id) == 0) {
        cout << "No Vertex with ID: " << v1_id << endl;
        return;
    }
    if (vertices.count(v2_id) == 0) {
        cout << "No Vertex with ID: " << v2_id << endl;
        return;
    }

    Vertex* v1 = vertices.at(v1_id);
    Vertex* v2 = vertices.at(v2_id);

    // Verify that edge doesn't already exist
    for (const auto &v : v1->adjacent) {
        if (v.v->id == v2_id) {
            cout << "There is already an edge between " << v1_id << " and " << v2_id << endl;
            return;
        }
    }
    for (const auto &v : v2->adjacent) {
        if (v.v->id == v1_id) {
            cout << "There is already an edge between " << v1_id << " and " << v2_id << endl;
            return;
        }
    }

    AdjacentVertex adj_v2;
    adj_v2.v = v2;
    adj_v2.enemy_id = enemy_id;
    v1->adjacent.push_back(adj_v2);

    AdjacentVertex adj_v1;
    adj_v1.v = v1;
    adj_v1.enemy_id = enemy_id;
    v2->adjacent.push_back(adj_v1);
}

/**
 *
 */
void EnemyGraph::buildGraphFromFile(string fname) 
{
    
    ifstream ifile;
    ifile.open(fname.c_str());
    if( !ifile.is_open())
    {
        cout<<"wrong file name or path"<<endl;
        return;
    }
    string line;
    while(getline(ifile,line))
    {
        stringstream s(line);
        string type; // vertex or edge
		string vertex_ID; // data for vertex
		string vertex1, vertex2, charName; // data for edges
        getline(s,type,';'); //cout<<movieName<<endl;
		if (type == "vertex") {
        	getline(s,vertex_ID,';'); 
			addVertex(vertex_ID);
		} else if (type == "edge") {
        	getline(s,vertex1,';');
        	getline(s,vertex2,';'); 
        	getline(s,charName,';'); 
			addEdge(vertex1, vertex2, charName);
		} else {
			cout << "line read error..." << endl;
		}
    }
    
}

/**
 *  Your implmentation should run a Dijkstra's search from the start vertext to the end
 *   - Edges are labeled with character names, 
 *   - Edge weights will be the character's highest damage item
 */
int EnemyGraph::findEasiestPath(HashTable &ht) {
	//TODO
    for(auto &entry:vertices){//goes through the vertices C++ generated list and returns the address to each vertex
        Vertex *v = entry.second;
        v->distance=INT_MAX;//default sets all distances to essentially infinity
        v->solved=false;
    }

    string startId,endId;
    startId="start";//start and end are what the dungeon txt files work with
    endId="end";
    if (!searchVertex(startId) || !searchVertex(endId)) {
        cout << "Dungeon file missing start or end node" << endl;
        return -1;
    }
    Vertex* start=vertices.at(startId);//initialize the start and the distance
    start->distance=0;

    while(true){
        Vertex *u = nullptr;
        for(auto &entry:vertices){
            Vertex *option = entry.second;
            if(!option->solved &&(u==nullptr || option->distance<u->distance)){//u= nullptr since for first iteration of the loop OR the options distance is less than the current shortest distance
                u=option;//you set u to the near shortest option
            }
        }
        if( u==nullptr || u->distance==INT_MAX){//if there are no reachable nodes or no candidate was found retry
            break;
        }
        u->solved=true;
        for(auto &adj:u->adjacent){//goes through the current nodes adjacency list to see which is the best to go through
            Vertex *v=adj.v;
            if(v->solved){
                continue;//skips the rest of the loop if the adjacent node is already solved
            }
            node* charNode= ht.searchCharacter(adj.enemy_id);//look up the current node in hashtable and return the node * whose priority queue has the weapons
            int w=0;//initializes the weight
            if(charNode && charNode->pq.peek()){//if the lookup worked and if the priority queue isn't empty
                w = charNode->pq.peek()->damage;//sets the weight to the damage of the top of the priority queue
            }
            if(u->distance + w<v->distance){//if the new path is lower than the current known damage from the neighbor
                v->distance = u->distance + w;//you set the new path 
            }



        }

    }
    Vertex* end = vertices.at(endId);//set up the vertex pointer that is set to the end
    if (end->distance == INT_MAX) {
        cout << "No path from start to end"<<endl;
        return -1;
    }
    cout << end->distance << endl;
    return end->distance;


}
