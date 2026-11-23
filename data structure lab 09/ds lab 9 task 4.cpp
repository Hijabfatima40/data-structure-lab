
#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Medicine {
    string name;
    int medicineID;
    int expiryDate;
    Medicine* left;
    Medicine* right;

    Medicine(string n, int id, int date) {
        name = n;
        medicineID = id;
        expiryDate = date;
        left = right = NULL;
    }
};

class MinHeap {
private:
    Medicine* heap[100];
    int size;

    void swapMedicines(int i, int j) {
        Medicine* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[index]->expiryDate <
                heap[parent]->expiryDate) {
                swapMedicines(index, parent);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size &&
                heap[left]->expiryDate <
                heap[smallest]->expiryDate) {
                smallest = left;
            }

            if (right < size &&
                heap[right]->expiryDate <
                heap[smallest]->expiryDate) {
                smallest = right;
            }

            if (smallest != index) {
                swapMedicines(index, smallest);
                index = smallest;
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
    MinHeap() {
        size = 0;
    }

    void insert(string name, int id, int date) {
        if (size >= 100) {
            cout << "Heap is full!\n";
            return;
        }

        Medicine* newMedicine =
            new Medicine(name, id, date);

        heap[size] = newMedicine;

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

        cout << "\nMedicine List (Level Order):\n";

        queue<Medicine*> q;
        q.push(heap[0]);

        while (!q.empty()) {
            Medicine* current = q.front();
            q.pop();

            cout << "Medicine Name: " << current->name
                 << " | Medicine ID: " << current->medicineID
                 << " | Expiry Date: " << current->expiryDate
                 << endl;

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }
    }

    void nearestExpiry() {
        if (size == 0) {
            cout << "No medicines available!\n";
            return;
        }

        cout << "\nMedicine with Nearest Expiry Date:\n";

        cout << "Medicine Name: " << heap[0]->name
             << " | Medicine ID: " << heap[0]->medicineID
             << " | Expiry Date: " << heap[0]->expiryDate
             << endl;
    }

    void deleteNearestExpiry() {
        if (size == 0) {
            cout << "No medicines to delete!\n";
            return;
        }

        cout << "\nDeleted Medicine:\n";

        cout << "Medicine Name: " << heap[0]->name
             << " | Medicine ID: " << heap[0]->medicineID
             << " | Expiry Date: " << heap[0]->expiryDate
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

    ~MinHeap() {
        for (int i = 0; i < size; i++) {
            delete heap[i];
        }
    }
};

int main() {
    MinHeap medicines;

    medicines.insert("Panadol", 101, 20261215);
    medicines.insert("Brufen", 102, 20251120);
    medicines.insert("Augmentin", 103, 20271010);
    medicines.insert("Disprin", 104, 20250915);
    medicines.insert("Calpol", 105, 20260825);
    medicines.insert("VitaminC", 106, 20250310);

    cout << "\n===== ORIGINAL MIN HEAP =====";
    medicines.display();

    cout << "\n===== NEAREST EXPIRY MEDICINE =====";
    medicines.nearestExpiry();

    medicines.deleteNearestExpiry();

    cout << "\n===== UPDATED MIN HEAP =====";
    medicines.display();

    cout << "\n===== NEXT MEDICINE TO CHECK =====";
    medicines.nearestExpiry();

    return 0;
}

