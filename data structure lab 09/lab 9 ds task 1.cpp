#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Student {
    string name;
    int rollNo;
    int marks;
    Student* left;
    Student* right;

    Student(string n, int r, int m) {
        name = n;
        rollNo = r;
        marks = m;
        left = right = NULL;
    }
};

class MaxHeap {
private:
    Student* heap[100];
    int size;
    void swapStudents(int i, int j) {
        Student* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[index]->marks > heap[parent]->marks) {
                swapStudents(index, parent);
                index = parent;
            }
            else {
                break;
            }
        }
    }
    void heapifyDown(int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size &&
                heap[left]->marks > heap[largest]->marks) {
                largest = left;
            }

            if (right < size &&
                heap[right]->marks > heap[largest]->marks) {
                largest = right;
            }

            if (largest != index) {
                swapStudents(index, largest);
                index = largest;
            }
            else {
                break;
            }
        }
    }
    void updatePointers() {
        for (int i = 0; i < size; i++) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            heap[i]->left = (left < size) ? heap[left] : NULL;
            heap[i]->right = (right < size) ? heap[right] : NULL;
        }
    }

public:
    MaxHeap() {
        size = 0;
    }
    void insert(string name, int rollNo, int marks) {
        if (size >= 100) {
            cout << "Heap is full!\n";
            return;
        }

        Student* newStudent =
            new Student(name, rollNo, marks);

        heap[size] = newStudent;

        heapifyUp(size);
        size++;

        updatePointers();

        cout << name << " inserted successfully.\n";
    }
    void display() {
        if (size == 0) {
            cout << "Heap is empty!\n";
            return;
        }

        cout << "\nStudent Merit List (Level Order):\n";

        queue<Student*> q;
        q.push(heap[0]);

        while (!q.empty()) {
            Student* current = q.front();
            q.pop();

            cout << "Name: " << current->name
                 << " | Roll No: " << current->rollNo
                 << " | Marks: " << current->marks
                 << endl;

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }
    }
    void deleteHighest() {
        if (size == 0) {
            cout << "Heap is empty!\n";
            return;
        }

        cout << "\nDeleted Highest Merit Student:\n";
        cout << "Name: " << heap[0]->name
             << " | Roll No: " << heap[0]->rollNo
             << " | Marks: " << heap[0]->marks
             << endl;

        delete heap[0];

        if (size == 1) {
            size = 0;
            return;
        }

        heap[0] = heap[size - 1];
        size--;

        heapifyDown(0);
        updatePointers();
    }
    ~MaxHeap() {
        for (int i = 0; i < size; i++) {
            delete heap[i];
        }
    }
};

int main() {
    MaxHeap h;

    h.insert("Ali", 101, 85);
    h.insert("Ahmed", 102, 92);
    h.insert("Sara", 103, 78);
    h.insert("Ayesha", 104, 96);
    h.insert("Usman", 105, 88);
    h.insert("Zain", 106, 90);

    cout << "\n===== ORIGINAL MAX HEAP =====";
    h.display();
    h.deleteHighest();

    cout << "\n===== UPDATED MAX HEAP =====";
    h.display();

    return 0;
}
