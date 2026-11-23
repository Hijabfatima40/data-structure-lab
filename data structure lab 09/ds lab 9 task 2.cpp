#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Patient {
    string name;
    int patientID;
    int priority;
    Patient* left;
    Patient* right;

    Patient(string n, int id, int p) {
        name = n;
        patientID = id;
        priority = p;
        left = right = NULL;
    }
};

class MaxHeap {
private:
    Patient* heap[100];
    int size;

    void swapPatients(int i, int j) {
        Patient* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[index]->priority >
                heap[parent]->priority) {

                swapPatients(index, parent);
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
                heap[left]->priority >
                heap[largest]->priority) {

                largest = left;
            }

            if (right < size &&
                heap[right]->priority >
                heap[largest]->priority) {

                largest = right;
            }

            if (largest != index) {
                swapPatients(index, largest);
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

            heap[i]->left =
                (left < size) ? heap[left] : NULL;

            heap[i]->right =
                (right < size) ? heap[right] : NULL;
        }
    }

public:
    MaxHeap() {
        size = 0;
    }
    void insert(string name, int id, int priority) {
        if (size >= 100) {
            cout << "Heap is full!\n";
            return;
        }

        Patient* newPatient =
            new Patient(name, id, priority);

        heap[size] = newPatient;

        heapifyUp(size);
        size++;

        updatePointers();

        cout << name << " inserted successfully.\n";
    }
    void display() {
        if (size == 0) {
            cout << "No patients in the heap!\n";
            return;
        }

        cout << "\nPatient List (Level Order):\n";

        queue<Patient*> q;
        q.push(heap[0]);

        while (!q.empty()) {
            Patient* current = q.front();
            q.pop();

            cout << "Name: " << current->name
                 << " | Patient ID: " << current->patientID
                 << " | Priority: " << current->priority
                 << endl;

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }
    }
    void highestPriority() {
	
        if (size == 0) {
            cout << "No patients available!\n";
            return;
        }

        cout << "\nPatient with Highest Priority:\n";

        cout << "Name: " << heap[0]->name
             << " | Patient ID: " << heap[0]->patientID
             << " | Priority: " << heap[0]->priority
             << endl;
    }
    void deletePatient() {
        if (size == 0) {
            cout << "No patients to treat!\n";
            return;
        }

        cout << "\nPatient Treated and Removed:\n";

        cout << "Name: " << heap[0]->name
             << " | Patient ID: " << heap[0]->patientID
             << " | Priority: " << heap[0]->priority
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
    MaxHeap hospital;
    hospital.insert("Ali", 101, 4);
    hospital.insert("Ahmed", 102, 8);
    hospital.insert("Sara", 103, 3);
    hospital.insert("Ayesha", 104, 10);
    hospital.insert("Usman", 105, 6);
    hospital.insert("Zain", 106, 9);
    cout << "\n===== HOSPITAL PATIENT LIST =====";
    hospital.display();

    cout << "\n===== NEXT PATIENT FOR TREATMENT =====";
    hospital.highestPriority();

    hospital.deletePatient();

    cout << "\n===== UPDATED PATIENT LIST =====";
    hospital.display();

    cout << "\n===== NEXT PATIENT FOR TREATMENT =====";
    hospital.highestPriority();

    return 0;
}
