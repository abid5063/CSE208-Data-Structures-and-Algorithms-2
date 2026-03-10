#include<bits/stdc++.h>
using namespace std;
class heap_node
{
public:
    int value;
    int order;
    heap_node *child;
    heap_node *parent;
    heap_node *sibling;
};


heap_node* create_node(int key)
{
    heap_node *t = new heap_node;
    t->value = key;
    t->order = 0;
    t->child = NULL;
    t->sibling = NULL;
    t->parent=NULL;
    return t;
}
void printTree(heap_node *h)
{
    while (h!=NULL)
    {
        cout << h->value << " ";
        printTree(h->child);
        h = h->sibling;
    }
    cout<<endl;
}

void Print(list<heap_node*> binomial_hp)
{
    list<heap_node*> ::iterator it;
    it = binomial_hp.begin();
    cout<<"Printing Binomial Heap..."<<endl;
    while (it != binomial_hp.end())
    {
        cout<<"Binomial tree, "<<'B'<<(*it)->order<<endl;

        printTree(*it);


        it++;
    }
}

heap_node* join_nodes(heap_node *root1, heap_node *root2)
{
    if (root1->value > root2->value)
    swap(root1, root2);
    root2->parent = root1;
    root2->sibling = root1->child;
    root1->child = root2;
    root1->order++;
    return root1;
}



list<heap_node*> Union(list<heap_node*> hp1,list<heap_node*> hp2)
{

    list<heap_node*>::iterator it1 = hp1.begin();
    list<heap_node*>::iterator it2 = hp2.begin();
    list<heap_node*> tem;
    while (it1!=hp1.end() && it2!=hp2.end())
    {
        if((*it1)->order <= (*it2)->order)
        {
            tem.push_back(*it1);
            it1++;
        }
        else
        {
            tem.push_back(*it2);
            it2++;
        }
    }
    if(it2==hp2.end())
    {
        while (it1 != hp1.end())
        {
            tem.push_back(*it1);
            it1++;
        }
    }
    else
    {
        while (it2!=hp2.end())
        {
            tem.push_back(*it2);
            it2++;
        }
    }


    if (tem.size() <= 1)
        return tem;
    list<heap_node*> newtem;
    list<heap_node*>::iterator itr1,itr2,itr3;
    itr1 = tem.begin();
    itr2 = tem.begin();
    itr3 = tem.begin();
    if (tem.size() == 2)
    {
        itr2++;
        itr3 = tem.end();
    }
    else if(tem.size()>2)
    {
        itr2++;
        itr3++;
        itr3++;
    }
    while (itr1 != tem.end())
    {
        if (itr2 == tem.end())
            itr1++;
        else if ((*itr2)->order>(*itr1)->order )
        {
            itr1++;
            itr2++;
            if(itr3!=tem.end())
            {
                itr3++;
            }
        }


        else if ((*itr1)->order == (*itr2)->order)
        {

            *itr1 = join_nodes(*itr1,*itr2);
            itr2 = tem.erase(itr2);
            if(itr3 != tem.end())
                itr3++;
        }
    }
    return tem;
}




heap_node* find_min(list<heap_node*> binomial_hp)
{
    list<heap_node*>::iterator itr = binomial_hp.begin();
    heap_node* min_val = *itr;
    while (itr != binomial_hp.end())
    {
        if ((*itr)->value < min_val->value)
            min_val = *itr;
        itr++;
    }
    return min_val;
}

list<heap_node*> extractMin(list<heap_node*> binomial_hp)
{
    list<heap_node*> newbinomial_hp;
    heap_node* temp= find_min(binomial_hp);

    list<heap_node*>::iterator itr;
    itr = binomial_hp.begin();
    while (itr != binomial_hp.end())
    {
        if (*itr != temp)
        {
            newbinomial_hp.push_back(*itr);
        }
        itr++;
    }

    list<heap_node*> heap;
    heap_node *tem = temp->child;
    heap_node *tem2;
    while (tem)
    {
        tem2 = tem;
        tem = tem->sibling;
        tem2->sibling = NULL;
        heap.push_front(tem2);
    }



    newbinomial_hp = Union(newbinomial_hp,heap);

    return newbinomial_hp;
}

list<heap_node*> Insert(list<heap_node*> binomialbinomial_hp, int key)
{
    heap_node* tem = create_node(key);
    list<heap_node*> newhp;
    newhp.push_back(tem);
    newhp = Union(binomialbinomial_hp,newhp);

    return newhp;
}


int main()
{
    list<heap_node*> hp;

    ifstream in;
    ofstream out;
    in.open("input.txt");
    out.open("output.txt");
    char ch,trial;
    int p,q;

    in>>ch;

    while(!in.eof())
    {

        if (ch=='I')
        {
            in>>p;
            hp=Insert(hp,p);
        }
        else if(ch=='P')
        {
            Print(hp);
            cout<< endl;
        }
        else if(ch=='F')
        {
            heap_node* tem=find_min(hp);
            cout<<"Find-Min returned "<<tem->value<<endl;
        }
        else if(ch=='E')
        {
            heap_node* tem=find_min(hp);
            hp= extractMin(hp);
            cout<<"Extract-Min returned "<<tem->value<<endl;
        }
        else if(ch=='U')
        {

            in>>trial;

            list<heap_node*> heap;


            while(trial!='I'&&trial!='P'&&trial!='F'&&trial!='E'&&trial!='U')
            {
                int x=atoi(&trial);
                if (x!=0)

                    heap=Insert(heap, x);
                in>>trial;

            }

            hp=Union(heap, hp);
        }


        if(trial=='I'||trial=='P'||trial=='F'||trial=='E'||trial=='U')
        {
            ch=trial;
            trial='0';
        }
        else in>>ch;

    }



    return 0;
}
