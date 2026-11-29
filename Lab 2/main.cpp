#include <iostream>

using namespace std;
class StackNode{
public:
    int data;
    StackNode* next;
    StackNode(int data){
       this -> data = data;
       this -> next = NULL;
    }
};
class LLStack{
    StackNode* head;
    int cnt = 0;
public:
    LLStack(const LLStack& st){
        this->head = NULL;
        StackNode* cur1 = st.head;
        StackNode* cur2 = this->head;
        while(cur1 != NULL){
            StackNode* node = new StackNode(cur1->data);
            if(head == NULL){
                head = node;
            }
            else{
                cur2->next = node;
            }
            cur2 = node;
            cur1 = cur1->next;
        }
    }
    LLStack(){
        head = NULL;
    }
    void push(int data){
        StackNode* node = new StackNode(data);
        node->next=head;
        head = node;
        cnt++;
    }
    int pop(){
        if(head == NULL){
            throw "Stack is Empty";
        }
        else{
            StackNode* cur = head;
            int curData = head->data;
            head = head->next;
            delete cur;
            cnt--;
            return curData;
        }
    }
    ~LLStack(){
        while(head != NULL){
            StackNode* cur = head;
            head = head->next;
            delete cur;
        }
    }
    void Clear(){
            while(head != NULL){
            StackNode* cur = head;
            head = head->next;
            delete cur;
        }
    }
     LLStack& operator=(const LLStack& st) {
         Clear();
         this->head = NULL;
        StackNode* cur1 = st.head;
        StackNode* cur2 = this->head;
        while(cur1 != NULL){
            StackNode* node = new StackNode(cur1->data);
            if(head == NULL){
                head = node;
            }
            else{
                cur2->next = node;
            }
            cur2 = node;
            cur1 = cur1->next;
        }
        return *this;
     }
     int Size(){
        return cnt;
     }
};
class CircularQueue{
    int Front;
    int rear;
    int* arr;
public:
    CircularQueue(){
        Front = 0;
        rear = -1;
        arr = new int[5];
    }
    bool Empty(){
        return Front == 0 && rear == -1;
    }
    bool full(){
        return (rear + 1)% 5 == Front && rear != -1;
    }
    void enqueue(int value){
        if(full())
            throw "Queue is full";
        else{
            rear++;
            rear %= 5;
            arr[rear] = value;
        }
    }
    int dequeue(){
        if(Empty())
            throw "Queue is Empty";
        else{
            int ret = arr[Front];
            if(Front == rear){
                rear = -1;
                Front = 0;
            }
            else{
            Front++;
            Front %= 5;
            }
            return ret;
        }
    }
    int FrontElement(){
        if(Empty())
            throw "Queue is Empty";
        else
        return arr[Front];
    }
    int Back(){
        if(Empty())
            throw "Queue is Empty";
        else
        return arr[rear];
    }
    int Size(){
        int cnt = 0;
        if(Empty()) return cnt;
        for(int i = Front ; i != rear; i = (i+1)%5){
            cnt++;
        }
        return cnt;
    }
};
class QueueNode{
public:
    int data;
    QueueNode* next;
    QueueNode(int data){
        this->data = data;
        next = NULL;
    }
};
class LLQueue{
    QueueNode* Front;
    QueueNode* rear;
public:
     LLQueue(){
        Front = NULL;
        rear = NULL;
     }
     void enqueue(int value){
        QueueNode* n = new QueueNode(value);
        if(Front == NULL){
            Front = n;
            rear = n;
        }
        else{
            rear->next = n;
            rear = n;
        }
     }
     int dequeue(){
        if(Front == NULL)
            throw "Queue is Empty";
        else{
            QueueNode* cur = Front;
            int ret = cur->data;
            if(Front == rear){
                rear = NULL;
            }
            Front = Front->next;
            delete cur;
            return ret;
        }
     }
     void Clear(){
        while(Front != NULL){
           dequeue();
        }
     }
     ~LLQueue(){
        while(Front != NULL){
           dequeue();
        }
     }
};
int main()
{
    LLStack s;
    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    try{
        cout << s.pop() << endl;
        cout << s.pop() << endl;
        cout << s.pop() << endl;
        cout << s.pop() << endl;
        cout << s.pop() << endl;
    }catch(const char * msg){
        cout << msg << endl;
    }
    CircularQueue cq;
    try{
    cq.enqueue(5);
    cq.enqueue(10);
    cq.enqueue(15);
    cq.enqueue(20);
    cq.enqueue(30);
    cq.enqueue(40);

    }catch(const char* msg){
        cout << msg << endl;
    }
    try{
    cout << cq.dequeue() << endl;
    cout << cq.dequeue() << endl;
    cout << cq.dequeue() << endl;
    cout << cq.dequeue() << endl;
    cout << cq.dequeue() << endl;
    cout << cq.dequeue() << endl;

    }catch(const char* msg){
        cout << msg << endl;
    }

    LLQueue lq;
    lq.enqueue(12);
    lq.enqueue(14);
    lq.enqueue(16);
    lq.enqueue(18);
    try{
        cout << lq.dequeue() << endl;
        cout << lq.dequeue() << endl;
        cout << lq.dequeue() << endl;
        cout << lq.dequeue() << endl;
        cout << lq.dequeue() << endl;
    }catch(const char* msg){
        cout << msg << endl;
    }

    cout << "Enter the number to calc factorial : ";
    int n; cin >> n;
    LLStack st;
    for(int i = n ; i >= 1 ; i--){
        st.push(i);
    }
    while(st.Size() > 1){
        int a = st.pop();
        int b = st.pop();
        st.push(a * b);
    }
    cout << "Factorial of " << n << " is : " << st.pop() << endl;
    return 0;
}
