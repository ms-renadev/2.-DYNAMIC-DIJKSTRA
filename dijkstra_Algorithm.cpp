#include<iostream>
#include<iomanip>
const int INF = 999;
const int NUM_VERTICES = 6;
using namespace std;
// extract the min value of d 0(v)

// decrease key - update dist[v] when there are some changes


void printPath(int predecessor[], int j) {
    if (predecessor[j] == -1) {
        cout << "V" << j;
        return;
    }
    printPath(predecessor, predecessor[j]);
    cout << " -> V" << j;
}
void dijkstra(int graph[NUM_VERTICES][NUM_VERTICES], int source){
    //initialize
    int distance[NUM_VERTICES];
    int allowed_vertices[NUM_VERTICES];
    int predecessor[NUM_VERTICES];
    for (int index = 0; index < NUM_VERTICES; index++){
        distance[index] = INF;
        allowed_vertices[index] = 0;
        predecessor[index] = -1;
    }

    distance[source] = 0;
    cout << "SOURCE/START VERTEX: V0\n";
    for(int index = 0; index < NUM_VERTICES; index++){
        int next = -1;
        int min_distance = INF;

        for(int vertex = 0; vertex < NUM_VERTICES; vertex++){
            if(allowed_vertices[vertex] == 0 && distance[vertex] < min_distance){
                next = vertex;
                min_distance = distance [vertex];
                cout << min_distance << " \n";
            }else{
                cout << INF << " \n";
            }
        }
        cout << "\n";
       if (next == -1) break;
        allowed_vertices[next] = 1;
        for(int vertex = 0; vertex < NUM_VERTICES; vertex++){
            if (allowed_vertices[vertex] == 0 && graph[next][vertex] != 0) {
                int sum = distance[next] + graph[next][vertex];
                if (sum < distance[vertex]) {
                    distance[vertex] = sum;
                    predecessor[vertex] = next; 
                }
            }
        }
    }

    cout << left << setw(10) << "Target" << setw(12) << "Distance" << "Full Path" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < NUM_VERTICES; i++) {
        cout << "V" << i << setw(9) << " " << setw(12);
        if (distance[i] == INF) {
            cout << "INF " << "Unreachable" << endl;
        } else {
            cout << distance[i];
            printPath(predecessor, i);
            cout << endl;
        }
    }
}


int main(){
  
    int graph[NUM_VERTICES][NUM_VERTICES] = {
     //  v0 v1 v2 v3 v4 v5
        //  v0 
        {0, 2, 0, 0, 0, 9}, 
        //v1
        {0, 0, 8, 15, 0, 6}, 
        //v2
        {0, 0, 0, 1, 0, 0}, 
        // v3
        {0, 0, 0, 0, 0, 0}, 
        // v4
        {0, 0, 7, 3, 0, 0}, 
        // v5
        {0, 0, 0, 0, 3, 0}  

    };
    dijkstra(graph, 0);

}