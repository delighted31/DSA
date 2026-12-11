#include<iostream>
using namespace std;
class Node{
public:
    int data;
    Node*next;
    Node(int data1,Node*next1=nullptr){
        data=data1;
        next=next1;
    }
};
Node*findMiddle(Node*head){
    if(head==nullptr)
    return nullptr;
    Node*slow=head;
    Node*fast=head;
    while(fast!=nullptr && fast->next!=nullptr){
        slow=slow->next;
        fast=fast->next->next;
    }
return slow;
}
Node*createLinkedList(){
    int n;
    cout<<"Enter the number of elements in the linked list: ";
    cin>>n;
    if(n<=0){
        cout<<"Invalid number of elements!"<< endl;
        return nullptr;
    }
    cout<<"Enter the elements:"<<endl;
    int value;
    cin>>value;
    Node*head=new Node(value);
    Node*current=head;
    for(int i=1;i<n;i++){
        cin>>value;
        current->next=new Node(value);
current=current->next;
    }
    return head;
}
void displayLinkedList(Node* head){
    cout<<"Linked List: ";
    Node*current=head;
    while(current!=nullptr){
        cout<<current->data;
        if(current->next!=nullptr){
            cout<<" -> ";
        }
        current=current->next;
    }
    cout<<endl;
}
int main(){
 Node*head=createLinkedList();
    if(head==nullptr){
        cout<<"List is empty, no middle element."<<endl;
return 0;
    }
    displayLinkedList(head);
    Node*middleNode=findMiddle(head);
    if(middleNode!=nullptr){
        cout<<middleNode->data<<endl;
    }else{
        cout<<"No middle element found."<< endl;
    }
    return 0;
}
