
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ==========================================
// DATA STRUCTURES AND ALGORITHMS
// ASSIGNMENT 3
// Hospital OPD Token System
// ==========================================

const string STUDENT_NAME = "Muhammad Touqeer";
const string ROLL_NUMBER = "F24-0640";

const int RR = 40;
const int T = 4;
const int U = 0;
const int N = 8;

const int VIP_ID = 4099;
const int EXISTING_ID = 4001;
const int MISSING_ID = 4000;

// Patient Record
struct Patient {
    int id;
    string name;
    string problem;
    int priority;
};

Patient patients[N] = {
    {4001, "Muhammad Touqeer", "Fever", 1},
    {4002, "Ali Khan", "Headache", 3},
    {4003, "Ahmed Shah", "Flu", 2},
    {4004, "Usman Ali", "Cough", 1},
    {4005, "Bilal Ahmad", "Stomach Pain", 3},
    {4006, "Hamza Khan", "Blood Pressure", 2},
    {4007, "Hassan Ali", "Back Pain", 1},
    {4008, "Saad Ahmed", "General Checkup", 3}
};

// Display Patient
void displayPatient(Patient p) {
    cout << "ID: " << p.id
         << " | Name: " << p.name
         << " | Problem: " << p.problem
         << " | Priority: " << p.priority << endl;
}

// Display Banner
void displayBanner() {
    time_t now = time(0);
    tm *localTime = localtime(&now);

    char dateTime[80];
    strftime(dateTime, sizeof(dateTime),
             "%Y-%m-%d %H:%M:%S", localTime);

    cout << "============================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                 ASSIGNMENT 3\n";
    cout << "============================================\n";
    cout << "Student Name: " << STUDENT_NAME << endl;
    cout << "Roll Number: " << ROLL_NUMBER << endl;
    cout << "Date and Time: " << dateTime << endl;
    cout << "============================================\n";

    cout << "\nPersonalized Parameters\n";
    cout << "RR = " << RR << " T = " << T
         << " U = " << U << endl;
    cout << "Total Records = " << N << endl;

    cout << "\nGenerated Hospital Records:\n";
    for (int i = 0; i < N; i++) {
        displayPatient(patients[i]);
    }
}

// ==========================================
// PART 1: QUEUE USING SINGLY LINKED LIST
// ==========================================

struct QueueNode {
    Patient data;
    QueueNode* next;

    QueueNode(Patient p) {
        data = p;
        next = NULL;
    }
};

class PatientQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    PatientQueue() {
        frontNode = NULL;
        rearNode = NULL;
        count = 0;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void enqueue(Patient p) {
        QueueNode* node = new QueueNode(p);

        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            rearNode = node;
        }

        count++;
    }

    bool dequeue() {
        if (isEmpty()) {
            cout << "Queue is Empty!\n";
            return false;
        }

        QueueNode* temp = frontNode;

        cout << "Dequeued Patient: ";
        displayPatient(temp->data);

        frontNode = frontNode->next;

        if (frontNode == NULL) {
            rearNode = NULL;
        }

        delete temp;
        count--;

        return true;
    }

    void showFront() {
        if (isEmpty()) {
            cout << "Queue is Empty!\n";
        } else {
            cout << "Front Patient: ";
            displayPatient(frontNode->data);
        }
    }

    void showStatus() {
        if (isEmpty()) {
            cout << "Front: NULL | Rear: NULL | Size: 0\n";
        } else {
            cout << "Front: " << frontNode->data.id
                 << " | Rear: " << rearNode->data.id
                 << " | Size: " << count << endl;
        }
    }

    void display() {
        cout << "\nPatient Queue (FIFO):\n";

        if (isEmpty()) {
            cout << "Queue is Empty!\n";
            return;
        }

        QueueNode* temp = frontNode;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    ~PatientQueue() {
        while (!isEmpty()) {
            QueueNode* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

void runQueue() {
    cout << "\n========== PART 1: QUEUE ==========\n";

    PatientQueue q;

    for (int i = 0; i < N; i++) {
        q.enqueue(patients[i]);
    }

    q.display();

    cout << "\nServing First Three Patients:\n";

    for (int i = 0; i < 3; i++) {
        q.dequeue();
        q.showFront();
        q.showStatus();
        cout << "--------------------------\n";
    }

    cout << "\nRemaining Queue:\n";
    q.display();

    cout << "\nRemoving Remaining Patients:\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    cout << "\nDemonstrating Empty Queue:\n";
    q.dequeue();
    q.showFront();
    q.showStatus();
}

// ==========================================
// PART 2: PRIORITY QUEUE
// SORTED SINGLY LINKED LIST
// ==========================================

struct PriorityNode {
    Patient data;
    PriorityNode* next;

    PriorityNode(Patient p) {
        data = p;
        next = NULL;
    }
};

class PriorityQueue {
private:
    PriorityNode* head;

public:
    PriorityQueue() {
        head = NULL;
    }

    bool isEmpty() {
        return head == NULL;
    }

    void insert(Patient p) {
        PriorityNode* node = new PriorityNode(p);

        // Stable FIFO for equal priorities
        if (head == NULL || p.priority < head->data.priority) {
            node->next = head;
            head = node;
        } else {
            PriorityNode* temp = head;

            while (temp->next != NULL &&
                   temp->next->data.priority <= p.priority) {
                temp = temp->next;
            }

            node->next = temp->next;
            temp->next = node;
        }
    }

    void display() {
        cout << "\nPriority Queue:\n";

        if (isEmpty()) {
            cout << "Priority Queue is Empty!\n";
            return;
        }

        PriorityNode* temp = head;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    bool servePatient() {
        if (isEmpty()) {
            cout << "Priority Queue is Empty!\n";
            return false;
        }

        PriorityNode* temp = head;

        cout << "Serving Patient: ";
        displayPatient(temp->data);

        head = head->next;
        delete temp;

        return true;
    }

    ~PriorityQueue() {
        while (head != NULL) {
            PriorityNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

void runPriorityQueue() {
    cout << "\n========== PART 2: PRIORITY QUEUE ==========\n";

    PriorityQueue pq;

    cout << "\nInserting Patients One by One:\n";

    for (int i = 0; i < N; i++) {
        pq.insert(patients[i]);

        cout << "\nAfter Inserting ID "
             << patients[i].id << ":";
        pq.display();
    }

    cout << "\nFinal Priority Queue:\n";
    pq.display();

    cout << "\nPatient Serving Order:\n";

    while (!pq.isEmpty()) {
        pq.servePatient();
    }
}

// ==========================================
// PART 3: DEQUE
// USING DOUBLY LINKED LIST
// ==========================================

struct DequeNode {
    Patient data;
    DequeNode* prev;
    DequeNode* next;

    DequeNode(Patient p) {
        data = p;
        prev = NULL;
        next = NULL;
    }
};

class PatientDeque {
private:
    DequeNode* frontNode;
    DequeNode* rearNode;

public:
    PatientDeque() {
        frontNode = NULL;
        rearNode = NULL;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void insertFront(Patient p) {
        DequeNode* node = new DequeNode(p);

        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            node->next = frontNode;
            frontNode->prev = node;
            frontNode = node;
        }
    }

    void insertRear(Patient p) {
        DequeNode* node = new DequeNode(p);

        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            node->prev = rearNode;
            rearNode = node;
        }
    }

    bool deleteFront() {
        if (isEmpty()) {
            cout << "Deque is Empty!\n";
            return false;
        }

        DequeNode* temp = frontNode;

        cout << "Deleted Front: ";
        displayPatient(temp->data);

        if (frontNode == rearNode) {
            frontNode = rearNode = NULL;
        } else {
            frontNode = frontNode->next;
            frontNode->prev = NULL;
        }

        delete temp;
        return true;
    }

    bool deleteRear() {
        if (isEmpty()) {
            cout << "Deque is Empty!\n";
            return false;
        }

        DequeNode* temp = rearNode;

        cout << "Deleted Rear: ";
        displayPatient(temp->data);

        if (frontNode == rearNode) {
            frontNode = rearNode = NULL;
        } else {
            rearNode = rearNode->prev;
            rearNode->next = NULL;
        }

        delete temp;
        return true;
    }

    void display() {
        cout << "\nDeque:\n";

        if (isEmpty()) {
            cout << "Deque is Empty!\n";
            return;
        }

        DequeNode* temp = frontNode;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    ~PatientDeque() {
        while (frontNode != NULL) {
            DequeNode* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

void runDeque() {
    cout << "\n========== PART 3: DEQUE ==========\n";

    PatientDeque dq;

    cout << "\nInserting Original Records at Rear:\n";

    for (int i = 0; i < N; i++) {
        dq.insertRear(patients[i]);
        cout << "\nAfter Inserting ID " << patients[i].id;
        dq.display();
    }

    Patient vip = {
        VIP_ID, "VIP Patient", "Emergency", 1
    };

    cout << "\nInserting VIP at Front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nRemoving Most Recent Original Record:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating Deletion from Front:\n";
    dq.deleteFront();
    dq.display();

    Patient newPatient = {
        4100, "New Patient", "Medical Checkup", 2
    };

    cout << "\nDemonstrating Insertion at Rear:\n";
    dq.insertRear(newPatient);
    dq.display();

    cout << "\nDemonstrating Deletion from Rear:\n";
    dq.deleteRear();
    dq.display();
}

// ==========================================
// PART 4: LINEAR SEARCH AND BINARY SEARCH
// ==========================================

void linearSearch(Patient arr[], int size, int key) {
    int comparisons = 0;
    bool found = false;

    cout << "\nLinear Search: " << key << endl;

    for (int i = 0; i < size; i++) {
        comparisons++;

        if (arr[i].id == key) {
            cout << "Record Found!\n";
            displayPatient(arr[i]);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;
}

// Bubble Sort
void bubbleSort(Patient arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                Patient temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Binary Search
void binarySearch(Patient arr[], int size, int key) {
    int low = 0;
    int high = size - 1;
    int comparisons = 0;
    bool found = false;

    cout << "\nBinary Search: " << key << endl;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        cout << "Low: " << low
             << " Mid: " << mid
             << " High: " << high << endl;

        comparisons++;

        if (arr[mid].id == key) {
            cout << "Record Found!\n";
            displayPatient(arr[mid]);
            found = true;
            break;
        } else if (arr[mid].id < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (!found) {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;
}

void runSearching() {
    cout << "\n========== PART 4: SEARCHING ==========\n";

    Patient arr[N];

    for (int i = 0; i < N; i++) {
        arr[i] = patients[i];
    }

    cout << "\nOriginal Array:\n";

    for (int i = 0; i < N; i++) {
        displayPatient(arr[i]);
    }

    cout << "\n--- LINEAR SEARCH ---\n";

    linearSearch(arr, N, EXISTING_ID);
    linearSearch(arr, N, MISSING_ID);

    cout << "\nSorting Array for Binary Search...\n";

    bubbleSort(arr, N);

    cout << "\nSorted Array:\n";

    for (int i = 0; i < N; i++) {
        displayPatient(arr[i]);
    }

    cout << "\n--- BINARY SEARCH ---\n";

    binarySearch(arr, N, EXISTING_ID);
    binarySearch(arr, N, MISSING_ID);
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {
    displayBanner();

    runQueue();

    runPriorityQueue();

    runDeque();

    runSearching();

    cout << "\n============================================\n";
    cout << "       ASSIGNMENT 3 COMPLETED\n";
    cout << "       Hospital OPD Token System\n";
    cout << "============================================\n";

    return 0;
}
