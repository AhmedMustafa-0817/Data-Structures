// Linear Probing, Quadratic Probing, Double Hashing wiht ReHashing

#include <iostream>
using namespace std;

class HashTable
{
    int* table;
    int* status;      // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int size;
    int count;
    int method;       // 1 = Linear, 2 = Quadratic, 3 = Double
    int R;            // prime smaller than size, used by hash2
    float maxLoad;

    bool isPrime(int n)
    {
        if(n < 2)
            return false;

        for(int i = 2; i < n; i++)
            if(n % i == 0)
                return false;

        return true;
    }

    int nextPrime(int n)
    {
        while(!isPrime(n))
            n++;

        return n;
    }

    int prevPrime(int n)
    {
        while(n > 2 && !isPrime(n))
            n--;

        return n;
    }

    void allocate(int s)
    {
        size = s;
        count = 0;
        R = prevPrime(size - 1);     // R changes with every new size
        table = new int[size];
        status = new int[size];

        for(int i = 0; i < size; i++)
        {
            table[i] = -1;
            status[i] = 0;
        }
    }

    int hash1(int key)
    {
        return key % size;
    }

    int hash2(int key)
    {
        return 7 - (key % 7);
    }

    int probe(int key, int i)
    {
        if(method == 1)
            return (hash1(key) + i) % size;
        else if(method == 2)
            return (hash1(key) + i * i) % size;
        else
            return (hash1(key) + i * hash2(key)) % size;
    }

    void place(int key)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i);

            if(status[index] != 1)
            {
                table[index] = key;
                status[index] = 1;
                count++;
                return;
            }
        }

        cout << "Table Full: " << key << endl;
    }

    void rehash()
    {
        int oldSize = size;
        int* oldTable = table;
        int* oldStatus = status;

        allocate(nextPrime(2 * oldSize));

        for(int i = 0; i < oldSize; i++)
        {
            if(oldStatus[i] == 1)
                place(oldTable[i]);
        }

        delete[] oldTable;
        delete[] oldStatus;

        cout << "Rehashed: " << oldSize << " -> " << size << endl;
    }

public:

    HashTable(int s, int m)
    {
        method = m;

        if(method == 2)
            maxLoad = 0.5;
        else
            maxLoad = 0.7;

        allocate(s);
    }

    float loadFactor()
    {
        return (float)count / size;
    }

    int search(int key)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i);

            if(status[index] == 0)
                return -1;

            if(status[index] == 1 && table[index] == key)
                return index;
        }

        return -1;
    }

    void insert(int key)
    {
        if(search(key) != -1)
        {
            cout << "Duplicate: " << key << endl;
            return;
        }

        if(loadFactor() >= maxLoad)
            rehash();

        place(key);
    }

    void deleteKey(int key)
    {
        int index = search(key);

        if(index == -1)
        {
            cout << "Not Found" << endl;
            return;
        }

        status[index] = 2;
        count--;
        cout << "Deleted " << key << endl;
    }

    void display()
    {
        cout << "Size: " << size << " Count: " << count
             << " Load Factor: " << loadFactor() << endl;

        for(int i = 0; i < size; i++)
        {
            cout << i << " : ";

            if(status[i] == 0)
                cout << "EMPTY" << endl;
            else if(status[i] == 1)
                cout << table[i] << endl;
            else
                cout << "DELETED" << endl;
        }
    }

    ~HashTable()
    {
        delete[] table;
        delete[] status;
    }
};

int main()
{
    string names[3] = {"Linear Probing", "Quadratic Probing", "Double Hashing"};
    int keys[8] = {50, 700, 76, 85, 92, 73, 34, 51};

    for(int method = 1; method <= 3; method++)
    {
        cout << "\n===== " << names[method - 1] << " =====" << endl;

        HashTable h(7, method);

        for(int i = 0; i < 4; i++)
            h.insert(keys[i]);

        cout << "\nBefore rehash:" << endl;
        h.display();

        cout << endl;
        for(int i = 4; i < 8; i++)
            h.insert(keys[i]);

        cout << "\nAfter rehash:" << endl;
        h.display();

        cout << "\nSearch 51: " << h.search(51) << endl;
        h.deleteKey(34);
        cout << "Search 51 after deleting 34: " << h.search(51) << endl;
    }

    return 0;
}