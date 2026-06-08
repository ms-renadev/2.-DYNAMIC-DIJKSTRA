/*
//(1)
    // output nato sa console ang matrix- to be decided mamaya
    // una pangutan on si user asa ang iyang source vertex
    // dayon asa nga vertex iyang target or destination
    // then ignon na successful sa console, tas inform user na lantawon sa output.txt
*/
#include "dijkstra_operations.h"
using namespace std;
//void menu
int main(){

    //menu: 
    //choose existing graphs
        // dense graph
        // 
    //create new graph
    //run dihjstra




    ifstream inFile_1("../input.txt");

    if (!(inFile_1.is_open())) {
        cout << "!!! ERROR: input.txt not found !!!" << endl;
        return 1;
    }else{
        cout << "Step 1. file opened successfully\n";
    }

    int v_count;
    if (!(inFile_1 >> v_count)) 
        return 1;

    Dijkstra solver1(v_count);
    solver1.loadMatrix(inFile_1);
    inFile_1.close();

    solver1.displayMatrix();

    int src, target;
    cout << "\nInput Source Vertex (0-" 
        << v_count-1 << "): "; 
    cin >> src;
    cout << "Input Target Vertex (0-" 
        << v_count-1 << "): "; 
    cin >> target;

    solver1.dijkstra_algorithm(src);
    cout << "Step 3: Dijkstra Calculation Finished." << endl;
    
   
    solver1.saveResult_outfile(target, src);
    cout << "See the result in output.txt file\n";

    
}
