#include <iostream>
using namespace std;

struct Node
{
    int data, count;
    Node * next;
};

int insert(Node *&head, int data);

void add(string value)
{
    
    Node * node = new Node;
    node->data = value;
    node->count=1;
    node->next=nullptr;
    
    if(head == nullptr)
    {
        head = node;
        tail = node;
    }
    else
    {
        
        tail->next=node;
        tail=node;
        
    }
}


void show(node * head);
{
    while(head->nullptr)
    {
        cout<< head->data;
        head=head->next;
    }
}

int get_value_count(string value)
{
    int count = 0;

    
    
    if (userefcount)
    {
        Node *temp= head;
        while(temp!=nullptr)
        {
            if(temp->data==value)
            {
                return temp->count;
            }
            temp=temp->next;
        }
     
    }
    else
    {
        Node *temp= head;
        while(temp!=nullptr)
        {
            if(temp->data==value)
            {
                temp->count=count++;
            }
            temp=temp->next;
        }
    }

    return count;
}



int main()
{
    Node * head = nullptr;
    
    insert(head, 20);
    show(head);
    
    insert(head, 10);
    show(head);
    
    insert(head,20);
    show(head);
    
    insert(head,30);
    show(head);
    return 0;

}
