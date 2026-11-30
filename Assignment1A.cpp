#include<bits/stdc++.h>
using namespace std;

int n;
vector<string> names;
vector<pair<int,int>> coord;
vector<vector<pair<int,int>>> adj;
map<string,int> id;

// Heuristic calculation
int heuristic(int u,int goal){
    int dx=coord[u].first-coord[goal].first;
    int dy=coord[u].second-coord[goal].second;
    return sqrt(dx*dx+dy*dy);
}

// Common output function
void display(int goal,vector<int>& dist,
             vector<int>& parent,int visited){

    if(dist[goal]==INT_MAX){
        cout<<"Goal not found\n";
        return;
    }

    vector<string> path;

    for(int i=goal;i!=-1;i=parent[i])
        path.push_back(names[i]);

    reverse(path.begin(),path.end());

    cout<<"Path:\n";
    for(auto x:path)
        cout<<x<<" ";

    cout<<"\nDistance: "<<dist[goal];
    cout<<"\nVisited nodes: "<<visited<<endl;
}

// Uninformed Search - UCS
void UCS(int start,int goal){

    vector<int> dist(n,INT_MAX);
    vector<int> parent(n,-1);

    priority_queue<pair<int,int>,
    vector<pair<int,int>>,
    greater<pair<int,int>>> pq;

    int visited=0;
    dist[start]=0;
    pq.push({0,start});

    while(!pq.empty()){

        int cost=pq.top().first;
        int u=pq.top().second;
        pq.pop();

        if(cost>dist[u]) continue;

        visited++;
        if(u==goal) break;

        for(auto it:adj[u]){
            int v=it.first;
            int wt=it.second;

            int newcost=dist[u]+wt;

            if(newcost<dist[v]){
                dist[v]=newcost;
                parent[v]=u;
                pq.push({newcost,v});
            }
        }
    }

    display(goal,dist,parent,visited);
}

// Informed Search - A*
void Astar(int start,int goal){

    vector<int> dist(n,INT_MAX);
    vector<int> parent(n,-1);

    priority_queue<pair<int,int>,
    vector<pair<int,int>>,
    greater<pair<int,int>>> pq;

    int visited=0;
    dist[start]=0;
    pq.push({heuristic(start,goal),start});

    while(!pq.empty()){

        int cost=pq.top().first;
        int u=pq.top().second;
        pq.pop();

        if(cost>dist[u]+heuristic(u,goal)) continue;

        visited++;
        if(u==goal) break;

        for(auto it:adj[u]){
            int v=it.first;
            int wt=it.second;

            int newcost=dist[u]+wt;

            if(newcost<dist[v]){
                dist[v]=newcost;
                parent[v]=u;
                pq.push({newcost+heuristic(v,goal),v});
            }
        }
    }

    display(goal,dist,parent,visited);
}

int main(){

    cout<<"Enter number of cities: ";
    cin>>n;

    names.resize(n);
    coord.resize(n);
    adj.resize(n);

    cout<<"Enter city name and X Y coordinates:\n";

    for(int i=0;i<n;i++){
        cin>>names[i]>>coord[i].first>>coord[i].second;
        id[names[i]]=i;
    }

    int m;
    cout<<"Enter number of paths: ";
    cin>>m;

    cout<<"Enter cities and distance:\n";

    for(int i=0;i<m;i++){
        string a,b;
        int wt;
        cin>>a>>b>>wt;

        adj[id[a]].push_back({id[b],wt});
        adj[id[b]].push_back({id[a],wt});
    }

    string s,g;
    cout<<"Enter start and goal city: ";
    cin>>s>>g;

    cout<<"\nUninformed Search - UCS\n";
    UCS(id[s],id[g]);

    cout<<"\nInformed Search - A*\n";
    Astar(id[s],id[g]);

    return 0;
}