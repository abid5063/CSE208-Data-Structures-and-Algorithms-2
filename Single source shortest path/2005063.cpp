#include<bits/stdc++.h>
using namespace std;

int main() {

  int  n, m , u, v , w, s ,d;


  ifstream in ;
  ofstream out;
  in.open("input.txt");
  out.open("output.txt");
  in>>n>>m;


//distance and parent arrays 
  int dist_bellman_ford[n];
  int dist_dijkstra[n];
  int parent_bellman_ford[n];
  int parent_dijkstra[n];
  int color[n];


//the adjacency list for Dijkstra algorithm 
  vector < pair<int , int >> adj_list[n];

  //the list of edges for Bellman ford
  vector <int> edge_list[m];


  for (int i=0 ; i<  m ; i++){
    in >> u >> v >> w ;
    edge_list[i].push_back(w);
    edge_list[i].push_back(u);
    edge_list[i].push_back(v);

    adj_list[u].push_back({v, abs(w)});
  }

//source and destination
  in>>s>>d;


// Bellman ford algorithm
//initializing distance
  for (int i =0; i< n; i++){
    dist_bellman_ford[i]=INT_MAX;
  }
  dist_bellman_ford[s]=0;

//initializing parents
   for (int i =0; i< n; i++){
    parent_bellman_ford[i]=-1;
  }

//edge relaxations
  for (int i =0; i< n-1; i++){
    for (int j=0; j< m; j++){
        u=edge_list[j][1];
        v=edge_list[j][2];
        w=edge_list[j][0];

        if ( dist_bellman_ford[v]>dist_bellman_ford[u]+w){
            dist_bellman_ford[v]=dist_bellman_ford[u]+w;
            parent_bellman_ford[v]=u;
        }
    }
  }


// for negative cycle check
int neg_cycle_check[n];
for (int i =0 ; i< n ; i++ )neg_cycle_check[i]=dist_bellman_ford[i];
// the nth relaxation
for (int j=0; j< m; j++){
        u=edge_list[j][1];
        v=edge_list[j][2];
        w=edge_list[j][0];

        if ( dist_bellman_ford[v]>dist_bellman_ford[u]+w){
            dist_bellman_ford[v]=dist_bellman_ford[u]+w;
            parent_bellman_ford[v]=u;
        }
    }

int neg_cycle_present=0;
for (int i =0 ; i< n ; i++){
    if (dist_bellman_ford[i]!=neg_cycle_check[i])neg_cycle_present=1;
}


//printing portion 
if (neg_cycle_present==1){
        out<<"Bellman Ford Algorithm:"<<endl;
    out<<"Negative weight cycle present"<<endl<<endl;
}
else
{
    out<<"Bellman Ford Algorithm:"<<endl;
    out<< dist_bellman_ford[d]<<endl;
    int x=d;
    stack <int> stk;
    while(1){
       stk.push(x);
        if(x==s)break;
        x=parent_bellman_ford[x];
    }
    while(1){
        out<<stk.top();
        stk.pop();
        if(stk.empty())break;
        out<<"-->";
    }
    out<<endl;
}




//Dijkstra algorithm
set<pair<int, int >> cur_nodes;

//initializing distance
for(int i =0; i< n ; i++)dist_dijkstra[i]=INT_MAX;
dist_dijkstra[s]=0;

for(int i =0; i< n ; i++)color[i]=0;

cur_nodes.insert({dist_dijkstra[s], s});

while (!cur_nodes.empty()){
    auto cur=*(cur_nodes.begin());
    cur_nodes.erase(cur);
    color[cur.second]=1;
    for( pair<int, int> tem:adj_list[cur.second]){
            if(color[tem.first]==0){
        if(dist_dijkstra[tem.first]>dist_dijkstra[cur.second]+tem.second){
            dist_dijkstra[tem.first]=dist_dijkstra[cur.second]+tem.second;
            parent_dijkstra[tem.first]=cur.second;
            cur_nodes.insert({dist_dijkstra[tem.first], tem.first});
        }
            }
    }
}

//printing portion
out<<endl<< "Dijkstra Algorithm:"<<endl;
out<< dist_dijkstra[d]<<endl;
int x=d;
stack <int> stk;
while(1){
    stk.push(x);
    if(x==s)break;
    x=parent_dijkstra[x];
}
while(1){
        out<<stk.top();
        stk.pop();
        if(stk.empty())break;
        out<<"-->";
}

  return 0;
}
