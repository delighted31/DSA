#include <iostream>
using namespace std;
#define SIZE 100

int visited_array[SIZE];
int visited_seq=-1;
int front=0,rear=0;
int graph[SIZE][SIZE];
int que[SIZE+1];
int degree[SIZE];
int num_nodes,num_edges;

void visit(int node){
    visited_array[++visited_seq]=node;
}

bool is_visited(int node){
    for(int i=0;i<=visited_seq;i++){
        if (visited_array[i]== node) 
        return true;
    }
    return false;
}

void enqueue(int node){
    rear=(rear+1)%(SIZE+ 1);
    que[rear]=node;
}

int dequeue(){
    front=(front+1)%(SIZE+1);
    return que[front];
}

void create_graph(){
    cout <<"Number of Nodes: ";
    cin >> num_nodes;
    cout <<"Number of Edges: ";
    cin >>num_edges;

    for (int i= 0;i<num_nodes;i++){
        degree[i]=0;
        visited_array[i] =-1;
        for(int j=0;j<num_nodes;j++){
            graph[i][j]=0;
        }
    }

    cout<< endl;
    for (int i=0;i<num_edges;i++){
        int u,v;
        cout<<"Enter first node: ";
        cin>>u;
        cout<<u<< " is connected with ";
        cin>>v;
        cout<< endl;
        u--; v--;
        graph[u][v]= 1;
        graph[v][u] = 1;
        degree[u]++;
        degree[v]++;
    }
}

void BFS(){
    int start=-1;
    for (int i=0;i<num_nodes;i++){
        if(degree[i]>0){
            start=i;
            break;
        }
    }
    if (start==-1)
     return;
    enqueue(start);
    while (front!=rear){
        int current=dequeue();
        if(!is_visited(current)){
            visit(current);
            for(int j=0;j<num_nodes;j++){
                if(graph[current][j]==1 && !is_visited(j)){
                    enqueue(j);
                }
            }
        }
    }
}

void classify_degrees(){

    int odd=0,even=0,isolated=0;

    for(int i=0;i<num_nodes;i++){
        if(degree[i]==0){
            isolated++;
        }else if(degree[i] % 2==0){
            even++;
        }else {
            odd++;
        }
    }
    cout <<"Odd degree nodes: " << odd << endl;
    cout << "Even degree nodes (excluding isolated): "<< even << endl;
    cout << "Isolated nodes: " << isolated << endl;
}

int main(){
    create_graph();
    BFS();
    classify_degrees();
    return 0;
}
