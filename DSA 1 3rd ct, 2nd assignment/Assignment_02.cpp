#include<iostream>
#include<queue>
using namespace std;

struct TreeNode{
    int value;
    TreeNode* left;
    TreeNode* right;
};
int stackResult[100];
int top=-1;

void push(int val){
    top++;
    stackResult[top]=val;
}

void inorder(TreeNode* root){
    if (root==NULL) 
    return;
    inorder(root->left);
    push(root->value);
    inorder(root->right);
}

void bfs(int graph[100][100],int start,int destination,int num_nodes){
    int visited[100]={0};
    int parent[100];
    for (int i=0;i<num_nodes;i++){
        parent[i]=-1;
    }

    queue<int> q;
    q.push(start);
    visited[start]=1;

    while(!q.empty()){
        int curr=q.front();
        q.pop();

        for(int i=0;i<num_nodes;i++){
            if(graph[curr][i]==1 && visited[i]==0){
                visited[i]=1;
                parent[i]=curr;
                q.push(i);
            }
        }
    }

    int path[100];
    int idx=0;
    int temp=destination;
    while(temp!=-1){
        path[idx++]=temp;
        temp=parent[temp];
    }

    cout<< "\nBFS path to treasure: ";
    for (int i=idx - 1; i>= 0; i--){
        cout<<path[i];
        if(i>0) 
        cout<< ", ";
    }
    cout<<endl;
}

TreeNode* buildTree(){
    int val;
    cout<< "Enter value for root: ";
    cin>>val;
    TreeNode* root= new TreeNode();
    root->value=val;
    root->left=NULL;
    root->right=NULL;

    int n;
    cout<<"How many more nodes to insert? ";
    cin>>n;

    TreeNode* nodes[100];
    nodes[0]=root;

    for(int i=1;i<=n;i++){
        cout<<"\nEnter parent node value for node "<< i << ": ";
        int parent_val;
        cin>> parent_val;

        cout <<"Enter value for the new node: ";
        int new_val;
        cin>>new_val;

        cout<<"Is it left or right child of " << parent_val << "? (L/R): ";
        char pos;
        cin >> pos;

        TreeNode* parent_node=NULL;
        for(int j=0;j<i;j++){
            if (nodes[j]->value==parent_val){
                parent_node=nodes[j];
                break;
            }
        }
        if(parent_node!=NULL) {
            TreeNode* new_node=new TreeNode();
            new_node->value=new_val;
            new_node->left=NULL;
            new_node->right=NULL;

            if (pos=='L' || pos== 'l'){
                parent_node->left = new_node;
            }else{
                parent_node->right= new_node;
            }
            nodes[i]=new_node;
        }else{
            cout<<"Parent node not found!\n";
            i--; 
        }
    }

    return root;
}

int main() {
    cout <<"Binary Tree Input\n";
    TreeNode* root=buildTree();

    inorder(root);
    cout<< "\nStack after inorder traversal: [";
    for(int i=0;i<=top;i++){
        cout<<stackResult[i];
        if(i!=top) 
        cout<< ", ";
    }
    cout << "]\n";
    cout <<"\nGraph Input\n";
    int graph[100][100]={0};
    int num_nodes,num_edges;
    cout<<"Enter number of nodes: ";
    cin>>num_nodes;
    cout<<"Enter number of edges: ";
    cin>>num_edges;

    for (int i=0;i<num_edges;i++){
        int u,v;
        cout<< "Enter edge (node1 node2): ";
        cin>>u >> v;
        graph[u][v]=1;
        graph[v][u] = 1;
    }

    int start,dest;
    cout<<"Enter start node: ";
    cin >>start;
    cout<<"Enter destination (treasure) node: ";
    cin>> dest;
    
    bfs(graph, start, dest, num_nodes);
    return 0;
}
