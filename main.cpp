#include <iostream>
#include <vector>
#include <climits>
using namespace std;


void createAdjacencyMatrix();
void createAdjacencyList();

int main(){

	int choice;
	cout << "Choose graph representation:\n";
	cout << "1. Adjacency Matrix\n";
	cout << "2. Adjacency List\n";
	cout << "Enter your choice(1 or 2): ";
	cin >> choice;

	if(choice == 1){
		createAdjacencyMatrix();
	}else if(choice == 2){
		createAdjacencyList();
	}else{
		cout << "Invalid choice!" << endl;
	}

	return 0;

}


void createAdjacencyMatrix(){

	int v, e;
	char graphType;
	bool isDirected;

	cout << "Enter number of verticies: ";
	cin >> v;
	cout << "Enter number of edges: ";
	cin >> e;
	cout << "Is the graph directed? (y/n): ";
	cin >> graphType;
	
	isDirected = (graphType == 'y' || graphType == 'Y');
	if(isDirected){
		cout << "Creating a Directed graph...\n";
	}else{
		cout << "Creating an Undirected graph...\n";
	}

	vector<vector<int>>  adjMatrix(v, vector<int>(v,0));

	int totalWeight = 0;
	int minWeight = INT_MAX;
	int maxWeight = INT_MIN;
	int minU = -1, minV = -1;
	int maxU = -1, maxV = -1;

	cout << "Enter edges (u v weight) where u and v are vertex indices:\n";
	if(isDirected){
		cout << "(Edge direction: u -> v)\n";
	}
	cout << "(Note: Self-loops are allowed, eg., 2 2 5)\n";

	for(int i = 0; i < e; i++){
		int u,w,weight;
		cin >> u >>w>>weight;

	if(u < 0 || u >= v || w < 0 || w>=v){
		cout << "Invalid edge("<< u << " " << w << "). Vertices must be between 0 and " << v-1 << " .\n";
		i--;
		continue;
	}
	
	if(weight <=0){
		cout << "Invalid weight. Weight must be positive";
		i--;
		continue;
	}


	totalWeight += weight;
	if(weight < minWeight){
		minWeight = weight;
		minU = u;
		minV = w;
	}
	if(weight > maxWeight){
		maxWeight = weight;
		maxU = u;
		maxV = w;
	}

	if(u == w){
		cout << "Self-loop detected at vertex " << u << "\n";
		adjMatrix[u][w] = weight;
	}else{
	adjMatrix[u][w] = weight;

	if(!isDirected){
		adjMatrix[w][u] = weight;
	}
	}
	}

	cout << "\n Adjacency Matrix (0 means no edge):  \n";
	cout << "   ";
	for(int i = 0; i < v; i++){
		cout << i << " ";
	}
	cout << "\n";

	for(int i = 0; i < v; i++){
		cout << i << ": ";
		for(int j =0;j < v; j++){
			cout << adjMatrix[i][j] << " " ;
		}
	cout << endl;
	}

	if(isDirected){
		cout << "\n(Row i, Column j represents edge from vertex i to vertex j)\n";

	}

	cout << "\n=== Graph Statistics ===\n";
	cout << "Total Number of edges: " << e << "\n";
	cout << "Total weight of all edges: " << totalWeight << "\n";
	
	if(e > 0){
		cout << "Average edge weight: " << (double)totalWeight / e << "\n";
		cout << "Minimun weight edge: " << minWeight <<  " (from vertex "  << minU << " to vertex " << minV << ")\n)";
		cout << "Maximun weight edge: " << maxWeight << " (from vertex " maxU << " to vertex " << maxV << ")\n";
	}


}


 
void createAdjacencyList(){

	int v,e;
	char graphType;
	bool isDirected;

	cout << "Enter number of vertices: ";
	cin >> v;
	cout << "Enter number of edges: ";
	cin >> e;
	cout << "Is the graph directed(y/n): ";
	cin >> graphType;

	isDirected = (graphType == 'y' || graphType == 'Y');
	if(isDirected){
		cout << "Creating a directed graph...\n";
	}else{
		cout << "creating an undirected graph...\n";
	}
	struct Node{
		int vertex;
		int weight;
		Node* next;
	};

	vector<Node*>adjList(v, nullptr);

	int totalWeight = 0;
	int minWEIGHT = INT_MAX;
	int maxWeight = INT_MIN;
	int minU = -1, minV = -1;
	int maxU = -1, maxV = -1;

	cout << "Enter edges(u v) where u and v are vertex indices:\n";
	if(isDirected){
		cout << "(Edge direction: u -> v)\n";
	}
	cout << "(Note: self-loops are allowed, eg., 2 2 5)\n";

	for(int i = 0; i < e; i++){
		int u, w, weight;
		cin  >> u >> w >> weight;
		
		if(u < 0 ||u  >= v || w < 0 || w>= v){
			cout << "Invalid edge (" << u << " " << w << "). Vertices must be between 0 and " << v-1 << ".\n";
			i--;
			continue;
		}

		if(weight <= 0){
		cout << "Invalid weight. Weight must be positive.\n";
		i--;
		continue;
		}

		totalWeight += weight;
		if(weight < minWeight){
			minWeight = weight;
			minU = u;
			minV = w;
		}
		if(weight > maxWeight){
			maxWeight = weight;
			maxU = u;
			maxV = w;
		}

		if( u == w){
			cout << "Self-loop detected at vertex " << u << "\n";
			Node* newNode = new Node();
			newNode->vertex = u;
			newNode->weight = weight;
			newNode->next = adjList[u];
			adjList[u] = newNode;
		}else{
		Node* newNode = new Node();
		newNode->vertex = w;
		newNode->weight = weight;
		newNode->next = adjList[u];
		adjList[u] = newNode;

		if(!isDirected){
		newNode = new Node();
		newNode->vertex = u;
		newNode->weight = weight;
		newNode->next = adjList[w];
		adjList[w] = newNode;
		}
           }
	}
		cout << "Adjacency List:\n";
		for(int i = 0; i < v; i++){
			cout << i << ": ";
			Node* temp = adjList[i];
			while(temp){
				cout << "(" << temp->vertex << ", w:  " <<temp->weight << ") ->";
				temp = temp->next;
			}
		cout << "nullptr" << endl;
		}

		if(isDirected){
			cout << "\n(Vertex i's list shows all vertices reachable from vertex i)\n";

		}

		cout << "\n===Graph Statistics ===\n";
		cout << "Total number of edges: " << e << "\n";
		cout << "Total weight of all edges: " << totalWeight <<  "\n";
		
		if(e > 0){
			cout << "Average edge weight : " << (double)totalWeight / e << "\n";
			cout << "Minimun weight edge: " << minWeight << " (from vertex " << minU << "to vertex " << minV << ")\n";
			cout << "Maximun weight edge: " << maxWeight << " (from vertex " << maxU << " to vertex " << maxV << ")\n";

		cout << "\nCleaning up memory...\n";
		for(int i = 0; i < v; i++){
			Node* current = adjList[i];
			while(current){
				Node* toDelete = current;
				current = current->next;
				delete toDelete;
			}
		adjList[i] = nullptr;
		}
	cout << "Memory cleaned up successfully.\n";
}


