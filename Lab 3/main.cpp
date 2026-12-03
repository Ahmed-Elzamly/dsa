#include <iostream>

using namespace std;
#include <iostream>
using namespace std;
class Node {
    public:
        int data;
        Node* next;
        Node* prev;

        Node(int value) {
            data = value;
            next = NULL;
            prev = NULL;
        }
};
class LinkedList {
private:

    Node* head;
    Node* tail;

public:
    LinkedList() {
        head = NULL;
        tail = NULL;
    }

    void add(int value) {
        Node* newNode = new Node(value);

        if (head == NULL) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    int pop() {
        if (head == NULL)
            throw "List is Empty ";

        Node* temp = tail;
        int ret = tail->data;
        if (head == tail) {
            head = tail = NULL;
        }
        else {
            tail = tail->prev;
            tail->next = NULL;
        }

        delete temp;
        return ret;
    }

    void display() {
        Node* current = head;

        while (current != NULL) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }
    /// bubble Sort on LinkedList
    void bubbleSort(){
        if (head == NULL)
            return;
        bool flag = false;
        while(!flag){
            Node* cur = head;
            flag = true;
            while(cur->next != NULL){
                if(cur->next->data < cur->data){
                        flag = false;
                    swap(cur->data , cur->next->data);
                }
                cur = cur->next;
            }
        }
    }
    ///Selection Sort on LinkedList
    void selectionSort() {
    Node* cur = head;
    while (cur != NULL) {
        Node* min = cur;
        Node* temp = cur->next;
        while (temp != NULL) {
            if (temp->data < min->data) {
                min = temp;
            }

            temp = temp->next;
        }
        swap(cur->data, min->data);
        cur = cur->next;
    }
}
///Binary Search on LinkedList
int binarySearch(int value) {
    Node* start = head;
    Node* end = tail;
    while (start != end && start != end->next) {
        Node* mid = start;
        Node* temp = start;
        int count = 0;
        while (temp != end->next) {
            count++;
            temp = temp->next;
        }
        for (int i = 0; i < count / 2; i++) {
            mid = mid->next;
        }
        if (mid->data == value)
            return 1;
        else if (mid->data < value)
            start = mid->next;
        else
            end = mid->prev;
    }
    if (start == end && start != NULL && start->data == value)
        return 1;

    return 0;
}
};
///Insertion Sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}
int main()
{
    LinkedList l;
    l.add(10);
    l.add(200);
    l.add(80);
    l.add(60);
    l.add(90);
    l.display();
    ///l.bubbleSort();
    l.selectionSort();
    l.display();
    cout << l.binarySearch(50) << endl; // 0
    cout << l.binarySearch(90) << endl; // 1
    /// Applying Insertion Sort on array
    int arr[] = {80 , 20 ,90 , 10 , 100 , 200 , 50};
    insertionSort(arr , 7);
    for(int i = 0 ; i < 7 ; i++){
        cout << arr[i] << " " ;
    }
    cout << endl;
    return 0;
}
