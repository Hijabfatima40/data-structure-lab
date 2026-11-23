#include <iostream>
#include <string>
using namespace std;


struct Order {
    int orderID;
    string customerName;
    float orderAmount;
    Order* left;
    Order* right;

    Order(int id, string name, float amount) {
        orderID = id;
        customerName = name;
        orderAmount = amount;
        left = right = NULL;
    }
};

class MaxHeap {
private:
    Order* heap[100];
    float deletedAmounts[100];
    int size;
    int deletedCount;

    void swapOrders(int i, int j) {
        Order* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[index]->orderAmount >
                heap[parent]->orderAmount) {

                swapOrders(index, parent);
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
                heap[left]->orderAmount >
                heap[largest]->orderAmount) {

                largest = left;
            }

            if (right < size &&
                heap[right]->orderAmount >
                heap[largest]->orderAmount) {

                largest = right;
            }

            if (largest != index) {
                swapOrders(index, largest);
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
        deletedCount = 0;
    }
    void insert(int id, string name, float amount) {
        if (size >= 100) {
            cout << "Heap is full!\n";
            return;
        }

        Order* newOrder = new Order(id, name, amount);

        heap[size] = newOrder;

        heapifyUp(size);
        size++;

        updatePointers();

        cout << "Order " << id
             << " inserted successfully.\n";
    }

    void display() {
        if (size == 0) {
            cout << "No orders available!\n";
            return;
        }

        cout << "\nOrders in Max Heap:\n";

        for (int i = 0; i < size; i++) {
            cout << "Order ID: " << heap[i]->orderID
                 << " | Customer: " << heap[i]->customerName
                 << " | Amount: " << heap[i]->orderAmount
                 << endl;
        }
    }

    void deleteRoot() {
        if (size == 0)
            return;

        deletedAmounts[deletedCount] =
            heap[0]->orderAmount;

        deletedCount++;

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
    void heapSort() {
        while (size > 0) {
            deleteRoot();
        }
    }
    void displaySortedAmounts() {
        cout << "\nOrders Sorted in Ascending Order:\n";

        for (int i = deletedCount - 1; i >= 0; i--) {
            cout << deletedAmounts[i] << " ";
        }

        cout << endl;
    }
    ~MaxHeap() {
        for (int i = 0; i < size; i++) {
            delete heap[i];
        }
    }
};

int main() {
    MaxHeap orders;
    orders.insert(101, "Ali", 5000);
    orders.insert(102, "Ahmed", 8500);
    orders.insert(103, "Sara", 3000);
    orders.insert(104, "Ayesha", 12000);
    orders.insert(105, "Usman", 7000);
    orders.insert(106, "Zain", 9500);
    cout << "\n===== ORIGINAL MAX HEAP =====";
    orders.display();

    cout << "\n===== APPLYING HEAP SORT =====\n";

    orders.heapSort();

    orders.displaySortedAmounts();

    return 0;
}
