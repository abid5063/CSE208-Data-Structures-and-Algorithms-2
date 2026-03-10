#include<bits/stdc++.h>
using namespace std;

class Bst_node
{
public:
    int value;
    Bst_node* left;
    Bst_node* right;
    int height ;

};
int get_height(Bst_node* rt)
{
    if (rt==NULL)return 0;
    else return rt->height;
}

Bst_node* createNode(int value)
{
    Bst_node* tem=(Bst_node*)malloc(sizeof(Bst_node));
    tem->left=NULL;
    tem->right=NULL;
    tem->value=value;
    tem->height=1;
    return tem;
}

int balanceFactor(Bst_node* rt)
{
    if(rt==NULL)return 0;
    return (get_height(rt->left)-get_height(rt->right));
}

Bst_node* rightRotate(Bst_node* rt)
{
    Bst_node* left_of_rt=rt->left;
    Bst_node* right_of_the_left=left_of_rt->right;

    left_of_rt->right=rt;
    rt->left=right_of_the_left;

    rt->height=max(get_height(rt->left), get_height(rt->right))+1;
    left_of_rt->height=max(get_height(left_of_rt->left), get_height(left_of_rt->right))+1;
    return left_of_rt;
}


Bst_node* leftRotate(Bst_node* rt)
{
    Bst_node* right_of_rt=rt->right;
    Bst_node* left_of_the_right=right_of_rt->left;

    right_of_rt->left=rt;
    rt->right=left_of_the_right;
    rt->height=max(get_height(rt->left), get_height(rt->right))+1;
    right_of_rt->height=max(get_height(right_of_rt->left), get_height(right_of_rt->right))+1;
    return right_of_rt;
}


Bst_node* Insert(Bst_node* rt,int val )
{

    if (rt==NULL)return (createNode(val));

    if(rt->value>val)rt->left=Insert(rt->left,val);
    else if(rt->value<val)rt->right=Insert(rt->right, val);
    //return rt;

    rt->height=max(get_height(rt->left), get_height(rt->right))+1;
    int bFactor=balanceFactor(rt);

    if (bFactor>1&&val<rt->left->value)
    {
        return rightRotate(rt);
    }

    if (bFactor<-1&&val>rt->right->value)
    {
        return leftRotate(rt);
    }

    if (bFactor>1&&val>rt->left->value)
    {
        rt->left=leftRotate(rt->left);
        return rightRotate(rt);
    }

    if (bFactor<-1&&val<rt->right->value)
    {
        rt->right=rightRotate(rt->right);
        return leftRotate(rt);
    }



    return rt;
}

void inorder(Bst_node *rt, ofstream& out)
    {
        if(rt==NULL)return;
        inorder(rt->left,out);
        out<<rt->value<<' ';
        inorder(rt->right,out);
    }

bool Find(int val, Bst_node* rt)
    {
        if(rt==NULL)return false;
        else if(rt->value==val)return true;
        else if(rt->value>val)return Find(val, rt->left);
        else return Find(val, rt->right);

    }

    Bst_node* successor(Bst_node* rt){
        if(rt->left==NULL)return rt;
        else return successor(rt->left);
    }

    Bst_node* Delete(Bst_node* rt, int val){
        if(rt==NULL)return rt;
        if(val<rt->value)rt->left=Delete(rt->left, val);
        else if(val>rt->value)rt->right=Delete(rt->right, val);
        else{
            if(rt->left==NULL){
                Bst_node* x=rt->right;
                free(rt);
                return x;
            }
            else if (rt->right==NULL){
                Bst_node* x=rt->left;
                free(rt);
                return x;
            }
            else{
            Bst_node* x= successor(rt->right);
            rt->value=x->value;
            rt->right=Delete(rt->right,x->value);
            }
        }
        return rt;
    }

    void print(Bst_node* rt,ofstream &out)
    {
        if(rt!=NULL)
        {
            out<<rt->value;
            if(rt->left!=NULL||rt->right!=NULL)
            {
                out<<'(';
                print(rt->left,out);
                out<<',';
                print(rt->right, out);
                out<<')';

            }
        }

    }

int main()
{
ifstream in;
ofstream out;
ofstream out2;
in.open("in.txt");
out.open("out_avl.txt");
out2.open("report avl.txt");

    char ch;
    int p;
    in>>ch;
    clock_t start_time;
    clock_t end_time;
    float time;
    int time_check[4];
    for(int i=0; i< 4;i++)time_check[i]=0;

    Bst_node* root=NULL;

    out2<<"Operation time(ms)" <<endl;

    while(!in.eof())
    {
        if(ch=='I')
        {
            in>>p;
            start_time=clock();
            root=Insert(root,p);
            end_time=clock();
            if (time_check[0]==0){
            out2<<"Insert "<<(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC))<<endl;
            time_check[0]=1;
            time+=(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC));
            }
            print(root,out);
            out<<endl;
        }

        if(ch=='F')
        {
            in>>p;
            start_time=clock();
            if(Find(p,root))out<<"Found"<<endl;
            else out<<"Not found"<<endl;
            end_time=clock();
            if(time_check[1]==0){
            out2<<"Search "<<(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC))<<endl;
            time_check[1]=1;
            time+=(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC));
            }
        }



        if(ch=='T')
        {
            start_time=clock();
            inorder(root, out);
            end_time=clock();
            if(time_check[2]==0){
            out2<<"Traversal "<<(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC))<<endl;
            time_check[2]=1;
            time+=(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC));
            }
            out<< endl;
        }


        if(ch=='D')
        {
            in>>p;
            start_time=clock();
            root=Delete(root, p);
            end_time=clock();
            if(time_check[3]==0){
            out2<<"Delete "<<(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC))<<endl;
            time_check[3]=1;
            time+=(float(end_time-start_time)*float(1000.0/CLOCKS_PER_SEC));
            }
            print(root, out);
            out<<endl;
        }

        in>>ch;

    }
    out2<<"Total time "<<time<<endl;
    return 0;
}
