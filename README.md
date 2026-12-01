// DSA Assignment 3 - University Laboratory Printer Queue (U = 2)
// Student: Sami Ur Rehman | Roll No: F24-0942
// No STL containers used - all data structures are written by hand.

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "Sami Ur Rehman";
const string ROLL_NUMBER  = "F24-0942";
const int RR = 42;
const int T  = RR / 10;          // 4
const int U  = RR % 10;          // 2
const int N  = 8 + (RR % 5);     // 10 records

// ---------------------------------------------------------------
// Banner (date and time come from the system clock)
// ---------------------------------------------------------------
void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char dateBuf[40], timeBuf[40];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", lt);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", lt);

    cout << "========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NUMBER << "\n";
    cout << "Date         : " << dateBuf << "\n";
    cout << "Time         : " << timeBuf << "\n";
    cout << "========================================================\n";
}

void header(const string& title) {
    cout << "\n--------------------------------------------------------\n";
    cout << title << "\n";
    cout << "--------------------------------------------------------\n";
}

// ---------------------------------------------------------------
// Record = one printing job in the lab
// ---------------------------------------------------------------
struct Record {
    string id;
    string name;
    string document;
    int pages;
    int priority;
};

const string NAMES[10] = {
    "Sami Ur Rehman", "Ali Khan", "Ayesha Noor", "Bilal Ahmed", "Hina Malik",
    "Usman Tariq", "Sana Iqbal", "Hamza Raza", "Zainab Fatima", "Daniyal Shah"
};
const string DOCS[10] = {
    "DSA Lab Report", "Math Assignment", "OOP Project Report", "Physics Notes", "Thesis Draft",
    "Resume", "Database Diagram", "English Essay", "Lab Manual", "Presentation Handout"
};
const int PAGES[10] = { 12, 6, 25, 8, 40, 2, 5, 4, 18, 10 };

int calcPriority(int k) {
    return ((k * (U + 2) + T) % 3) + 1;
}

// joins RR (two digits) with the two-digit sequence number
string makeID(int k) {
    string s = to_string(RR);
    if (k < 10) s += "0";
    s += to_string(k);
    return s;
}

Record makeRecord(int k) {            // k = 1 .. N
    Record r;
    r.id = makeID(k);
    r.name = NAMES[k - 1];
    r.document = DOCS[k - 1];
    r.pages = PAGES[k - 1];
    r.priority = calcPriority(k);
    return r;
}

Record makeVIP() {
    Record r;
    r.id = makeID(99);
    r.name = "Dr. Farooq Ahmed (Lab In-charge)";
    r.document = "Exam Paper";
    r.pages = 6;
    r.priority = 1;
    return r;
}

void printRecord(const Record& r) {
    cout << "[" << r.id << "] " << r.name << " | Doc: " << r.document
         << " | Pages: " << r.pages << " | Priority: " << r.priority << "\n";
}

string shortRec(const Record& r) {
    return "[" + r.id + " | " + r.name + " | P" + to_string(r.priority) + "]";
}

// ===============================================================
// PART 1: Queue using singly linked list
// ===============================================================
struct Node {
    Record data;
    Node* next;
};

class LinkedQueue {
    Node* head;
    Node* tail;
    int count;
public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedQueue() {
        Record tmp;
        while (!isEmpty()) dequeue(tmp);
    }
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void enqueue(const Record& r) {
        Node* n = new Node;
        n->data = r;
        n->next = nullptr;
        if (tail == nullptr) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }
    bool dequeue(Record& out) {
        if (isEmpty()) return false;
        Node* n = head;
        out = n->data;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete n;
        count--;
        return true;
    }
    bool front(Record& out) const {
        if (isEmpty()) return false;
        out = head->data;
        return true;
    }
    bool rear(Record& out) const {
        if (isEmpty()) return false;
        out = tail->data;
        return true;
    }
    void display() const {
        if (isEmpty()) { cout << "Queue is EMPTY\n"; return; }
        cout << "FRONT -> ";
        for (Node* p = head; p != nullptr; p = p->next)
            cout << shortRec(p->data) << " -> ";
        cout << "NULL  (REAR)\n";
    }
};

void part1() {
    header("PART 1: QUEUE USING SINGLY LINKED LIST (FIFO)");
    LinkedQueue q;

    cout << "\nOperation: enqueue all " << N << " records in original order\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        q.enqueue(r);
        cout << "  enqueue -> ";
        printRecord(r);
    }

    cout << "\nOperation: display complete queue (size = " << q.size() << ")\n";
    q.display();

    for (int i = 1; i <= 3; i++) {
        Record out, f, r;
        q.dequeue(out);
        cout << "\nOperation: dequeue #" << i << "\n  Removed : ";
        printRecord(out);
        if (q.front(f)) { cout << "  Front   : "; printRecord(f); }
        if (q.rear(r))  { cout << "  Rear    : "; printRecord(r); }
        cout << "  Size    : " << q.size() << "\n";
    }

    cout << "\nOperation: dequeue the remaining records until the queue is empty\n";
    while (!q.isEmpty()) {
        Record out;
        q.dequeue(out);
        cout << "  Removed " << out.id << " (" << out.name << ") | size now = " << q.size() << "\n";
    }
    cout << "  isEmpty() = " << (q.isEmpty() ? "true" : "false") << "\n";
    q.display();

    cout << "\nOperation: dequeue on an EMPTY queue\n";
    Record dummy;
    if (!q.dequeue(dummy))
        cout << "  Underflow! Queue is empty, nothing to dequeue.\n";
}

// ===============================================================
// PART 2: Priority queue using sorted singly linked list
// ===============================================================
class PriorityQueueList {
    Node* head;
    int count;
public:
    PriorityQueueList() : head(nullptr), count(0) {}
    ~PriorityQueueList() {
        Record tmp;
        while (head != nullptr) serve(tmp);
    }
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    // New node goes AFTER every node whose priority number is <= its own.
    // So equal priorities keep arrival order (earlier arrival stays ahead).
    void insert(const Record& r) {
        Node* n = new Node;
        n->data = r;
        n->next = nullptr;
        if (head == nullptr || r.priority < head->data.priority) {
            n->next = head;
            head = n;
        } else {
            Node* cur = head;
            while (cur->next != nullptr && cur->next->data.priority <= r.priority)
                cur = cur->next;
            n->next = cur->next;
            cur->next = n;
        }
        count++;
    }
    bool serve(Record& out) {
        if (head == nullptr) return false;
        Node* n = head;
        out = n->data;
        head = head->next;
        delete n;
        count--;
        return true;
    }
    void display() const {
        if (head == nullptr) { cout << "Priority queue is EMPTY\n"; return; }
        cout << "HEAD -> ";
        for (Node* p = head; p != nullptr; p = p->next)
            cout << shortRec(p->data) << " -> ";
        cout << "NULL\n";
    }
};

void part2() {
    header("PART 2: PRIORITY QUEUE USING SORTED LINKED LIST");
    PriorityQueueList pq;

    cout << "\nOperation: insert records one by one (display after every insertion)\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        pq.insert(r);
        cout << "\nInserted " << r.id << " (priority " << r.priority << ")\n  ";
        pq.display();
    }

    cout << "\nOperation: serve (remove) all records one at a time\n";
    string order[20];
    int n = 0;
    while (!pq.isEmpty()) {
        Record out;
        pq.serve(out);
        order[n++] = out.id + "(P" + to_string(out.priority) + ")";
        cout << "  Served #" << n << ": ";
        printRecord(out);
    }

    cout << "\nSERVING ORDER: ";
    for (int i = 0; i < n; i++) {
        cout << order[i];
        if (i < n - 1) cout << " -> ";
    }
    cout << "\n";
}

// ===============================================================
// PART 3: Deque using doubly linked list
// ===============================================================
struct DNode {
    Record data;
    DNode* prev;
    DNode* next;
};

class Deque {
    DNode* head;
    DNode* tail;
    int count;
public:
    Deque() : head(nullptr), tail(nullptr), count(0) {}
    ~Deque() {
        Record tmp;
        while (!isEmpty()) deleteFront(tmp);
    }
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void insertFront(const Record& r) {
        DNode* n = new DNode;
        n->data = r;
        n->prev = nullptr;
        n->next = head;
        if (head != nullptr) head->prev = n;
        else tail = n;
        head = n;
        count++;
    }
    void insertRear(const Record& r) {
        DNode* n = new DNode;
        n->data = r;
        n->next = nullptr;
        n->prev = tail;
        if (tail != nullptr) tail->next = n;
        else head = n;
        tail = n;
        count++;
    }
    bool deleteFront(Record& out) {
        if (isEmpty()) return false;
        DNode* n = head;
        out = n->data;
        head = head->next;
        if (head != nullptr) head->prev = nullptr;
        else tail = nullptr;
        delete n;
        count--;
        return true;
    }
    bool deleteRear(Record& out) {
        if (isEmpty()) return false;
        DNode* n = tail;
        out = n->data;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete n;
        count--;
        return true;
    }
    void display() const {
        if (isEmpty()) { cout << "  Deque is EMPTY\n"; return; }
        cout << "  FRONT <-> ";
        for (DNode* p = head; p != nullptr; p = p->next)
            cout << "[" << p->data.id << "] <-> ";
        cout << "REAR   (size = " << count << ")\n";
    }
};

void part3() {
    header("PART 3: DEQUE USING DOUBLY LINKED LIST");
    Deque d;

    cout << "\nOperation: insertRear() for all " << N << " original records\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        d.insertRear(r);
        cout << " insertRear(" << r.id << ")\n";
        d.display();
    }

    Record vip = makeVIP();
    cout << "\nOperation: insertFront() VIP record\n  VIP: ";
    printRecord(vip);
    d.insertFront(vip);
    d.display();

    Record out;
    cout << "\nOperation: deleteRear() - remove most recently arrived original record\n";
    d.deleteRear(out);
    cout << "  Removed: ";
    printRecord(out);
    d.display();

    cout << "\nOperation: deleteFront() - remove the VIP after it is served\n";
    d.deleteFront(out);
    cout << "  Removed: ";
    printRecord(out);
    d.display();

    cout << "\nOperation: insertFront() the record removed from rear earlier\n";
    Record again = makeRecord(N);
    d.insertFront(again);
    cout << " insertFront(" << again.id << ")\n";
    d.display();

    cout << "\nOperation: deleteRear() once more\n";
    d.deleteRear(out);
    cout << "  Removed: ";
    printRecord(out);
    d.display();
}

// ===============================================================
// PART 4: Linear search and binary search
// ===============================================================
int idValue(const Record& r) { return stoi(r.id); }

int linearSearch(const Record arr[], int n, const string& key, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == key) return i;
    }
    return -1;
}

// insertion sort written by hand (ascending record ID)
void sortByID(Record arr[], int n) {
    for (int i = 1; i < n; i++) {
        Record key = arr[i];
        int j = i - 1;
        while (j >= 0 && idValue(arr[j]) > idValue(key)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int binarySearch(const Record arr[], int n, const string& key, int& comparisons) {
    int low = 0, high = n - 1;
    int target = stoi(key);
    comparisons = 0;
    int step = 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;     // one comparison of target with arr[mid] per iteration
        cout << "   Iteration " << step++ << ": low = " << low << ", mid = " << mid
             << ", high = " << high << "  (arr[mid] = " << arr[mid].id << ")\n";
        int v = idValue(arr[mid]);
        if (v == target) return mid;
        else if (v < target) low = mid + 1;
        else high = mid - 1;
    }
    cout << "   low (" << low << ") > high (" << high << ") -> stop\n";
    return -1;
}

void part4() {
    header("PART 4: LINEAR SEARCH AND BINARY SEARCH");
    Record arr[20];
    for (int k = 1; k <= N; k++) arr[k - 1] = makeRecord(k);

    string existingID = makeID((RR % N) + 1);
    string missingID  = to_string(RR) + "00";
    cout << "Existing SearchID = " << existingID << " | MissingID = " << missingID << "\n";

    cout << "\nA. LINEAR SEARCH (unsorted array, original order)\n";
    int c;
    int idx = linearSearch(arr, N, existingID, c);
    cout << " Search " << existingID << ": " << (idx >= 0 ? "FOUND at index " + to_string(idx) : string("NOT FOUND"))
         << " | comparisons = " << c << "\n";
    idx = linearSearch(arr, N, missingID, c);
    cout << " Search " << missingID << ": " << (idx >= 0 ? "FOUND at index " + to_string(idx) : string("NOT FOUND"))
         << " | comparisons = " << c << "\n";

    cout << "\nB. BINARY SEARCH (array sorted by ID)\n";
    sortByID(arr, N);
    cout << " Sorted IDs: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n";

    cout << "\n Search " << existingID << ":\n";
    idx = binarySearch(arr, N, existingID, c);
    cout << " Result: " << (idx >= 0 ? "FOUND at index " + to_string(idx) : string("NOT FOUND"))
         << " | comparisons = " << c << "\n";

    cout << "\n Search " << missingID << ":\n";
    idx = binarySearch(arr, N, missingID, c);
    cout << " Result: " << (idx >= 0 ? "FOUND at index " + to_string(idx) : string("NOT FOUND"))
         << " | comparisons = " << c << "\n";
}

// ===============================================================
// MENU
// ===============================================================
int main() {
    printBanner();
    cout << "System: University Laboratory Printer Queue (U = " << U << ")\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << ", N = " << N << "\n";

    int choice = -1;
    while (choice != 0) {
        cout << "\n================= MENU =================\n";
        cout << "1. Part 1 - Queue (linked list)\n";
        cout << "2. Part 2 - Priority Queue (sorted linked list)\n";
        cout << "3. Part 3 - Deque\n";
        cout << "4. Part 4 - Linear and Binary Search\n";
        cout << "5. Run all parts\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: part1(); break;
            case 2: part2(); break;
            case 3: part3(); break;
            case 4: part4(); break;
            case 5: part1(); part2(); part3(); part4(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    }
    return 0;
}
