#include <bits/stdc++.h>
using namespace std;

class Pairs
{
public:
    string key;
    int value;
    int col_count;
    int probe;
    Pairs(const string k, int v, int c, int p) : key(k), value(v), col_count(c), probe(p) {}
};

int hash1(const string key, int max_sz)
{
    int hashVal = 0;
    for (char c : key)
    {
        hashVal = (hashVal * 37 + c) % max_sz;
    }
    return hashVal;
}

int hash2(const string key, int max_sz)
{
    int hashVal = 0;
    for (char c : key)
    {
        hashVal = (hashVal * 17 + c) % max_sz;
    }
    return hashVal;
}

int nextBiggerPrime(int n)
{
    if (n <= 1) return 2;
    while (1)
    {
        bool isPrime = true;
        for (int i = 2; i * i <= n; ++i)
        {
            if (n % i == 0)
            {
                isPrime = false;
                break;
            }
        }
        if (isPrime) return n;
        ++n;
    }
}



string generateRandomWord(int low = 5, int high = 10)
{
    int sz=low+rand()%(high-low);
    char alpha[26] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g','h', 'i', 'j', 'k', 'l', 'm', 'n','o', 'p', 'q', 'r', 's', 't', 'u','v', 'w', 'x', 'y', 'z' };
    string s="";
    for(int i ; i< sz; i++)
    {
        s=s+(alpha[rand()%26]);
    }
    return s;
}

int auxHash(const string key,int max_sz)
{
    int hashVal = 0;
    for (char c : key)
    {
        hashVal = (hashVal * 17 + c) % max_sz;
    }
    return hashVal;
};

class Hash_table
{
public:
    int max_sz;
    int collision_res;
    int col_count ;
    int probe;
    vector<list<Pairs>> h_table;



    Hash_table(int sz, int met) : max_sz((sz)),collision_res(met), h_table(sz),col_count(0),probe(1) {}



    void Insert_into_Hash_table(const string key, int value)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash1(key,max_sz);
            col_count=(!h_table[index].empty());


        }
        else if (collision_res == 1 || collision_res == 2)
        {
            index = hash1(key,max_sz);
            int i = 0;
            while (!h_table[index].empty())
            { col_count++;
                if (collision_res == 1)
                {
                    index = (hash1(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash1(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;
            }
        }

        // Check for duplicates and update existing value
        for (const Pairs& Pairs : h_table[index])
        {
            if (Pairs.key == key)
            {
                return;
            }
        }

        Pairs x(key,value,col_count,1);
        col_count=0;
        h_table[index].emplace_back(x);
    }

    int Find_in_Hash_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash1(key,max_sz);
            int i=0;
           list<Pairs>::iterator Pa;
            for (Pa=h_table[index].begin();Pa!=h_table[index].end();Pa++)
            {
                if ((*Pa).key == key)
                {(*Pa).probe=i+1;
                    return (*Pa).value;
                }
                i++;
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {
            index = hash1(key,max_sz);
            int i = 0;
            while (!h_table[index].empty())
            {
                if (h_table[index].front().key == key)
                {

                    h_table[index].front().probe =probe;
                    probe=1;
                    return h_table[index].front().value;


                }
                if (collision_res == 1)
                {   probe ++;
                    index = (hash1(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {   probe ++;
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash1(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;

                // Avoid infinite loop when h_table is full
                if (i >= max_sz)
                {
                    break;
                }
            }
        }
        return -1;
    }

    int Find_pair_in_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash1(key,max_sz);
            int i=0;
           list<Pairs>::iterator Pa;
            for (Pa=h_table[index].begin();Pa!=h_table[index].end();Pa++)
            {
                if ((*Pa).key == key)
                {(*Pa).probe=i+1;
                    return (*Pa).probe;
                }
                i++;
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {

            index = hash1(key,max_sz);
            int i = 0;

            while (!h_table[index].empty())
            {
                if (h_table[index].front().key == key)
                {

                    h_table[index].front().probe =probe;
                    probe=1;
                    return h_table[index].front().probe;


                }
                if (collision_res == 1)
                {   probe ++;
                    index = (hash1(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {   probe ++;
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash1(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;

                // Avoid infinite loop when h_table is full
                if (i >= max_sz)
                {
                    break;
                }
            }
        }
        return -1;
    }
    void Remove_from_Hash_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash1(key,max_sz);
            for (auto it = h_table[index].begin(); it != h_table[index].end(); ++it)
            {
                if (it->key == key)
                {
                    h_table[index].erase(it);
                    return;
                }
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {
            index = hash1(key,max_sz);
            int i = 0;
            while (!h_table[index].empty())
            {
                if (h_table[index].front().key==key)
                {
                    h_table[index].pop_front();
                    return;
                }
                if (collision_res == 1)
                {
                    index = (hash1(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {
                    int C1 = 7;
                    int C2 = 11;
                    index = (hash1(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;
            }
        }
    }


};




class Hash_table2
{
public:
    int max_sz;
    int collision_res;
    int col_count;
    int probe ;
    vector<list<Pairs>> h_table;



    Hash_table2(int sz, int met) : max_sz(sz),collision_res(met), h_table(sz),col_count(0),probe(1) {}



    void Insert_into_Hash_table(const string key, int value)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash2(key,max_sz);
            col_count=(!h_table[index].empty());

        }
        else if (collision_res == 1 || collision_res == 2)
        {
            index = hash2(key,max_sz);
            int i = 0;
            while (!h_table[index].empty())
            { col_count++;
                if (collision_res == 1)
                {
                    index = (hash2(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash2(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;
            }
        }

        // Check for duplicates and update existing value
        for (const Pairs& Pairs : h_table[index])
        {
            if (Pairs.key == key)
            {
                return;
            }
        }

        Pairs x(key,value,col_count,1);
        col_count=0;
        h_table[index].emplace_back(x);
    }

   int Find_in_Hash_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash2(key,max_sz);
            int i=0;
           list<Pairs>::iterator Pa;
            for (Pa=h_table[index].begin();Pa!=h_table[index].end();Pa++)
            {
                if ((*Pa).key == key)
                {(*Pa).probe=i+1;
                    return (*Pa).value;
                }
                i++;
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {

            index = hash2(key,max_sz);
            int i = 0;

            while (!h_table[index].empty())
            {
                if (h_table[index].front().key == key)
                {

                    h_table[index].front().probe =probe;
                    probe=1;
                    return h_table[index].front().value;


                }
                if (collision_res == 1)
                {   probe ++;
                    index = (hash2(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {   probe ++;
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash2(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;

                // Avoid infinite loop when h_table is full
                if (i >= max_sz)
                {
                    break;
                }
            }
        }
        return -1;
    }

    int Find_pair_in_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash2(key,max_sz);
            int i=0;
           list<Pairs>::iterator Pa;
            for (Pa=h_table[index].begin();Pa!=h_table[index].end();Pa++)
            {
                if ((*Pa).key == key)
                {(*Pa).probe=i+1;
                    return (*Pa).probe;
                }
                i++;
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {

            index = hash2(key,max_sz);
            int i = 0;

            while (!h_table[index].empty())
            {
                if (h_table[index].front().key == key)
                {

                    h_table[index].front().probe =probe;
                    probe=1;
                    return h_table[index].front().probe;


                }
                if (collision_res == 1)
                {   probe ++;
                    index = (hash2(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {   probe ++;
                    int C1 = 7; // Auxiliary constant
                    int C2 = 11; // Auxiliary constant
                    index = (hash2(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;

                // Avoid infinite loop when h_table is full
                if (i >= max_sz)
                {
                    break;
                }
            }
        }
        return -1;
    }

    void Remove_from_Hash_table(const string key)
    {
        int index;
        if (collision_res == 0)
        {
            index = hash2(key,max_sz);
            for (auto it = h_table[index].begin(); it != h_table[index].end(); ++it)
            {
                if (it->key == key)
                {
                    h_table[index].erase(it);
                    return;
                }
            }
        }
        else if (collision_res == 1 || collision_res == 2)
        {
            index = hash2(key,max_sz);
            int i = 0;
            while (!h_table[index].empty())
            {
                if (h_table[index].front().key==key)
                {
                    h_table[index].pop_front();
                    return;
                }
                if (collision_res == 1)
                {
                    index = (hash2(key,max_sz) + i * auxHash(key,max_sz)) % max_sz;
                }
                else if (collision_res == 2)
                {
                    int C1 = 7;
                    int C2 = 11;
                    index = (hash2(key,max_sz) + C1 * i * auxHash(key,max_sz) + C2 * i * i) % max_sz;
                }
                ++i;
            }
        }
    }


};


void Print_pair(Hash_table Hash_table){
    for(int i =0;i<Hash_table.h_table.size();i++){
        if(!Hash_table.h_table[i].empty()){
            for (const Pairs& pa : Hash_table.h_table[i])
            {
                cout<<'('<<pa.key<<','<<pa.value<<','<<pa.col_count<<','<<pa.probe<<')'<<endl;
            }
        }
    }
}

void Print_pair(Hash_table2 Hash_table){
    for(int i =0;i<Hash_table.h_table.size();i++){
        if(!Hash_table.h_table[i].empty()){
            for (const Pairs& pa : Hash_table.h_table[i])
            {
                cout<<'('<<pa.key<<','<<pa.value<<','<<pa.col_count<<','<<pa.probe<<')'<<endl;
            }
        }
    }
}

int main()
{
    int N1 = 20000;
    int N = nextBiggerPrime(N1);

    Hash_table table1(N, 0);


    vector<string> keys;
    for (int i = 0; i < N1; i++)
    {
        keys.push_back(generateRandomWord());
    }

    for (int i = 0; i < N1; ++i)
    {
        if(table1.Find_in_Hash_table(keys[i])==-1)table1.Insert_into_Hash_table(keys[i],i);
    }



int collision_count=0;
for(int i=0;i<N;i++){
    if(!table1.h_table[i].empty()){
        for(Pairs p : table1.h_table[i])collision_count+=p.col_count;
    }
}
cout<< "Number of collision: "<< collision_count<<endl;

int probe =0;
for(int i=0;i< 1000;i++){
int ind=rand()%N1;
int x=table1.Find_pair_in_table(keys[ind]);

probe+=x;
//cout<< x<<' ';
}
//Print_pair(table1);
cout<<"Average Probes: "<<probe/1000.0<<endl;

    return 0;
}
