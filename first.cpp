#include <iostream>
#include <cstddef>
#include <cstdlib>
using namespace std;

#define INF 1000000
#define MAX_NODES 20
#define NAME_SIZE 30
#define TABLE_SIZE 11

#define NORMAL 0
#define SHELTER 1
#define HOSPITAL 2
#define FIRE_STATION 3

const char* typeName(int t) {
    if (t == SHELTER) return "Shelter";
    if (t == HOSPITAL) return "Hospital";
    if (t == FIRE_STATION) return "Fire_Station";
    return "Junction";
}

void copyText(char to[], const char from[]) {
    int i = 0;
    while (from[i] != '\0') {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}

bool sameText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int readNumber() {
    int x;
    if (!(cin >> x)) {
        if (cin.eof()) {
            cout << "\nInput finished. Bye!\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return x;
}

void readWord(char word[]) {
    cin >> ws;
    int i = 0;
    char c;
    while (i < NAME_SIZE - 1 && cin.get(c) && c != ' ' && c != '\n' && c != '\t' && c != '\r') {
        word[i] = c;
        i++;
    }
    word[i] = '\0';
    if (i == NAME_SIZE - 1) cin.ignore(1000, '\n');
}

struct HeapItem {
    int node;
    int dist;
};

class MinHeap {
public:
    HeapItem* arr;
    int size;
    int capacity;

    MinHeap(int cap) {
        capacity = cap;
        size = 0;
        arr = new HeapItem[capacity];
    }
    ~MinHeap() {
        delete[] arr;
    }

    bool isEmpty() {
        return size == 0;
    }

    void insert(int node, int dist) {
        if (size == capacity) {
            cout << "Min-Heap is full!\n";
            return;
        }
        int i = size;
        arr[i].node = node;
        arr[i].dist = dist;
        size++;

        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent].dist <= arr[i].dist) break;
            HeapItem temp = arr[parent];
            arr[parent] = arr[i];
            arr[i] = temp;
            i = parent;
        }
    }

    HeapItem extractMin() {
        HeapItem top = arr[0];
        size--;
        arr[0] = arr[size];

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;
            if (left < size && arr[left].dist < arr[smallest].dist) smallest = left;
            if (right < size && arr[right].dist < arr[smallest].dist) smallest = right;
            if (smallest == i) break;
            HeapItem temp = arr[i];
            arr[i] = arr[smallest];
            arr[smallest] = temp;
            i = smallest;
        }
        return top;
    }
};

struct Call {
    int id;
    int severity;
    int location;
    char desc[NAME_SIZE];
};

class MaxHeap {
public:
    Call* arr;
    int size;
    int capacity;

    MaxHeap(int cap) {
        capacity = cap;
        size = 0;
        arr = new Call[capacity];
    }
    ~MaxHeap() {
        delete[] arr;
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isBetter(Call x, Call y) {
        if (x.severity != y.severity) return x.severity > y.severity;
        return x.id < y.id;
    }

    void insert(Call c) {
        if (size == capacity) {
            cout << "Emergency queue is full!\n";
            return;
        }
        int i = size;
        arr[i] = c;
        size++;

        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!isBetter(arr[i], arr[parent])) break;
            Call temp = arr[parent];
            arr[parent] = arr[i];
            arr[i] = temp;
            i = parent;
        }
    }

    Call extractMax() {
        Call top = arr[0];
        size--;
        arr[0] = arr[size];

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;
            if (left < size && isBetter(arr[left], arr[best])) best = left;
            if (right < size && isBetter(arr[right], arr[best])) best = right;
            if (best == i) break;
            Call temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;
            i = best;
        }
        return top;
    }
};

struct Resource {
    char name[NAME_SIZE];
    int type;
    int total;
    int available;
    Resource* next;
};

class HashTable {
public:
    Resource* table[TABLE_SIZE];

    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = NULL;
    }
    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Resource* p = table[i];
            while (p != NULL) {
                Resource* nextOne = p->next;
                delete p;
                p = nextOne;
            }
        }
    }

    int hashFunction(const char name[]) {
        int sum = 0;
        for (int i = 0; name[i] != '\0'; i++) {
            sum = (sum * 31 + (unsigned char)name[i]) % TABLE_SIZE;
        }
        return sum;
    }

    Resource* search(const char name[]) {
        int index = hashFunction(name);
        Resource* p = table[index];
        while (p != NULL) {
            if (sameText(p->name, name)) return p;
            p = p->next;
        }
        return NULL;
    }

    bool insert(const char name[], int type, int total, int available) {
        if (search(name) != NULL) return false;
        int index = hashFunction(name);
        Resource* r = new Resource;
        copyText(r->name, name);
        r->type = type;
        r->total = total;
        r->available = available;
        r->next = table[index];
        table[index] = r;
        return true;
    }

    bool remove(const char name[]) {
        int index = hashFunction(name);
        Resource* p = table[index];
        Resource* before = NULL;
        while (p != NULL) {
            if (sameText(p->name, name)) {
                if (before == NULL) table[index] = p->next;
                else before->next = p->next;
                delete p;
                return true;
            }
            before = p;
            p = p->next;
        }
        return false;
    }

    void displayAll() {
        cout << "  Name                      Type          Free/Total\n";
        cout << "  --------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            Resource* p = table[i];
            while (p != NULL) {
                cout << "  " << p->name << "   " << typeName(p->type) << "   "
                     << p->available << "/" << p->total << "\n";
                p = p->next;
            }
        }
    }
};

struct Edge {
    int to;
    int weight;
    int hazard;
    bool blocked;
    Edge* next;
};

class Graph {
public:
    char names[MAX_NODES][NAME_SIZE];
    int types[MAX_NODES];
    bool nodeBlocked[MAX_NODES];
    Edge* head[MAX_NODES];
    int count;

    Graph() {
        count = 0;
    }
    ~Graph() {
        for (int i = 0; i < count; i++) {
            Edge* p = head[i];
            while (p != NULL) {
                Edge* nextOne = p->next;
                delete p;
                p = nextOne;
            }
        }
    }

    void addNode(const char name[], int type) {
        copyText(names[count], name);
        types[count] = type;
        nodeBlocked[count] = false;
        head[count] = NULL;
        count++;
    }

    void addOneWay(int u, int v, int w) {
        Edge* e = new Edge;
        e->to = v;
        e->weight = w;
        e->hazard = 0;
        e->blocked = false;
        e->next = head[u];
        head[u] = e;
    }

    void addRoad(int u, int v, int w) {
        addOneWay(u, v, w);
        addOneWay(v, u, w);
    }

    Edge* findEdge(int u, int v) {
        Edge* p = head[u];
        while (p != NULL) {
            if (p->to == v) return p;
            p = p->next;
        }
        return NULL;
    }

    bool blockRoad(int u, int v, bool value) {
        Edge* a = findEdge(u, v);
        Edge* b = findEdge(v, u);
        if (a == NULL || b == NULL) return false;
        a->blocked = value;
        b->blocked = value;
        return true;
    }

    bool setHazard(int u, int v, int level) {
        Edge* a = findEdge(u, v);
        Edge* b = findEdge(v, u);
        if (a == NULL || b == NULL) return false;
        a->hazard = level;
        b->hazard = level;
        return true;
    }

    void removeOneWay(int u, int v) {
        Edge* p = head[u];
        Edge* before = NULL;
        while (p != NULL) {
            if (p->to == v) {
                if (before == NULL) head[u] = p->next;
                else before->next = p->next;
                delete p;
                return;
            }
            before = p;
            p = p->next;
        }
    }

    bool removeRoad(int u, int v) {
        if (findEdge(u, v) == NULL) return false;
        removeOneWay(u, v);
        removeOneWay(v, u);
        return true;
    }

    void display() {
        for (int i = 0; i < count; i++) {
            cout << "[" << i << "] " << names[i] << " (" << typeName(types[i]) << ")";
            if (nodeBlocked[i]) cout << "  <-- HAZARD";
            cout << "\n";
            Edge* p = head[i];
            while (p != NULL) {
                cout << "      road to [" << p->to << "] " << names[p->to]
                     << "  distance=" << p->weight << "  hazard=" << p->hazard;
                if (p->blocked) cout << "  (BLOCKED)";
                cout << "\n";
                p = p->next;
            }
        }
    }
};

bool hasSpace(Graph& g, HashTable& ht, int place) {
    Resource* r = ht.search(g.names[place]);
    if (r == NULL) return true;
    return r->available > 0;
}

void findRoute(Graph& g, HashTable& ht, int start, int wantedType) {
    int dist[MAX_NODES];
    int parent[MAX_NODES];
    bool done[MAX_NODES];

    for (int i = 0; i < g.count; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }

    MinHeap heap(1000);
    dist[start] = 0;
    heap.insert(start, 0);
    int dest = -1;

    if (g.nodeBlocked[start]) {
        cout << "  (Your start place is in a hazard zone. Evacuating from it.)\n";
    }

    while (!heap.isEmpty()) {
        HeapItem cur = heap.extractMin();
        int u = cur.node;

        if (done[u]) continue;
        done[u] = true;

        if (g.types[u] == wantedType && hasSpace(g, ht, u)) {
            dest = u;
            break;
        }

        Edge* e = g.head[u];
        while (e != NULL) {
            int v = e->to;
            if (!e->blocked && !g.nodeBlocked[v] && !done[v]) {
                int newCost = dist[u] + e->weight * (1 + e->hazard);
                if (newCost < dist[v]) {
                    dist[v] = newCost;
                    parent[v] = u;
                    heap.insert(v, newCost);
                }
            }
            e = e->next;
        }
    }

    if (dest == -1) {
        cout << "\n  No reachable " << typeName(wantedType)
             << " with free space was found!\n";
        return;
    }

    int path[MAX_NODES];
    int len = 0;
    int v = dest;
    while (v != -1) {
        path[len] = v;
        len++;
        v = parent[v];
    }

    cout << "\n  Safest route: ";
    for (int i = len - 1; i >= 0; i--) {
        cout << g.names[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n  Destination: " << g.names[dest];
    cout << "\n  Total cost (distance + hazard): " << dist[dest] << "\n";

    Resource* r = ht.search(g.names[dest]);
    if (r != NULL) {
        cout << "  Free space there: " << r->available << "/" << r->total << "\n";
        cout << "  Reserve one place? (y/n): ";
        char answer;
        cin >> answer;
        if (answer == 'y' || answer == 'Y') {
            r->available--;
            cout << "  Reserved. Free space left: " << r->available << "\n";
        }
    }
}

int askPlace(Graph& g, const char text[]) {
    cout << "  " << text << " (0-" << g.count - 1 << "): ";
    int id = readNumber();
    if (id < 0 || id >= g.count) {
        cout << "  Wrong place number!\n";
        return -1;
    }
    return id;
}

void roadMenu(Graph& g) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- Report Road Block / Fire ---\n";
        cout << " 1. Block a road\n";
        cout << " 2. Unblock a road\n";
        cout << " 3. Set hazard level of a road (0-5)\n";
        cout << " 4. Fire / hazard at a place\n";
        cout << " 5. Clear hazard at a place\n";
        cout << " 6. Delete a road forever\n";
        cout << " 0. Back\n";
        cout << "Choice: ";
        choice = readNumber();

        if (choice >= 1 && choice <= 3) {
            int u = askPlace(g, "Road starts at");
            int v = askPlace(g, "Road ends at");
            if (u == -1 || v == -1) continue;
            bool ok = false;
            if (choice == 1) ok = g.blockRoad(u, v, true);
            if (choice == 2) ok = g.blockRoad(u, v, false);
            if (choice == 3) {
                cout << "  Hazard level (0-5): ";
                int level = readNumber();
                if (level < 0 || level > 5) {
                    cout << "  Wrong level!\n";
                    continue;
                }
                ok = g.setHazard(u, v, level);
            }
            if (ok) cout << "  Done.\n";
            else cout << "  There is no road between these places.\n";
        }
        else if (choice == 4 || choice == 5) {
            int u = askPlace(g, "Place");
            if (u == -1) continue;
            g.nodeBlocked[u] = (choice == 4);
            cout << "  Updated: " << g.names[u] << "\n";
        }
        else if (choice == 6) {
            int u = askPlace(g, "Road starts at");
            int v = askPlace(g, "Road ends at");
            if (u == -1 || v == -1) continue;
            if (g.removeRoad(u, v)) cout << "  Road deleted.\n";
            else cout << "  There is no road between these places.\n";
        }
        else if (choice != 0) {
            cout << "  Wrong choice!\n";
        }
    }
}

void askTypeAndFindRoute(Graph& g, HashTable& ht, int start) {
    cout << "  What do you need? 1=Shelter  2=Hospital  3=Fire Station: ";
    int t = readNumber();
    if (t < 1 || t > 3) {
        cout << "  Wrong choice!\n";
        return;
    }
    findRoute(g, ht, start, t);
}

void routeMenu(Graph& g, HashTable& ht) {
    cout << "\n--- Find Safest Evacuation Route ---\n";
    int start = askPlace(g, "Where are you now");
    if (start == -1) return;
    askTypeAndFindRoute(g, ht, start);
}

void triageMenu(Graph& g, HashTable& ht, MaxHeap& q, int& nextId) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- Emergency Calls (waiting: " << q.size << ") ---\n";
        cout << " 1. Register a new call\n";
        cout << " 2. Dispatch the most serious call\n";
        cout << " 3. Show the most serious call\n";
        cout << " 0. Back\n";
        cout << "Choice: ";
        choice = readNumber();

        if (choice == 1) {
            Call c;
            c.id = nextId;
            c.location = askPlace(g, "Where is the emergency");
            if (c.location == -1) continue;
            cout << "  Severity (1 = small ... 10 = very serious): ";
            c.severity = readNumber();
            if (c.severity < 1 || c.severity > 10) {
                cout << "  Wrong severity!\n";
                continue;
            }
            cout << "  Short description (one word, use _ ): ";
            readWord(c.desc);
            q.insert(c);
            nextId++;
            cout << "  Call #" << c.id << " saved.\n";
        }
        else if (choice == 2) {
            if (q.isEmpty()) {
                cout << "  No calls waiting.\n";
                continue;
            }
            Call c = q.extractMax();
            cout << "  DISPATCHING call #" << c.id << " (severity " << c.severity
                 << ") at " << g.names[c.location] << ": " << c.desc << "\n";
            cout << "  Find the nearest help for this place:\n";
            askTypeAndFindRoute(g, ht, c.location);
        }
        else if (choice == 3) {
            if (q.isEmpty()) {
                cout << "  No calls waiting.\n";
                continue;
            }
            Call c = q.arr[0];
            cout << "  Next: call #" << c.id << " (severity " << c.severity
                 << ") at " << g.names[c.location] << ": " << c.desc << "\n";
        }
        else if (choice != 0) {
            cout << "  Wrong choice!\n";
        }
    }
}

void resourceMenu(HashTable& ht) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- Resource Information ---\n";
        cout << " 1. Search a resource\n";
        cout << " 2. Update free space\n";
        cout << " 3. Add a new resource\n";
        cout << " 4. Remove a resource\n";
        cout << " 5. Show all resources\n";
        cout << " 0. Back\n";
        cout << "Choice: ";
        choice = readNumber();

        char name[NAME_SIZE];
        if (choice >= 1 && choice <= 4) {
            cout << "  Name (one word, use _ ): ";
            readWord(name);
        }

        if (choice == 1) {
            Resource* r = ht.search(name);
            if (r == NULL) cout << "  Not found.\n";
            else cout << "  " << r->name << " | " << typeName(r->type)
                      << " | free " << r->available << "/" << r->total << "\n";
        }
        else if (choice == 2) {
            Resource* r = ht.search(name);
            if (r == NULL) {
                cout << "  Not found.\n";
                continue;
            }
            cout << "  New free space (0-" << r->total << "): ";
            int x = readNumber();
            if (x < 0 || x > r->total) cout << "  Wrong number!\n";
            else {
                r->available = x;
                cout << "  Updated.\n";
            }
        }
        else if (choice == 3) {
            cout << "  Type (1=Shelter 2=Hospital 3=Fire Station): ";
            int t = readNumber();
            cout << "  Total capacity: ";
            int total = readNumber();
            cout << "  Free now: ";
            int freeNow = readNumber();
            if (t < 1 || t > 3 || total < 1 || freeNow < 0 || freeNow > total) {
                cout << "  Wrong numbers!\n";
                continue;
            }
            if (ht.insert(name, t, total, freeNow)) cout << "  Added.\n";
            else cout << "  This name already exists.\n";
        }
        else if (choice == 4) {
            if (ht.remove(name)) cout << "  Removed.\n";
            else cout << "  Not found.\n";
        }
        else if (choice == 5) {
            ht.displayAll();
        }
        else if (choice != 0) {
            cout << "  Wrong choice!\n";
        }
    }
}

void loadCity(Graph& g, HashTable& ht) {
    g.addNode("Central_Square", NORMAL);
    g.addNode("North_Market", NORMAL);
    g.addNode("Old_Bridge", NORMAL);
    g.addNode("Riverside", NORMAL);
    g.addNode("East_Junction", NORMAL);
    g.addNode("University_Gate", NORMAL);
    g.addNode("City_Hospital", HOSPITAL);
    g.addNode("Green_School_Shelter", SHELTER);
    g.addNode("Stadium_Shelter", SHELTER);
    g.addNode("Fire_Station_A", FIRE_STATION);
    g.addNode("Medical_College_Hospital", HOSPITAL);
    g.addNode("West_Terminal", NORMAL);
    g.addNode("Fire_Station_B", FIRE_STATION);

    g.addRoad(0, 1, 4);
    g.addRoad(0, 2, 3);
    g.addRoad(0, 4, 5);
    g.addRoad(1, 5, 6);
    g.addRoad(2, 3, 4);
    g.addRoad(2, 6, 7);
    g.addRoad(3, 7, 5);
    g.addRoad(4, 5, 3);
    g.addRoad(4, 8, 6);
    g.addRoad(5, 10, 5);
    g.addRoad(0, 11, 6);
    g.addRoad(11, 9, 4);
    g.addRoad(9, 3, 8);
    g.addRoad(11, 12, 5);
    g.addRoad(6, 10, 6);
    g.addRoad(8, 12, 7);
    g.addRoad(7, 8, 9);

    ht.insert("City_Hospital",            HOSPITAL,     20,   5);
    ht.insert("Medical_College_Hospital", HOSPITAL,     50,   18);
    ht.insert("Green_School_Shelter",     SHELTER,      200,  120);
    ht.insert("Stadium_Shelter",          SHELTER,      500,  350);
    ht.insert("Fire_Station_A",           FIRE_STATION, 5,    3);
    ht.insert("Fire_Station_B",           FIRE_STATION, 4,    0);
}

int main() {
    Graph city;
    HashTable resources;
    MaxHeap calls(100);
    int nextCallId = 1;

    loadCity(city, resources);

    cout << "==========================================\n";
    cout << "  Smart Disaster & Fire Emergency Routing\n";
    cout << "==========================================\n";

    int choice = -1;
    while (choice != 0) {
        cout << "\n========== MAIN MENU ==========\n";
        cout << " 1. Report Road Block / Fire\n";
        cout << " 2. Find Safest Evacuation Route\n";
        cout << " 3. Emergency Calls (Triage)\n";
        cout << " 4. Search / Update Resources\n";
        cout << " 5. Show City Map\n";
        cout << " 0. Exit\n";
        cout << "Choice: ";
        choice = readNumber();

        if (choice == 1) roadMenu(city);
        else if (choice == 2) routeMenu(city, resources);
        else if (choice == 3) triageMenu(city, resources, calls, nextCallId);
        else if (choice == 4) resourceMenu(resources);
        else if (choice == 5) city.display();
        else if (choice != 0) cout << "Wrong choice!\n";
    }

    cout << "Stay safe. Goodbye!\n";
    return 0;
}