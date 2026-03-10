#include<bits/stdc++.h>
#define inf 99999999
using namespace std;
int n ;
vector <string> teams;
vector<int> win;
vector<int> lose;
vector<int> left_matches;
int** mat;
int nd;
int** flows;
int** capacities;
int source;
int sink;
int* parent;
int* color;

void bfs(int src){

queue<int> q;
for(int i=0; i<nd; i++){
    parent[i]=-1;
    color[i]=0;
}
color[src]=1;
q.push(src);
while(!q.empty()){
    int u=q.front();
    q.pop();
    for(int i=0;i<nd;i++){
        if(capacities[u][i]!=0){
            if(color[i]==0){
                parent[i]=u;
                color[i]=1;
                q.push(i);
            }
        }
    }
    }

}


void edmondKarp(int x)
{

    for(int i =0 ; i< n*n; i++)
    {
        if(i/n==x||i%n==x)capacities[source][i]=0;
        else capacities[source][i]=mat[i/n][i%n];

    }
    for(int i =0 ; i< n*n; i++)
    {
        capacities[i][n*n+i/n]=inf;
        capacities[i][n*n+i%n]=inf;
    }
    for(int i =n*n ; i< n*n+n; i++)
    {
        int node=i-n*n;
        capacities[i][sink]=win[x]+left_matches[x]-win[node];
    }

    bfs(source);
    while(parent[sink]!=-1){

            int bottleneck=inf;
        int cur=sink;
        do{bottleneck=min(bottleneck, capacities[parent[cur]][cur]);
            cur=parent[cur];
        }while(cur!=source);

        cur=sink;
        do{capacities[parent[cur]][cur]-=bottleneck;
        flows[parent[cur]][cur]+=bottleneck;
            cur=parent[cur];
        }while(cur!=source);
        bfs(source);
    }



}

int isEleminated()
{
    int ele=0;
    for(int i =0; i<n*n; i++)
    {
        if(capacities[source][i]!=0)ele=1;
    }
    return ele;
}


int main()
{
    ifstream in ;
    in.open("input.txt");
    in>>n;
    mat=new int*[n];
    for(int i=0 ; i< n ; i++)mat[i]=new int [n];

    nd=n*n+n+2;
    parent=new int[nd];
    color=new int[nd];
    source=n*n+n;
    sink=n*n+n+1;
    capacities=new int*[nd];
    for(int i=0 ; i< nd; i++)capacities[i]=new int [nd];

    for(int i =0; i< nd; i++)
    {
        for(int j=0; j<nd; j++)capacities[i][j]=0;
    }

    flows=new int*[nd];
    for(int i=0 ; i< nd ; i++)flows[i]=new int [nd];

    for(int i =0; i< nd; i++)
    {
        for(int j=0; j<nd; j++)flows[i][j]=0;
    }


    for(int i=0 ; i< n ; i++)
    {
        string s;
        in>>s;
        teams.push_back(s);
        int tem;
        in>>tem;
        win.push_back(tem);
        in>>tem;
        lose.push_back(tem);
        in>>tem;
        left_matches.push_back(tem);
        for(int j=0 ; j<n ; j++)
        {
            in>>tem;
            mat[i][j]=tem;
        }
    }



    for(int i =0 ; i< n ; i++)
    {
        edmondKarp(i);
        if(isEleminated()){
            cout<<teams[i]<<" is eleminated"<<endl<<endl;
            cout<<"They can win at most " <<win[i]<<"+"<<left_matches[i]<<'='<<win[i]+left_matches[i]<<'.'<<endl;
            vector<int> cut_teams;
            for(int j=n*n;j<n*n+n;j++)if(parent[j]!=-1){cut_teams.push_back(j-n*n);}
            for(int k=0; k<cut_teams.size();k++){
                    cout<<teams[cut_teams[k]];
                    if(k!=cut_teams.size()-1)cout<<',';
            }
            cout<<" have won a total of ";
            int sum=0;
            for(int k=0; k<cut_teams.size();k++){
                    cout<<win[cut_teams[k]];
                    sum+=win[cut_teams[k]];
                    if(k!=cut_teams.size()-1)cout<<'+';
            }
            cout<<" ="<<sum<<" games."<<endl;

            int matches =0;
            int cap[n][n];
            for(int a=0; a<n;a++){
                for(int b=0;b<n;b++)cap[a][b]=mat[a][b];
            }


            for(int k=0; k<cut_teams.size();k++){
                for(int a=0;a<cut_teams.size();a++){

                    matches+=cap[cut_teams[k]][cut_teams[a]];
                    cap[cut_teams[a]][cut_teams[k]]=0;
                    cap[cut_teams[k]][cut_teams[a]]=0;


                }

            }
            cout<<"They play each other "<<matches<<" times"<<endl;
            cout<<"So on average, each of the teams wins "<<matches+sum<<'/'<<cut_teams.size() <<'='<< ((matches+sum)*1.0)/cut_teams.size()<<" games."<<endl<<endl;

        }
    }
    return 0 ;
}
