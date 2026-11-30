#include<bits/stdc++.h>
using namespace std;

class colourmapping{

    vector<string> city;
    vector<string> colour;
    vector<vector<int>>adj;
    vector<int> assignment;
    int n;
    public:
        bool issafe(int node,int c){
            for(int i=0;i<n;i++){
                if(adj[node][i]==1 && assignment[i]==c){
                    return false;
                }
            }
            return true;
        }

        bool solve(int index){
            if(index==n){
                return true;
            }
            for(int c=0;c<colour.size();c++){
                if(issafe(index,c)){
                    assignment[index]=c;
                    if(solve(index+1)){
                        return true;
                    }
                    assignment[index]=-1;
                }
            }
            return false;
        }

        void input(){
            int c;
            cout<<"Enter the number of cities:";
            cin>>n;
            city.resize(n);
            cout<<"\nEnter names:";
            for(int i=0;i<n;i++){
                cin>>city[i];
            }
            cout<<"\nEnter no. of colors available:";
            cin>>c;
            colour.resize(c);
            cout<<"\nEnter names:";
            for(int i=0;i<c;i++){
                cin>>colour[i];
            }
        adj.resize(n,vector<int>(n,0));
            cout<<"\nEnter adj matrix:"<<endl;
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++){
                    cin>>adj[i][j];
                }
            }
            assignment.resize(n,-1);
        }

        void compute(){
            if(solve(0)){
                for(int i=0;i<n;i++){
                cout<<city[i]<<"->"<<colour[assignment[i]]<<endl;
                }
            }
            else{
                cout<<"map cannot be colored\n";
            }
        }

};
int main(){
    colourmapping map;
    map.input();
    map.compute();
    return 0;
}