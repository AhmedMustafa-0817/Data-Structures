// Linear Probing, Quadratic Probing, Double Hashing
#include <iostream>
using namespace std;

class HashTable
{
    int table[10];
    int size;

public:

    HashTable()
    {
        size = 10;

        for(int i = 0; i < size; i++)
            table[i] = -1;
    }

    int hash1(int key)
    {
        return key % size;
    }

    int hash2(int key)
    {
        return 7 - (key % 7); // R-(key%R) where R is the closest prime number lesser than max size i.e. 10
    }

    int probe(int key, int i, int method)
    {
        if(method == 1)
            return (hash1(key) + i) % size;
        else if(method == 2)
            return (hash1(key) + i * i) % size;
        else
            return (hash1(key) + i * hash2(key)) % size;
    }

    void insert(int key, int method)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i, method);

            if(table[index] == -1 || table[index] == -2)
            {
                table[index] = key;
                return;
            }
        }

        cout << "Table Full" << endl;
    }

    bool search(int key, int method)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i, method);

            if(table[index] == -1)
                return false;

            if(table[index] == key)
                return true;
        }

        return false;
    }

    void deleteKey(int key, int method)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i, method);

            if(table[index] == -1)
                break;

            if(table[index] == key)
            {
                table[index] = -2;
                cout << "Deleted" << endl;
                return;
            }
        }

        cout << "Not Found" << endl;
    }

    void display()
    {
        for(int i = 0; i < size; i++)
            cout << i << " : " << table[i] << endl;
    }
};

int main()
{
    string names[3] = {"Linear Probing", "Quadratic Probing", "Double Hashing"};

    for(int method = 1; method <= 3; method++)
    {
        HashTable h;

        cout << "\n--- " << names[method - 1] << " ---" << endl;

        h.insert(25, method);
        h.insert(35, method);
        h.insert(45, method);

        h.display();

        cout << "Search 35: " << h.search(35, method) << endl;

        h.deleteKey(35, method);
    }

    return 0;
}