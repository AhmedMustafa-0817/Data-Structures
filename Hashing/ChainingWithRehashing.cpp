#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int val)
    {
        data = val;
        next = NULL;
    }
};

class HashTable
{
    Node** table;
    int size;
    int count;
    float maxLoad;

public:

    HashTable(int s = 5)
    {
        size = s;
        count = 0;
        maxLoad = 0.7;

        table = new Node*[size];

        for(int i = 0; i < size; i++)
            table[i] = NULL;
    }

    int hashFunction(int key)
    {
        return key % size;
    }

    bool isPrime(int n) {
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

    float loadFactor()
    {
        return (float)count / size;
    }

    void rehash()
    {
        int oldSize = size;
        Node** oldTable = table;

        size = nextPrime(size * 2);
        table = new Node*[size];

        for(int i = 0; i < size; i++)
            table[i] = NULL;

        count = 0;

        for(int i = 0; i < oldSize; i++)
        {
            Node* temp = oldTable[i];

            while(temp != NULL)
            {
                insert(temp->data);

                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }

        delete[] oldTable;

        cout << "Rehashed: New Size = " << size << endl;
    }

    void insert(int key)
    {
        int index = hashFunction(key);

        Node* newNode = new Node(key);

        if(table[index] == NULL)
        {
            table[index] = newNode;
        }
        else
        {
            Node* temp = table[index];

            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }

        count++;

        if(loadFactor() > maxLoad)
            rehash();
    }

    bool search(int key)
    {
        int index = hashFunction(key);

        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data == key)
                return true;

            temp = temp->next;
        }

        return false;
    }

    void deleteKey(int key)
    {
        int index = hashFunction(key);

        Node* temp = table[index];
        Node* prev = NULL;

        while(temp != NULL)
        {
            if(temp->data == key)
            {
                if(prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                count--;
                cout << "Deleted " << key << endl;
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Not Found" << endl;
    }

    void display()
    {
        cout << "\nSize: " << size << " Count: " << count
             << " Load Factor: " << loadFactor() << endl;

        for(int i = 0; i < size; i++)
        {
            cout << i << " : ";

            Node* temp = table[i];

            while(temp != NULL)
            {
                cout << temp->data << " -> ";
                temp = temp->next;
            }

            cout << "NULL" << endl;
        }
    }

    ~HashTable()
    {
        for(int i = 0; i < size; i++)
        {
            Node* temp = table[i];

            while(temp != NULL)
            {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }

        delete[] table;
    }
};

int main()
{
    HashTable h;

    h.insert(25);
    h.insert(35);
    h.insert(12);

    h.display();

    h.insert(7);

    h.display();

    h.insert(45);
    h.insert(18);

    h.display();

    cout << "\nSearch 35: " << h.search(35) << endl;
    cout << "Search 99: " << h.search(99) << endl;

    h.deleteKey(35);
    h.deleteKey(99);

    h.display();

    return 0;
}