#include<bits/stdc++.h>
using namespace std;


// this is the pseudo matrix multiplication
int** mat_mul(int** dist_mat, int** weight_mat, int n){

    //creating a empty 2d array
int** dist;
dist=new int*[n+1];
for(int i=0; i<n+1; i++)dist[i]=new int[n+1];

for(int i=0;i<n+1;i++){
    for(int j=0;j<n+1;j++){
         dist[i][j]=99999999;
    }
}

//relaxation portion
for(int i=1;i<n+1;i++){
    for(int j=1;j<n+1;j++){
       for (int k=1; k<n+1; k++){
           dist[i][j]=min(dist[i][j], dist_mat[i][k]+weight_mat[k][j]);
       }
    }
}

return dist;
}




int main(){

ifstream in ;
ofstream out;
in.open("input.txt");
out.open("output.txt");

int u,v,w,n,m;

// reading number of verticies and edges
in>>n>>m;

//creating 2d distance matrix
int** dist_mat;
dist_mat=new int*[n+1];
for(int i=0; i<n+1; i++)dist_mat[i]=new int[n+1];

//matrix to hold initial edge distances
int** weight_mat=new int*[n+1];
for(int i=0; i<n+1; i++)weight_mat[i]=new int[n+1];


// creating and reading edges list, order {source , child , weight}
vector<vector<int>> edj_list;

for(int i =0;i<m ;i++){
    in>>u>>v>>w;
    edj_list.push_back({u, v ,w});

}




//initializing the distance matrix
for(int i=0;i<n+1;i++){
    for(int j=0;j<n+1;j++){
        if(i==j)dist_mat[i][j]=0;
        else dist_mat[i][j]=99999999;
    }
}

//putting edge distances
for(int i=0;  i< m;i++){
    u=edj_list[i][0];
    v=edj_list[i][1];
    w=edj_list[i][2];
    dist_mat[u][v]=w;
}

//copying dist_mat into weight_mat
for(int i=0;i<n+1;i++){
    for(int j=0;j<n+1;j++){
        weight_mat[i][j]=dist_mat[i][j];
    }
}

// calling psuedo matrix multiplication function for n-1 times
for(int p=1;p<n;p=p*2){

dist_mat=mat_mul(dist_mat, dist_mat, n);


}

// printing the distance matrix
out << "This is the output of Matrix Multiplication method:"<<endl<<endl;
for(int i=1;i<n+1;i++){
    for(int j=1;j<n+1;j++){
            if(dist_mat[i][j]==99999999)out<<"INF"<<"\t\t\t";
            else out<<dist_mat[i][j]<<"\t\t\t";
    }
    out<<endl;
}


return 0;
}
