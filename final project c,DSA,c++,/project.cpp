#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertNode(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

void displayList(Node* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

class Stack {
    vector<int> s;
public:
    void push(int x) { s.push_back(x); }
    void pop() {
        if (!s.empty()) s.pop_back();
        else cout << "Stack is empty\n";
    }
    void display() {
        for (int x : s) cout << x << " ";
        cout << endl;
    }
};

class Queue {
    vector<int> q;
public:
    void enqueue(int x) { q.push_back(x); }
    void dequeue() {
        if (!q.empty()) q.erase(q.begin());
        else cout << "Queue is empty\n";
    }
    void display() {
        for (int x : q) cout << x << " ";
        cout << endl;
    }
};

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> left(a.begin()+l, a.begin()+m+1);
    vector<int> right(a.begin()+m+1, a.begin()+r+1);

    int i=0, j=0, k=l;
    while (i<left.size() && j<right.size())
        a[k++] = (left[i] < right[j]) ? left[i++] : right[j++];
    while (i<left.size()) a[k++] = left[i++];
    while (j<right.size()) a[k++] = right[j++];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l < r) {
        int m = (l+r)/2;
        mergeSort(a, l, m);
        mergeSort(a, m+1, r);
        merge(a, l, m, r);
    }
}

int partition(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low-1;
    for (int j=low; j<high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i+1], a[high]);
    return i+1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int pi = partition(a, low, high);
        quickSort(a, low, pi-1);
        quickSort(a, pi+1, high);
    }
}

int binarySearch(vector<int>& a, int key) {
    int l = 0, r = a.size()-1;
    while (l <= r) {
        int m = (l+r)/2;
        if (a[m] == key) return m;
        if (a[m] < key) l = m+1;
        else r = m-1;
    }
    return -1;
}

int main() {
    Node* head = nullptr;
    Stack stack;
    Queue queue;
    vector<int> arr;

    int choice, value;

    do {
        cout<< endl << "1. Insert into Linked List\n";
        cout << "2. Display Linked List\n";
        cout << "3. Stack Push\n";
        cout << "4. Stack Pop\n";
        cout << "5. Display Stack\n";
        cout << "6. Queue Enqueue\n";
        cout << "7. Queue Dequeue\n";
        cout << "8. Display Queue\n";
        cout << "9. Merge Sort\n";
        cout << "10. Quick Sort\n";
        cout << "11. Binary Search\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertNode(head, value);
            arr.push_back(value);
            break;
        case 2:
            displayList(head);
            break;
        case 3:
            cout << "Enter value: ";
            cin >> value;
            stack.push(value);
            break;
        case 4:
            stack.pop();
            break;
        case 5:
            stack.display();
            break;
        case 6:
            cout << "Enter value: ";
            cin >> value;
            queue.enqueue(value);
            break;
        case 7:
            queue.dequeue();
            break;
        case 8:
            queue.display();
            break;
        case 9:
            mergeSort(arr, 0, arr.size()-1);
            cout << "Sorted using Merge Sort\n";
            break;
        case 10:
            quickSort(arr, 0, arr.size()-1);
            cout << "Sorted using Quick Sort\n";
            break;
        case 11:
            cout << "Enter value to search: ";
            cin >> value;
            if (binarySearch(arr, value) != -1)
                cout << "Value found\n";
            else
                cout << "Value not found\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
