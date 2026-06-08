#include "dijkstra_operations.h"
//CONSTRUCTORS
Dijkstra::Dijkstra(){ //defualt 
    numVertices = 0;
    adjMatrix = NULL;
    distance = NULL;
    allowed_vertices = NULL;
    predecessor = NULL;
}

Dijkstra::Dijkstra(int vertices) {//parameterized constructor
    numVertices = vertices;
    adjMatrix = new int[numVertices * numVertices];
    distance = new int[numVertices];
    allowed_vertices = new int[numVertices];
    predecessor = new int[numVertices];
}

Dijkstra::Dijkstra(int vertices, int source) {//overloaded constructor
    numVertices = vertices;
    adjMatrix = new int[numVertices * numVertices];
    distance = new int[numVertices];
    allowed_vertices = new int[numVertices];
    predecessor = new int[numVertices];

    for(int i = 0; i < numVertices; i++) {
        if (i == source)
            distance[i] = 0;       
        else
            distance[i] = 999;  
        
        allowed_vertices[i] = 0;
        predecessor[i] = -1;          
    }
}

Dijkstra::Dijkstra(const Dijkstra& object) { //copy constructor
    numVertices = object.numVertices;
    adjMatrix = new int[numVertices * numVertices];
    distance = new int[numVertices];
    allowed_vertices = new int[numVertices];
    predecessor = new int[numVertices];
    
    for (int i = 0; i < numVertices * numVertices; i++) 
        adjMatrix[i] = object.adjMatrix[i];

    for (int i = 0; i < numVertices; i++) {
        distance[i] = object.distance[i];
        allowed_vertices[i] = object.allowed_vertices[i];
        predecessor[i] = object.predecessor[i]; 
    }
}

// DESTRUCTOR 
Dijkstra::~Dijkstra() {
    delete[] adjMatrix;
    delete[] distance;
    delete[] allowed_vertices;
    delete[] predecessor;
}

//findMinDistance
// printPath
//dijkstra

void Dijkstra::loadMatrix(ifstream& inFile) {
    for (int i = 0; i < numVertices * numVertices; i++) {
        if (!(inFile >> adjMatrix[i])) 
            adjMatrix[i] = 0;
    }
}

void Dijkstra::displayMatrix() {
    cout << "Step 2: Matrix Loaded successfully." << endl;
    cout << "Successfully loaded " << numVertices << " vertices." << endl;
    cout << "\n--- ADJACENCY MATRIX (" << numVertices << "x" << numVertices << ") ---" << endl;
    cout << "     ";
    for(int j = 0; j < numVertices; j++) cout << "V" << j << "  ";
    cout << endl;

    for (int index = 0; index < numVertices; index++) {
        cout << "V" << index << " | "; // Row label
        for (int j = 0; j < numVertices; j++) {
            cout << setw(3) << adjMatrix[index * numVertices + j] << " ";
        }
        cout << endl;
    }
}
// int findMinDistance();
void Dijkstra::dijkstra_algorithm(int source){
    for (int index = 0; index < numVertices; index++){
        distance[index] = 999;
        allowed_vertices[index] = 0;
        predecessor[index] = -1;
    }

    distance[source] = 0;
    cout << "Start Vertex: V" << source << endl;
    for(int index = 0; index < numVertices; index++){
        int next = -1;
        int min_distance = 999;

        for(int vertex = 0; vertex < numVertices; vertex++){
            if(allowed_vertices[vertex] == 0 && distance[vertex] < min_distance){
                next = vertex;
                min_distance = distance [vertex];
            }
        }
        cout << "\n";
       if (next == -1) break;
        allowed_vertices[next] = 1;
        for(int vertex=0; vertex < numVertices; vertex++){
            if(allowed_vertices [vertex]== 0 && adjMatrix[next * numVertices + vertex] != 0){
                int sum = distance[next] + adjMatrix[next * numVertices + vertex];
                if (sum < distance[vertex]){
                    distance[vertex] = sum;
                    predecessor[vertex] = next;
                }
            }
        }
        
    }


}

void Dijkstra::printPath(int target_Vertex, ofstream& outFile) {
    if (predecessor[target_Vertex] == -1) return;
    printPath(predecessor[target_Vertex], outFile);
    outFile << " -> V" << target_Vertex;
}
void Dijkstra::saveResult_outfile(int target, int source){
    ofstream outFile;
    outFile.open("output.txt", ios::out);
    if (outFile.is_open()) {
        outFile << "=== DIJKSTRA MATRIX RESULT ===" << endl;
        if (distance[target] == 999) {
            outFile << "No path found from V" << source << " to V" << target << endl;
        } else {
            outFile << "Shortest Distance: " << distance[target] << " km" << endl;
            outFile << "Full Path: V" << source;
            printPath(target, outFile);
            outFile << endl;
        }
        outFile.close();
        cout << "\n[SUCCESS] Result saved to output.txt" << endl;
    }else
        cout << "Output file is not created successfully!";

}

// int Dijkstra::readFile(){
    
//     ifstream inFile("input.txt");
//     if(!inFile.is_open()){
//         cout << "[!] error input.txt can't be found\n";
//         return 1;
//     }else{
//         cout << "successfuly opened the file";
//     }
//     int numVertices =0;

//     while (inFile >> ws && !(inFile >> numVertices)) {
//         inFile.clear(); 
//         inFile.ignore(1); 
//     }
//     if (numVertices <= 0) {
//         cout << "!!! ERROR: Dili nako mabasa ang saktong numero sa Vertices (V) !!!" << endl;
//         cout << "Siguroha nga ang 'input.txt' nagsugod sa numero (e.g., 7)." << endl;
//         return 1;
//     }
//     int * graph = new int[numVertices * numVertices];
//     for (int i = 0; i < numVertices * numVertices; i++) {
//         if (!(inFile >> graph[i])) {
//             cout << "!!! ERROR: Kulang ang data sa imong Matrix sa input.txt! !!!" << endl;
//             delete[] graph;
//             return 1;
//         }
//     }
//     inFile.close();
//     cout << "---------------------------------------\n";
//     cout << "Curently reading file...\n";
//     for(int i = 0; i < numVertices * numVertices; i++){
//         cout << graph[i] << " ";
//     }
    

//     cout << "\n--- ADJACENCY MATRIX FROM INPUT.TXT ---" << endl;
    
//     // header for columns
    // cout << "     ";
    // for(int j = 0; j < numVertices; j++) cout << "V" << j << "  ";
    // cout << endl;

//     for (int i = 0; i < numVertices; i++) {
//         cout << "V" << i << " | "; // Row label
//         for (int j = 0; j < numVertices; j++) {
//             // formula: row * total_columns + column
//             cout << setw(2) << graph[i * numVertices + j] << "  ";
//         }
//         cout << endl;
//     }
//     delete[] graph;
// }
