#include<bits/stdc++.h>
using namespace std;
struct Node{
    int data;
    Node* next;
};
int main(){
    Node* head=NULL;
    int choice,value,position;
    while(true){
        cout<<"\nEnter choice: 1. Insert Beginning 2. Insert End 3. Insert at Position 4. Display 5. Exit\n";
        cin>>choice;
        if(choice==1){
            cout<<"Enter value: ";
            cin>>value;
            Node* newNode=new Node{value,head};
            head=newNode;
            cout<<"Inserted at Beginning\n";
        }else if(choice==2){
            cout<<"Enter value: ";
            cin>>value;
            Node* newNode=new Node{value,NULL};
            if(head==NULL){
                head=newNode;
            }else{
                Node* temp=head;
                while(temp->next!=NULL)
                    temp=temp->next;
                temp->next=newNode;
            }
            cout<<"Inserted at end.\n";
        }else if(choice==3){
            cout<<"Enter value and position: ";
            cin>>value>>position;
            if(position<1){
                cout<<"Invalid position.\n";
                continue;
            }
            if(position==1){
                Node* newNode=new Node{value,head};
                head=newNode;
                cout<<"Inserted at position 1.\n";
            }else{
                Node* temp=head;
                int count=1;
                while(temp!=NULL && count<position-1){
                    temp=temp->next;
                    count++;
                }
                if(temp==NULL){
                    cout<<"Position out of bounds.\n";
                }else{
                    Node* newNode=new Node{value,temp->next};
                    temp->next=newNode;
                    cout<<"Inserted at position "<<position<<".\n";
                }
            }
        }else if(choice==4){
            Node* temp=head;
            cout<<"Current List: ";
            while(temp!=NULL){
                cout<<temp->data<<"->";
                temp=temp->next;
            }
            cout<<"NULL\n";
        }else if(choice==5){
            break;
        }else{
            cout<<"Invalid choice.\n";
        }
    }
}
