#include<iostream>
using namespace std;
int revNumber(int n,int rev=0){
    if(n==0)
    return rev;
    return revNumber(n/10,rev*10+n%10);
}
int main(){
cout<<revNumber(123);
}