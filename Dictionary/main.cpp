#include <iostream>

using namespace std;

class Node {
    public :
    string key ;
    string value;
    Node * next;
    Node(string k, string val):key(k), value(val),next(NULL){}
};
class HashTable{
    int size;
    Node ** table;
    public :
    HashTable( int size ){
        this->size=size;
        table = new Node* [size];
        for(int i=0; i<size; i++){
            table[i]=NULL;
        }
    }
    int hashFunction(string  key ) {
            unsigned long int hashValue=0;
            for(int i = 0 ; i < key.size() ; i++){
               hashValue *= 31;
               hashValue += key[i];
            }
            return hashValue%size;
    }
    void insert(string key, string value){
            int index= hashFunction(key);
            Node * current=table[index];
            while(current != NULL){
                if(current->key == key){
                    current->value=value;
                    return ;
                }
                current=current->next;
            }
            Node *newNode=new Node(key,value);
            newNode->next = table[index];
            table[index]= newNode;
    }
    string& operator[](const string& key) {
        int index = hashFunction(key);
        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        Node* newNode = new Node(key, "");
        newNode->next = table[index];
        table[index] = newNode;
        return newNode->value;
    }

    string search(string key){
        int index= hashFunction(key);
        Node * current = table[index];
        while(current!=NULL){
            if (current->key == key){
                return current->value;
            }
            current=current->next;
        }
        return "Key Not found";
    }

    void display( ){
        for(int i=0; i<size; i++){
            Node * current = table[i];
            cout<<"index "<< i <<" : ";
            while(current!=NULL){
                cout << current->key<<":"<<current->value<<"  ,  ";
                current=current->next;
            }
            cout <<endl;
          }
    }

    ~ HashTable(){
         for(int i=0; i<size; i++){
            Node * current = table[i];
            while(current!=NULL){
                Node * temp = current;
                current=current->next;
                delete temp;
            }
            cout <<endl;
          }
        delete [] table;
    }

};
int main() {
    HashTable dict(5);   // small size on purpose, so collisions show up in display()

    // add words (English -> Arabic)
    dict.insert("apple", "tuffaha");
    dict.insert("book", "kitab");
    dict.insert("water", "maa");
    dict.insert("house", "bayt");
    dict.insert("sun", "shams");
    dict.insert("moon", "qamar");
    dict.insert("tree", "shajara");

    cout << "--- Table contents ---" << endl;
    dict.display();

    cout << "\n--- Search ---" << endl;
    cout << "book  -> " << dict.search("book") << endl;
    cout << "water -> " << dict.search("water") << endl;
    cout << "car   -> " << dict.search("car") << endl;

    cout << "\n--- Update an existing key with insert ---" << endl;
    dict.insert("book", "kitaab");
    cout << "book  -> " << dict.search("book") << endl;

    cout << "\n--- operator[] ---" << endl;
    dict["car"] = "sayyara";
    dict["sun"] = "shams (updated)";
    cout << "car   -> " << dict["car"] << endl;
    cout << "sun   -> " << dict["sun"] << endl;

    cout << "\n--- Final table ---" << endl;
    dict.display();

    return 0;
}
