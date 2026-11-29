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
    Node* table[10];
    int size;

public:

    HashTable()
    {
        size = 10;

        for(int i = 0; i < size; i++)
            table[i] = NULL;
    }

    int hashFunction(int key)
    {
        return key % size;
    }

    void insert(int key)
    {
        int index = hashFunction(key);

        Node* newNode = new Node(key);

        if(table[index] == NULL)
        {
            table[index] = newNode;
            return;
        }

        Node* temp = table[index];

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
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
                cout << "Deleted" << endl;
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Not Found" << endl;
    }

    void display()
    {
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
};

int main()
{
    HashTable h;

    h.insert(25);
    h.insert(35);
    h.insert(45);
    h.insert(12);

    h.display();

    cout << "\nSearch 35: " << h.search(35) << endl;

    h.deleteKey(35);

    h.display();

    return 0;
}