#include <iostream>
using namespace std;

class HashTable
{
    int table[11];
    int status[11];   // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int size;

public:

    HashTable()
    {
        size = 11;

        for(int i = 0; i < size; i++)
        {
            table[i] = -1;
            status[i] = 0;
        }
    }

    int hashFunction(int key, int i)
    {
        return (key % size + i * i) % size;
    }

    int search(int key)
    {
        for(int i = 0; i < size; i++)
        {
            int index = hashFunction(key, i);

            if(status[index] == 0)
                return -1;

            if(status[index] == 1 && table[index] == key)
                return index;
        }

        return -1;
    }

    void insert(int key)
    {
        int firstDeleted = -1;
        int emptyIndex = -1;

        for(int i = 0; i < size; i++)
        {
            int index = hashFunction(key, i);

            if(status[index] == 0)
            {
                emptyIndex = index;
                break;
            }

            if(status[index] == 2 && firstDeleted == -1)
                firstDeleted = index;

            if(status[index] == 1 && table[index] == key)
            {
                cout << "Duplicate: Transaction " << key << " already exists" << endl;
                return;
            }
        }

        int target;

        if(firstDeleted != -1)
            target = firstDeleted;
        else
            target = emptyIndex;

        if(target == -1)
        {
            cout << "Table Full: Cannot insert " << key << endl;
            return;
        }

        table[target] = key;
        status[target] = 1;

        cout << "Inserted " << key << " at index " << target << endl;
    }

    void searchKey(int key)
    {
        int index = search(key);

        if(index != -1)
            cout << "Transaction " << key << " Found at index " << index << endl;
        else
            cout << "Transaction " << key << " Not Found" << endl;
    }

    void deleteKey(int key)
    {
        int index = search(key);

        if(index == -1)
        {
            cout << "Transaction " << key << " Not Found" << endl;
            return;
        }

        status[index] = 2;

        cout << "Removed " << key << " from index " << index << endl;
    }

    void display()
    {
        cout << "\nHash Table:" << endl;

        for(int i = 0; i < size; i++)
        {
            cout << i << " : ";

            if(status[i] == 0)
                cout << "EMPTY" << endl;
            else if(status[i] == 1)
                cout << table[i] << " (OCCUPIED)" << endl;
            else
                cout << table[i] << " (DELETED)" << endl;
        }
    }
};

int main()
{
    HashTable h;

    int codes[6] = {22, 33, 44, 55, 66, 77};

    for(int i = 0; i < 6; i++)
        h.insert(codes[i]);

    cout << endl;
    h.searchKey(55);
    h.searchKey(77);

    cout << endl;
    h.deleteKey(33);

    cout << endl;
    h.searchKey(66);

    cout << endl;
    h.insert(88);

    cout << endl;
    h.insert(55);

    cout << endl;
    h.deleteKey(44);

    cout << endl;
    h.insert(99);

    h.display();

    return 0;
}