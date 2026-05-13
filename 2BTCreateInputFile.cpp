#include <iostream>
#include <fstream>
using namespace std;

// Node definition
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

// Queue for Node*
class Queue {
public:
    Node** arr;
    int front, rear, size, capacity;

    Queue(int cap) {
        capacity = cap;
        front = 0;
        rear = 0;
        size = 0;
        arr = new Node*[capacity];
    }

    void enqueue(Node* val) {
        if (size == capacity) {
            cout << "overflow\n";
            return;
        }
        arr[rear] = val;
        rear = (rear + 1) % capacity;
        size++;
    }

    Node* dequeue() {
        if (size == 0) {
            cout << "underflow\n";
            return NULL;
        }
        Node* temp = arr[front];
        front = (front + 1) % capacity;
        size--;
        return temp;
    }

    bool isEmpty() {
        return size == 0;
    }
};

// Create tree from level-order array
Node* createBT(int a[], int n) {
    if (n == 0 || a[0] == -1) return NULL;

    Node* root = new Node(a[0]);
    Queue q(n);
    q.enqueue(root);

    int i = 1;
    while (i < n && !q.isEmpty()) {
        Node* current = q.dequeue();

        // left child
        if (i < n && a[i] != -1) {
            current->left = new Node(a[i]);
            q.enqueue(current->left);
        }
        i++;

        // right child
        if (i < n && a[i] != -1) {
            current->right = new Node(a[i]);
            q.enqueue(current->right);
        }
        i++;
    }
    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// -----------------------------
// MAIN
// -----------------------------
int main() {
    ifstream fin("tree.txt"); // File should contain: 1 2 3 -1 -1 4 5
    if (!fin) {
        cout << "Error opening file.\n";
        return 1;
    }

    int temp[100]; // assuming max 100 nodes
    int n = 0;
    while (fin >> temp[n]) n++;
    fin.close();

    Node* root = createBT(temp, n);
    cout << "Inorder traversal:\n";
    inorder(root);
    cout << endl;

    return 0;
}
