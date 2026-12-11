/* condition ? value_if_true : value_if_false, if condition
is true the whole expression becomes value_if_true,
if false it becomes value_if_false,
only the chosen side is evaluated the other side is not */
#include<iostream>
using namespace std;
bool canPlaceFlowers(int *bed,int m,int n){
    if(n==0) return true; //need to plant nothing
    int i=0;
    while(i<m && n>0){ //stop if we reached end or already planted enough
        if(bed[i]==1){
            i+=2;
        }else{
            int left=(i==0) ? 0 : bed[i-1]; //left is safe if we're at the left edge or left cell is 0
            int right=(i==m-1) ? 0 : bed[i+1]; //right is safe if we're at the right edge or right cell is 0
            if(left==0 && right==0){ //both safe
                bed[i]=1; //safe to plant
                --n; //one less to plant
                i+=2; //skip next spot
            }else{
                ++i; //not safe here, try the next position
            }
        }
    }
    return n==0; //meaning we successfully planted all required flowers
}
int main(){
    int t;
    if(!(cin>>t)) return 0;
    while(t--){
        int m,n;
        cin>>m>>n;  //n=how many flowers you need to plant
        int *bed=new int[m];
        for(int i=0;i<m;++i) cin>>bed[i];
        bool ok=canPlaceFlowers(bed,m,n);
        cout<<(ok ? "true" : "false")<<'\n';
        delete[] bed;
    }
    return 0;
}