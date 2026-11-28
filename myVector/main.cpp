#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

template <typename T>
class MyVector
{
    T* data;
    int sz;
    int cap;

    void resize(int newCap){
        T* newData = new T[newCap];
        for(int i = 0; i < sz; i++){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

public:
    MyVector(){
        sz = 0;
        cap = 2;
        data = new T[cap];
    }

    ~MyVector(){
        delete[] data;
    }

    void push_back(const T& value){
        if(sz == cap){
            resize(cap * 2);
        }
        data[sz++] = value;
    }

    void pop_back(){
        if(sz == 0){
            cout << "Vector is empty !!!" << endl;
            return;
        }
        sz--;
    }

    void clear(){
        sz = 0;
    }

    int size(){
        return sz;
    }

    int capacity(){
        return cap;
    }


T& operator[](int index){
    if(index < 0 || index >= sz){
        throw out_of_range("Index out of range");
    }
    return data[index];
}
};

class Customer
{
    int id;
    string name;
public:
    Customer() : id(0), name("") {}
    Customer(int id, const string& name) : id(id), name(name) {}
    void setName(const string& n){ name = n; }
    string getName(){return name;}
};

int main(){
    // ---------- int ----------
    cout << "=== MyVector<int> ===" << endl;
    MyVector<int> a;
    for(int i = 1; i <= 9; i++){
        a.push_back(i * 10);
        cout << "push_back(" << i * 10 << ") -> size=" << a.size()
             << ", capacity=" << a.capacity() << endl;   // 2,4,8,16
    }
    a[0] = 999;                     // modify through []
    for(int i = 0 ; i < a.size() ; i++){
        cout << a[i] << " ";
    }
    cout << endl;
    a.pop_back();
    cout << "after pop_back" << endl;
    for(int i = 0 ; i < a.size() ; i++){
        cout << a[i] << " ";
    }
    cout << endl;
    a.clear();
    cout << "after clear" << endl;
    for(int i = 0 ; i < a.size() ; i++){
        cout << a[i] << " ";
    }
    cout << endl;
    cout << "capacity = " << a.capacity() << endl;
    a.push_back(7);
    cout << "after push_back" << endl;
    for(int i = 0 ; i < a.size() ; i++){
        cout << a[i] << " ";
    }
    cout << endl;

    // ---------- double ----------
    cout << "\n=== MyVector<double> ===" << endl;
    MyVector<double> d;
    d.push_back(1.5);
    d.push_back(2.25);
    d.push_back(3.75);
    d[1] = 9.99;
    cout << "double vector" << endl;
    for(int i = 0 ; i < d.size() ; i++){
        cout << d[i] << " ";
    }
    cout << endl;

    // ---------- Customer ----------
    cout << "\n=== MyVector<Customer> ===" << endl;
    MyVector<Customer> customers;
    customers.push_back(Customer(1, "Ahmed"));
    customers.push_back(Customer(2, "Sara"));
    customers.push_back(Customer(3, "Omar"));   // triggers growth 2 -> 4
    customers[1].setName("Salma");              // modify through []
    cout << "display customers' names" << endl;
    for(int i = 0 ; i < customers.size() ; i++){
        cout << customers[i].getName() << " ";
    }
    cout << endl;
    customers.pop_back();
    cout << "display customers' names after pop_back" << endl;
    for(int i = 0 ; i < customers.size() ; i++){
        cout << customers[i].getName() << " ";
    }
    cout << endl;


    return 0;
}
