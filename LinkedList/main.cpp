#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* prev;
    Node* next;
    Node(int data){
        this->data = data;
        this-> prev = NULL;
        this-> next = NULL;
    }
};

class LinkedList{
    Node* head;
    Node* tail;
    int cnt;
    Node* getNodeUsingData(int data)
    {
        Node * current =head;
        while(current !=NULL)
        {
            if(current->data == data )
            {
                return current;
            }
            current =current->next;
        }
        return NULL;
    }
public:
    LinkedList(){
        head = NULL;
        tail = NULL;
        cnt = 0;
    }
    void add(int data){
        Node* n = new Node(data);
        if(head == NULL){
            head = tail = n;
        }
        else{
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
        cnt++;
    }
    void InsertAfter(int data, int afterData){
        if(head == NULL){
             cout << "The data to insert after doesn't exist !!" << endl;
             return;
        }
        Node* cur = head;
        bool added = false;
        while(cur->next != NULL){
            if(cur -> data == afterData){
                Node* n = new Node(data);
                n->next = cur->next;
                n->prev = cur;
                cur->next->prev = n;
                cur->next = n;
                added = true;
                break;
            }
            cur=cur->next;
        }
        if(!added){
            if(cur->data == afterData){
                Node* n = new Node(data);
                n->next = cur->next;
                n->prev = cur;
                cur->next = n;
                tail = n;
                added = true;
                cnt++;
                return;
            }
            else{
                cout << "The data to insert after doesn't exist !!" << endl;
            }
        }
        else{
            cnt++;
        }
    }
    void InsertBefore(int data, int beforeData){
            if(head == NULL){
             cout << "The data to insert before doesn't exist !!" << endl;
             return;
        }
        Node* cur = head;
        bool added = false;
        if(cur->data == beforeData){
            Node* n = new Node(data);
            n->prev = cur->prev;
            n->next = cur;
            cur->prev = n;
            head = n;
            added = true;
            cnt++;
            return;
        }
        while(cur != NULL){
            if(cur -> data == beforeData){
                Node* n = new Node(data);
                n->prev = cur->prev;
                n->next = cur;
                cur->prev->next = n;
                cur->prev = n;
                added = true;
                break;
            }
            cur=cur->next;
        }
        if(!added){
            cout << "The data to insert before doesn't exist !!" << endl;
        }
        else{
            cnt++;
        }
    }
    int GetCount(){
        return cnt;
    }
    int GetDataByIndex(int index){
        if(index < 0 || index >= this->cnt){
            cout << "Index out of range" << endl;
            return -1;
        }
        int i = 0;
        Node* cur = head;
        while(i < index){
            cur = cur->next;
            i++;
        }
        return cur->data;
    }
    int& operator[](int index){
    if(index < 0 || index >= cnt){
        cout << "index is out of range" << endl;
        int* x = new int(-1);
        return *x;
    }
    Node* cur = head;
    int i = 0;
    while(i < index){
        i++;
        cur = cur->next;
    }
    return cur->data;
    }

    void display(){
        Node* cur = head;
        while(cur != NULL){
            cout << cur -> data << " ";
            cur = cur->next;
        }
        cout << endl;
    }
    bool searchNodeBydata(int data)
    {
        Node * node=getNodeUsingData(data);
        if(node == NULL)
        {
            return false;
        }
        else
        {
            return true;
        }
    }

    void removeNode(int data){
    Node * node =getNodeUsingData(data);
    if(node == NULL){
        cout<<"Element Not found to delete"<<endl;
        return ;
    }
    cnt--;
    //Remove First
    if(node == head){
        if(tail == node ){
            tail=head=NULL;
        }else{
            head=head->next;
            head->prev=NULL;
        }
    }
    //Remove Last
    else if (node == tail){
        tail=node->prev;
        tail->next=NULL;

    }else{ //Remove mid
        Node * C=node->next;
        Node * B=node->prev;
        C->prev=B;
        B->next=C;
    }
    delete node;
}
~LinkedList(){
    Node * current=head;
    Node * currentold=NULL;
    /*while(current !=NULL){
        currentold=current;
        current=current->next;
        delete currentold;
    }
    */
    while(current !=NULL){
        currentold=current;
        current=current->next;
        removeNode(currentold->data);
    }
    head=tail=NULL;
}
};

int main()
{
    LinkedList list;

    cout << "--- add ---" << endl;
    list.add(10);
    list.add(20);
    list.add(30);
    list.display();                       // 10 20 30
    cout << "Count: " << list.GetCount() << endl;   // 3

    cout << "--- InsertAfter ---" << endl;
    list.InsertAfter(15, 10);             // middle
    list.display();                       // 10 15 20 30
    list.InsertAfter(40, 30);             // after tail (tail must update)
    list.display();                       // 10 15 20 30 40
    list.InsertAfter(99, 1000);           // not found
                                          // The data to insert after doesn't exist !!

    cout << "--- InsertBefore ---" << endl;
    list.InsertBefore(5, 10);             // before head (head must update)
    list.display();                       // 5 10 15 20 30 40
    list.InsertBefore(25, 30);            // middle
    list.display();                       // 5 10 15 20 25 30 40
    list.InsertBefore(99, 1000);          // not found
                                          // The data to insert before doesn't exist !!
    cout << "Count: " << list.GetCount() << endl;   // 7

    cout << "--- GetDataByIndex ---" << endl;
    cout << list.GetDataByIndex(0) << endl;   // 5
    cout << list.GetDataByIndex(3) << endl;   // 20
    cout << list.GetDataByIndex(6) << endl;   // 40
    cout << list.GetDataByIndex(7) << endl;   // Index out of range, then -1
    cout << list.GetDataByIndex(-1) << endl;  // Index out of range, then -1

    cout << "--- operator[] ---" << endl;
    cout << list[2] << endl;              // 15
    list[2] = 150;                        // modify through reference
    list.display();                       // 5 10 150 20 25 30 40
    cout << list[100] << endl;            // index is out of range, then -1

    cout << "--- search ---" << endl;
    cout << boolalpha;
    cout << list.searchNodeBydata(25) << endl;    // true
    cout << list.searchNodeBydata(999) << endl;   // false

    cout << "--- removeNode ---" << endl;
    list.removeNode(5);                   // head
    list.display();                       // 10 150 20 25 30 40
    list.removeNode(40);                  // tail
    list.display();                       // 10 150 20 25 30
    list.removeNode(25);                  // middle
    list.display();                       // 10 150 20 30
    list.removeNode(999);                 // Element Not found to delete
    cout << "Count: " << list.GetCount() << endl;   // 4

    cout << "--- remove everything ---" << endl;
    list.removeNode(10);
    list.removeNode(150);
    list.removeNode(20);
    list.removeNode(30);
    list.display();                       // (empty line)
    cout << "Count: " << list.GetCount() << endl;   // 0

    cout << "--- reuse after empty (head/tail reset check) ---" << endl;
    list.add(1);
    list.add(2);
    list.InsertAfter(3, 2);
    list.InsertBefore(0, 1);
    list.display();                       // 0 1 2 3
    cout << "Count: " << list.GetCount() << endl;   // 4

    return 0;
}
