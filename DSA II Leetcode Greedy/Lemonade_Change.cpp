#include<iostream>
using namespace std;
bool lemonadeChange(int* bills,int n){
    int five=0;   //how many $5 biils we currently have
    int ten=0;   //how many $10 biils we currently have
    for(int i=0;i<n;++i){    //prpcess each customer in order
    if(bills[i]==5){    //customer pays $5 ->no change
        ++five;   //we gain one $5
    }else if(bills[i]==10){  //pays $10 ->must give back one $5
        --five;  //give one $5 as change
        ++ten;  //now we hold one more $10
    }else if(bills[i]==20){  //pays $20 ->need $15 change
        if(ten>0 && five>0){  //greedy:prefer 10+5
            --ten;  //use one 10
            --five;  //and one 5
        }else if(five>=3){  //otherwise try three 5's
            five-=3;  //give three 5's
        }else{
            return false; //cant make $5 change
        }
    }else{
        return false;  //invalid bill
    }
    }
    return true;  //made change for everyone
}
int main(){
    int t;
    if(!(cin>>t)) return 0;
    while(t--){
        int n;
        cin>>n;
        int* bills=new int[n];
        for(int i=0;i<n;++i){
            cin>>bills[i];
        }
        bool ok=lemonadeChange(bills,n);
        cout<<(ok ? "true" : "false")<<'\n';
        delete[] bills;
    }
    return 0;
}