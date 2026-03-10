#include<bits/stdc++.h>
using namespace std;

//finding the set of a node:
int find_set(int v, int* parent)
{
    if(v==parent[v])return v;
    return parent[v]=find_set(parent[v], parent);
}

//mergeing two sets:
void union_sets(int u, int v, int *parent, int *s)
{
    u=find_set(u, parent);
    v=find_set(v,parent);
    if(u!=v)
    {
        if(s[u]<s[v])
            swap(u,v);
        parent[v]=u;
        s[u]+=s[v];
    }
}

int main()
{
    ofstream out;
    ifstream in;
    in.open("input.txt");
    out.open("krushkal.txt");

    int n,m,u,v,w, cost=0;
    int* parent;
    parent=new int[n];
    int* s;
    s=new int[n];

    in>>n;
    in>> m;
    //here taking the weight , then source and destination, in the edge list
    // it is not adj list
    vector<vector<int >> edge_list;
    for(int i=0; i<m; i++)
    {
        in>>u>>v>>w;
        edge_list.push_back({w,u,v});
    }

    sort(edge_list.begin(),edge_list.end());

    //for(int i=0; i<m; i++){cout<<edge_list[i][0]<<' '<<edge_list[i][1]<<' '<<edge_list[i][2]<<endl;}


    //initially making sets
    for(int i=0 ; i< n; i++)
    {
        parent[i]=i;
        s[i]=1;
    }


    out<<"KRUSHKAL's ALGORITHM:"<<endl;
    out<<"Selected edeges:"<<endl;
    for(vector<int> tem: edge_list)
    {
        w=tem[0];
        u=tem[1];
        v=tem[2];
        //cout<<u<<' '<<v<<' '<<w<<endl;
        int set_of_u=find_set(u,parent);
        //cout<<set_of_u<<endl;
        int set_of_v=find_set(v,parent);
        //cout<<set_of_v<<endl;


        if(set_of_u!=set_of_v)
        {

            //if u and v are from diff set then merge them
            //else do nothing
            union_sets(u,v,parent,s);
            out<<u<<' '<<v<<endl;
            cost+=w;

        }
    }

    out<<"Total cost of MST: "<<cost;
}
