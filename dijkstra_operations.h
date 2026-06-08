#ifndef DIJKSTRA_OPERATIONS_H 
#define DIJKSTRA_OPERATIONS_H 

#include<iostream>
#include<iomanip>
#include<fstream>
using namespace std;
 // output nato sa console ang matrix- to be decided mamaya
    // una pangutan on si user asa ang iyang source vertex
    // dayon asa nga vertex iyang target or destination
    // then ignon na successful sa console, tas inform user na lantawon sa output.txt

class Dijkstra{
    private:
        int numVertices;
        int * adjMatrix;
        int * distance;
        int * allowed_vertices;
        int * predecessor;
    public:
    //CONSTRUCTORS
       //defualt 
        Dijkstra();
        //parameterized constructor
        Dijkstra(int vertices);
        //overloaded constructor
        Dijkstra(int vertices, int source);
        //copy constructor
        Dijkstra(const Dijkstra& object);
    //DESTRUCTOR
        ~Dijkstra();
        void loadMatrix(ifstream& inFile);
        void displayMatrix();
        int findMinDistance();
        void dijkstra_algorithm(int source);
        void printPath(int target_Vertex, ofstream& outFile);
        void saveResult_outfile(int target, int source);

        //testing- temporary methods
        // int readFile();

};

#include "dijkstra_operations.cpp"
#endif
