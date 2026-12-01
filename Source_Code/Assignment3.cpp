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

// ===============================================================
// LOOK AND FEEL HELPERS (plain ASCII, prints nicely on paper)
// ===============================================================
const int BW = 62;               // inner width of the boxes

string rep(char c, int n) {
    string s;
    for (int i = 0; i < n; i++) s += c;
    return s;
}
string fit(const string& s, int w) {             // pad on the right / cut if too long
    if ((int)s.size() >= w) return s.substr(0, w);
    return s + rep(' ', w - (int)s.size());
}
string middle(const string& s, int w) {          // centre text
    if ((int)s.size() >= w) return s.substr(0, w);
    int left = (w - (int)s.size()) / 2;
    return rep(' ', left) + s + rep(' ', w - (int)s.size() - left);
}
void boxEdge(char c) { cout << "+" << rep(c, BW) << "+\n"; }
void boxText(const string& s) { cout << "|  " << fit(s, BW - 2) << "|\n"; }
void boxCenter(const string& s) { cout << "|" << middle(s, BW) << "|\n"; }

void title(const string& t) {
    cout << "\n";
    boxEdge('=');
    boxCenter(t);
    boxEdge('=');
}
void step(const string& t)  { cout << "\n  >> " << t << "\n"; }
void good(const string& t)  { cout << "  [+] " << t << "\n"; }
void gone(const string& t)  { cout << "  [-] " << t << "\n"; }
void note(const string& t)  { cout << "  [i] " << t << "\n"; }
void warn(const string& t)  { cout << "  [!] " << t << "\n"; }

void waitEnter() {
    string tmp;
    cout << "\n  Press ENTER to continue... ";
    getline(cin, tmp);
}

// two-column mini table:  | Key     | Value        |
void kvEdge() { cout << "  +" << rep('-', 10) << "+" << rep('-', 44) << "+\n"; }
void kvRow(const string& k, const string& v) {
    cout << "  | " << fit(k, 8) << " | " << fit(v, 42) << " |\n";
}

// ---------------------------------------------------------------
// Banner (date and time come from the system clock)
// ---------------------------------------------------------------
void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char dateBuf[40], timeBuf[40];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", lt);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", lt);

    cout << "\n";
    boxEdge('=');
    boxCenter("DATA STRUCTURES AND ALGORITHMS");
    boxCenter("ASSIGNMENT 3");
    boxEdge('-');
    boxText(string("Student Name : ") + STUDENT_NAME);
    boxText(string("Roll Number  : ") + ROLL_NUMBER);
    boxText(string("Date         : ") + dateBuf);
    boxText(string("Time         : ") + timeBuf);
    boxEdge('=');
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
    r.name = "Dr. Farooq Ahmed (VIP)";
    r.document = "Exam Paper";
    r.pages = 6;
    r.priority = 1;
    return r;
}

// one line description of a record
string describe(const Record& r) {
    return r.id + "  " + r.name + "  (" + r.document + ", " + to_string(r.pages) + " pg, P" + to_string(r.priority) + ")";
}
string chainNode(const Record& r) {
    return "[" + r.id + "|P" + to_string(r.priority) + "]";
}

// record table
void recLine() {
    cout << "  +" << rep('-', 6) << "+" << rep('-', 24) << "+" << rep('-', 22)
         << "+" << rep('-', 7) << "+" << rep('-', 5) << "+\n";
}
void recHeader() {
    recLine();
    cout << "  | " << fit("ID", 4) << " | " << fit("Name", 22) << " | " << fit("Document", 20)
         << " | " << fit("Pages", 5) << " | " << fit("Pri", 3) << " |\n";
    recLine();
}
void recRow(const Record& r, const string& tag) {
    cout << "  | " << fit(r.id, 4) << " | " << fit(r.name, 22) << " | " << fit(r.document, 20)
         << " | " << fit(to_string(r.pages), 5) << " | " << fit("P" + to_string(r.priority), 3) << " |";
    if (tag != "") cout << "  <-- " << tag;
    cout << "\n";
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
        if (isEmpty()) { warn("Queue is EMPTY"); return; }
        recHeader();
        for (Node* p = head; p != nullptr; p = p->next) {
            string tag = "";
            if (p == head) tag = "FRONT";
            if (p == tail) tag = (tag == "" ? "REAR" : "FRONT & REAR");
            recRow(p->data, tag);
        }
        recLine();
        note("Queue size = " + to_string(count));
    }
};

void showFrontRearSize(const LinkedQueue& q) {
    Record f, r;
    kvEdge();
    if (q.front(f)) kvRow("Front", f.id + "  " + f.name);
    else kvRow("Front", "(none)");
    if (q.rear(r)) kvRow("Rear", r.id + "  " + r.name);
    else kvRow("Rear", "(none)");
    kvRow("Size", to_string(q.size()));
    kvEdge();
}

void part1() {
    title("PART 1  |  QUEUE USING SINGLY LINKED LIST  (FIFO)");
    LinkedQueue q;

    step("Step 1: enqueue() all " + to_string(N) + " records in original order");
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        q.enqueue(r);
        good("enqueue  " + describe(r));
    }

    step("Step 2: display() the complete queue");
    q.display();

    for (int i = 1; i <= 3; i++) {
        Record out;
        q.dequeue(out);
        step("Step " + to_string(2 + i) + ": dequeue() number " + to_string(i));
        gone("Removed  " + describe(out));
        showFrontRearSize(q);
    }

    step("Step 6: keep dequeuing until the queue becomes empty");
    while (!q.isEmpty()) {
        Record out;
        q.dequeue(out);
        gone("Removed  " + out.id + "  " + out.name + "   (size now " + to_string(q.size()) + ")");
    }
    note(string("isEmpty() = ") + (q.isEmpty() ? "true" : "false"));
    q.display();

    step("Step 7: dequeue() on an EMPTY queue");
    Record dummy;
    if (!q.dequeue(dummy))
        warn("UNDERFLOW! The queue is empty, so nothing can be removed.");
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
        if (head == nullptr) { warn("Priority queue is EMPTY"); return; }
        cout << "      HEAD -> ";
        int i = 0;
        for (Node* p = head; p != nullptr; p = p->next) {
            cout << chainNode(p->data) << " -> ";
            i++;
            if (i % 5 == 0 && p->next != nullptr) cout << "\n             ";
        }
        cout << "NULL\n";
    }
};

void part2() {
    title("PART 2  |  PRIORITY QUEUE USING SORTED LINKED LIST");
    note("Priority 1 = Highest, 2 = Medium, 3 = Normal.  Node format: [ID|Priority]");
    note("Rule: a new record goes AFTER all records with priority <= its own,");
    note("so records with equal priority are served in arrival order.");
    PriorityQueueList pq;

    step("Step 1: insert() the records one by one");
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        pq.insert(r);
        cout << "\n  [+] Inserted " << r.id << "  (priority " << r.priority << ")   size = " << pq.size() << "\n";
        pq.display();
    }

    step("Step 2: serve (remove) all records one at a time");
    Record order[20];
    int n = 0;
    while (!pq.isEmpty()) {
        Record out;
        pq.serve(out);
        order[n++] = out;
        gone("Served #" + to_string(n) + "  " + describe(out));
    }

    step("Step 3: final SERVING ORDER");
    cout << "  +-------+--------+------------------------+----------+\n";
    cout << "  | Order | ID     | Name                   | Priority |\n";
    cout << "  +-------+--------+------------------------+----------+\n";
    for (int i = 0; i < n; i++) {
        cout << "  | " << fit(to_string(i + 1), 5) << " | " << fit(order[i].id, 6) << " | "
             << fit(order[i].name, 22) << " | " << fit("P" + to_string(order[i].priority), 8) << " |\n";
    }
    cout << "  +-------+--------+------------------------+----------+\n";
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
        if (isEmpty()) { warn("Deque is EMPTY"); return; }
        cout << "      FRONT <-> ";
        int i = 0;
        for (DNode* p = head; p != nullptr; p = p->next) {
            cout << "[" << p->data.id << "] <-> ";
            i++;
            if (i % 5 == 0 && p->next != nullptr) cout << "\n                ";
        }
        cout << "REAR      (size = " << count << ")\n";
    }
};

void part3() {
    title("PART 3  |  DEQUE USING DOUBLY LINKED LIST");
    Deque d;

    step("Step 1: insertRear() all " + to_string(N) + " original records");
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        d.insertRear(r);
        good("insertRear(" + r.id + ")");
        d.display();
    }

    Record vip = makeVIP();
    step("Step 2: insertFront() the VIP record");
    good("insertFront(" + vip.id + ")   " + vip.name);
    d.insertFront(vip);
    d.display();

    Record out;
    step("Step 3: deleteRear()  (most recently arrived original record)");
    d.deleteRear(out);
    gone("Removed from REAR  " + describe(out));
    d.display();

    step("Step 4: deleteFront()  (VIP has been served)");
    d.deleteFront(out);
    gone("Removed from FRONT  " + describe(out));
    d.display();

    step("Step 5: insertFront() the record removed from the rear earlier");
    Record again = makeRecord(N);
    d.insertFront(again);
    good("insertFront(" + again.id + ")");
    d.display();

    step("Step 6: deleteRear() once more");
    d.deleteRear(out);
    gone("Removed from REAR  " + describe(out));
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
    int stepNo = 1;
    cout << "  +------+------+------+------+----------+--------------+\n";
    cout << "  | Iter | low  | mid  | high | arr[mid] | Decision     |\n";
    cout << "  +------+------+------+------+----------+--------------+\n";
    int result = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;     // one comparison of target with arr[mid] per iteration
        int v = idValue(arr[mid]);
        string decision;
        if (v == target) decision = "FOUND";
        else if (v < target) decision = "go RIGHT";
        else decision = "go LEFT";
        cout << "  | " << fit(to_string(stepNo++), 4) << " | " << fit(to_string(low), 4) << " | "
             << fit(to_string(mid), 4) << " | " << fit(to_string(high), 4) << " | "
             << fit(arr[mid].id, 8) << " | " << fit(decision, 12) << " |\n";
        if (v == target) { result = mid; break; }
        else if (v < target) low = mid + 1;
        else high = mid - 1;
    }
    cout << "  +------+------+------+------+----------+--------------+\n";
    if (result == -1)
        note("Stopped because low (" + to_string(low) + ") > high (" + to_string(high) + ")");
    return result;
}

void part4() {
    title("PART 4  |  LINEAR SEARCH AND BINARY SEARCH");
    Record arr[20];
    for (int k = 1; k <= N; k++) arr[k - 1] = makeRecord(k);

    string existingID = makeID((RR % N) + 1);
    string missingID  = to_string(RR) + "00";
    cout << "\n";
    kvEdge();
    kvRow("Existing", existingID + "   (" + to_string(RR) + " + ((" + to_string(RR) + " mod " + to_string(N) + ") + 1))");
    kvRow("Missing", missingID + "   (" + to_string(RR) + " followed by 00)");
    kvEdge();

    step("A. LINEAR SEARCH  (unsorted array, original order)");
    int c1, c2;
    int i1 = linearSearch(arr, N, existingID, c1);
    int i2 = linearSearch(arr, N, missingID, c2);
    cout << "  +-----------+----------+--------------+-------------+\n";
    cout << "  | Search ID | Case     | Result       | Comparisons |\n";
    cout << "  +-----------+----------+--------------+-------------+\n";
    cout << "  | " << fit(existingID, 9) << " | " << fit("Existing", 8) << " | "
         << fit(i1 >= 0 ? "FOUND @ " + to_string(i1) : string("NOT FOUND"), 12) << " | "
         << fit(to_string(c1), 11) << " |\n";
    cout << "  | " << fit(missingID, 9) << " | " << fit("Missing", 8) << " | "
         << fit(i2 >= 0 ? "FOUND @ " + to_string(i2) : string("NOT FOUND"), 12) << " | "
         << fit(to_string(c2), 11) << " |\n";
    cout << "  +-----------+----------+--------------+-------------+\n";

    step("B. BINARY SEARCH  (array sorted by record ID)");
    sortByID(arr, N);
    cout << "  Sorted IDs: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n";

    cout << "\n  Searching for " << existingID << " (existing):\n";
    int idx = binarySearch(arr, N, existingID, c1);
    if (idx >= 0) good("FOUND at index " + to_string(idx) + "   |   comparisons = " + to_string(c1));
    else warn("NOT FOUND   |   comparisons = " + to_string(c1));

    cout << "\n  Searching for " << missingID << " (missing):\n";
    idx = binarySearch(arr, N, missingID, c2);
    if (idx >= 0) good("FOUND at index " + to_string(idx) + "   |   comparisons = " + to_string(c2));
    else warn("NOT FOUND   |   comparisons = " + to_string(c2));
}

// ===============================================================
// MENU
// ===============================================================
int main() {
    printBanner();
    cout << "\n";
    kvEdge();
    kvRow("System", "University Laboratory Printer Queue");
    kvRow("RR", to_string(RR));
    kvRow("T / U", to_string(T) + " / " + to_string(U));
    kvRow("N", to_string(N) + " records");
    kvEdge();

    int choice = -1;
    string tmp;
    while (choice != 0) {
        cout << "\n";
        boxEdge('=');
        boxCenter("MAIN MENU");
        boxEdge('-');
        boxText("1.  Part 1 - Queue (linked list)");
        boxText("2.  Part 2 - Priority Queue (sorted linked list)");
        boxText("3.  Part 3 - Deque (doubly linked list)");
        boxText("4.  Part 4 - Linear Search and Binary Search");
        boxText("5.  Run ALL parts");
        boxText("0.  Exit");
        boxEdge('=');
        cout << "  Enter your choice: ";
        if (!(cin >> choice)) break;
        getline(cin, tmp);                 // throw away the rest of the line

        switch (choice) {
            case 1: part1(); waitEnter(); break;
            case 2: part2(); waitEnter(); break;
            case 3: part3(); waitEnter(); break;
            case 4: part4(); waitEnter(); break;
            case 5:
                part1(); waitEnter();
                part2(); waitEnter();
                part3(); waitEnter();
                part4(); waitEnter();
                break;
            case 0: cout << "\n  Goodbye, " << STUDENT_NAME << "!\n"; break;
            default: warn("Invalid choice, please try again.");
        }
    }
    return 0;
}
