#include<bits/stdc++.h>
using namespace std;

//heap implementation:
class MinHeap
{
public :

    pair<int, int>* arr;
    int max_capacity;
    int element_counter;


//constructor of heap
    MinHeap(int capacity)
    {
        max_capacity=capacity;
        element_counter=0;
        arr=new pair<int, int> [capacity];
        for(int i=0; i<capacity; i++)
        {
            arr[i].second=INT_MAX;
            arr[i].first=-1;
        }

    }


//heapify up
    void position_corrector(int i)
    {
        if(i==0)return;

        else if(arr[(i-1)/2].second>arr[i].second)
        {
            pair<int, int> tem=arr[i];
            arr[i]=arr[(i-1)/2];
            arr[(i-1)/2]=tem;
            position_corrector((i-1)/2);
        }
    }



//heapify down
    void position_corrector2(int i)
    {
        int record =i;
        if((arr[i].second>arr[2*i+1].second)&&((2*i+1)<=(element_counter-1)))
        {
            record=2*i+1;
        }
        if((arr[record].second>arr[2*i+2].second)&&((2*i+2)<=(element_counter-1)))
        {
            record=2*i+2;
        }
        if(record!=i)
        {
            pair<int, int> tem=arr[i];
            arr[i]=arr[record];
            arr[record]=tem;
            position_corrector2(record);
        }
    }




    void Insert(int node, int weight)
    {
        arr[element_counter++].first=node;
        arr[element_counter-1].second=weight;

        position_corrector(element_counter-1);
    }



    int FindMin()
    {
        return arr[0].second;
    }



    pair<int,int> ExtractMin()
    {
        pair<int,int> minimum=arr[0];
        element_counter--;
        arr[0]=arr[element_counter];
        position_corrector2(0);
        return minimum;
    }


// reduces the weight of a particulur node
    void DecreaseKey(int node,int newWeight)
    {
        int i;
        for (i=0; i< element_counter-1; i++)
        {
            if (arr[i].first==node)break;
        }
        arr[i].second=newWeight;
        position_corrector(i);
    }


    ~MinHeap()
    {
        delete arr;
    }

};






int main()
{
    ofstream out;
    ifstream in;
    in.open("input.txt");
    out.open("prim.txt");

    int n,m,u,v,w, cost=0;

    in>>n;
    in>> m;

    //the adj list:
    vector<pair<int, int>> adj_list[n ];
    for(int i=0; i< m; i++)
    {
        in>>u>>v>>w;
        adj_list[u].push_back({v,w});
        adj_list[v].push_back({u,w});
    }

//track of weight parent and color
    int weight[n];
    int parent[n];
    int color[n];


//initializing
    for(int i=0; i<n; i++)
    {
        weight[i]=INT_MAX;
        parent[i]=-1;
        color[i]=0;
    }



    int source_node=0;
    weight[source_node]=0;
    out<<"PRIM's ALGORITHM"<<endl<< "Selected edges:"<<endl<<"(while the root node is "<<source_node<<')'<<endl;

    //creating minheap:
    MinHeap res(n);
    res.Insert(source_node, weight[source_node]);
    color[source_node]=1;


    while(res.element_counter!=0)
    {
        pair<int,int> tem=res.ExtractMin();


        int par=parent[tem.first];
        if(par!=-1)
        out<<par<<' ' << tem.first<<' '<<endl;

        cost+=tem.second;


        for(pair<int,int> neighbour:adj_list[tem.first])
        {
            if(color[neighbour.first]==0)
            {

                // if the neighbour is not a part of the heap
                res.Insert(neighbour.first, neighbour.second);
                color[neighbour.first]=1;
                parent[neighbour.first]=tem.first;
                weight[neighbour.first]=neighbour.second;
            }


            else if(color[neighbour.first]==1 && weight[neighbour.first]>neighbour.second)
            {

                // if the neighbour is a part of the heap
                res.DecreaseKey(neighbour.first, neighbour.second);
                weight[neighbour.first]=neighbour.second;
                parent[neighbour.first]=tem.first;
            }


        }

    }


    out<<"Total cost is :"<<endl<<cost;
    return 0;
}
