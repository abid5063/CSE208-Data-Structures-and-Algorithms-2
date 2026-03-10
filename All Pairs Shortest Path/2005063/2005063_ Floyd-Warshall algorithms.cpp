#include<bits/stdc++.h>
using namespace std;


int main()
{
    ifstream in ;
    ofstream out;
    in.open("input.txt");
    out.open("output.txt");

    int u,v,w,n,m;

// reading number of verticies and edges
    in>>n>>m;
    int** dist_mat;

//creating the distance matrix
    dist_mat=new int*[n+1];
    for(int i=0; i<n+1; i++)dist_mat[i]=new int[n+1];



// creating the edgelist in this order{source , child, weight}
    vector<vector<int>> edj_list;

    for(int i =0; i<m ; i++)
    {
        in>>u>>v>>w;
        edj_list.push_back({u, v,w});

    }


//initializing the distance matrix
    for(int i=0; i<n+1; i++)
    {
        for(int j=0; j<n+1; j++)
        {
            if(i==j)dist_mat[i][j]=0;
            else dist_mat[i][j]=99999999;
        }
    }

//putting the edge distances
    for(int i=0;  i< m; i++)
    {
        u=edj_list[i][0];
        v=edj_list[i][1];
        w=edj_list[i][2];
        dist_mat[u][v]=w;
    }


//Floyd-Warshall algorithms
    for(int i=1; i<n+1; i++)
    {
        for(int j=1; j<n+1; j++)
        {
            for (int k=1; k<n+1; k++)
            {
                if (dist_mat[i][j]>dist_mat[i][k]+dist_mat[k][j])
                    dist_mat[i][j]=dist_mat[i][k]+dist_mat[k][j];
            }
        }
    }


//printing the distance matrix
out<<"This is the output of the Floyd-Warshall algorithms:"<<endl<<endl;
    for(int i=1; i<n+1; i++)
    {
        for(int j=1; j<n+1; j++)
        {
            if (dist_mat[i][j]==99999999)out<<"INF"<<"\t\t\t";
            else out<<dist_mat[i][j]<<"\t\t\t";
        }
        out<<endl;
    }


    return 0;
}
