#include <iostream>
#include <unordered_map>
#include <stack>
#include <queue>
#include <vector>
#include <list>
#include <algorithm>
#include <climits>

using namespace std;

// ======================================================
// 1. Maintenance Tracker (Hash Map)
// ======================================================
unordered_map<string, string> maintenanceRecords;

void maintenanceTracker()
{
    int choice;
    cout << "\n--- Maintenance Tracker ---\n";
    cout << "1. Add Record\n";
    cout << "2. Retrieve Record\n";
    cout << "Enter Choice: ";
    cin >> choice;

    if (choice == 1)
    {
        string part, status;

        cout << "Enter Part Name: ";
        cin >> part;

        cin.ignore();

        cout << "Enter Maintenance Status: ";
        getline(cin, status);

        maintenanceRecords[part] = status;

        cout << "Record Added Successfully!\n";
    }
    else if (choice == 2)
    {
        string part;

        cout << "Enter Part Name: ";
        cin >> part;

        if (maintenanceRecords.find(part) != maintenanceRecords.end())
            cout << "Status: " << maintenanceRecords[part] << endl;
        else
            cout << "Record Not Found!\n";
    }
}

// ======================================================
// 2. Emergency Log (Stack)
// ======================================================
stack<string> emergencySteps;

void emergencyLog()
{
    int n;

    cout << "\n--- Emergency Log ---\n";
    cout << "How many steps to record? ";
    cin >> n;

    cin.ignore();

    for (int i = 1; i <= n; i++)
    {
        string step;

        cout << "Step " << i << ": ";
        getline(cin, step);

        emergencySteps.push(step);
    }

    cout << "\nRecorded Emergency Steps:\n";

    stack<string> temp = emergencySteps;

    while (!temp.empty())
    {
        cout << temp.top() << endl;
        temp.pop();
    }
}

// ======================================================
// 3. Sonar Line (Queue)
// ======================================================
queue<string> sonarQueue;

void sonarLine()
{
    int n;

    cout << "\n--- Sonar Line ---\n";
    cout << "Number of incoming sonar data: ";
    cin >> n;

    cin.ignore();

    for (int i = 1; i <= n; i++)
    {
        string data;

        cout << "Sonar Data " << i << ": ";
        getline(cin, data);

        sonarQueue.push(data);
    }

    cout << "\nProcessing Sonar Data in Order:\n";

    while (!sonarQueue.empty())
    {
        cout << sonarQueue.front() << endl;
        sonarQueue.pop();
    }
}

// ======================================================
// 4. Pilot Check (Linked List)
// ======================================================
list<string> authorizedPilots =
    {
        "John",
        "David",
        "Sarah",
        "Alex"};

void pilotCheck()
{
    string pilotName;

    cout << "\n--- Pilot Check ---\n";
    cout << "Enter Pilot Name: ";
    cin >> pilotName;

    bool found = false;

    for (string pilot : authorizedPilots)
    {
        if (pilot == pilotName)
        {
            found = true;
            break;
        }
    }

    if (found)
        cout << "Pilot is Authorized.\n";
    else
        cout << "Pilot is NOT Authorized.\n";
}

// ======================================================
// 5. Usage Sorter (Sorting)
// ======================================================
struct Submarine
{
    string name;
    int diveHours;
};

void usageSorter()
{
    int n;

    cout << "\n--- Usage Sorter ---\n";
    cout << "Enter Number of Submarines: ";
    cin >> n;

    vector<Submarine> subs(n);

    for (int i = 0; i < n; i++)
    {
        cout << "\nSubmarine " << i + 1 << endl;

        cout << "Name: ";
        cin >> subs[i].name;

        cout << "Dive Hours: ";
        cin >> subs[i].diveHours;
    }

    sort(subs.begin(), subs.end(),
         [](Submarine a, Submarine b)
         {
             return a.diveHours > b.diveHours;
         });

    cout << "\nMaintenance Priority List:\n";

    for (auto s : subs)
    {
        cout << s.name
             << " - "
             << s.diveHours
             << " Hours\n";
    }
}

// ======================================================
// 6. Beacon Network (Graph)
// ======================================================
vector<pair<int, int>> graph[20];

void beaconNetwork()
{
    int edges;

    cout << "\n--- Beacon Network ---\n";
    cout << "Enter Number of Connections: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int u, v, noise;

        cout << "\nConnection " << i + 1 << endl;

        cout << "Source Beacon: ";
        cin >> u;

        cout << "Destination Beacon: ";
        cin >> v;

        cout << "Noise Cost: ";
        cin >> noise;

        graph[u].push_back({v, noise});
        graph[v].push_back({u, noise});
    }

    cout << "\nBeacon Network Created Successfully.\n";
}

// ======================================================
// 7. Noise Optimizer (Dijkstra)
// ======================================================
void noiseOptimizer()
{
    int start, destination;

    cout << "\n--- Noise Optimizer ---\n";

    cout << "Start Beacon: ";
    cin >> start;

    cout << "Destination Beacon: ";
    cin >> destination;

    vector<int> dist(20, INT_MAX);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>>
        pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        int cost = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        for (auto edge : graph[node])
        {
            int next = edge.first;
            int weight = edge.second;

            if (dist[next] > cost + weight)
            {
                dist[next] = cost + weight;
                pq.push({dist[next], next});
            }
        }
    }

    if (dist[destination] == INT_MAX)
        cout << "No Route Found.\n";
    else
        cout << "Minimum Noise Route Cost = "
             << dist[destination]
             << endl;
}

// ======================================================
// 8. Resource Allocator (Priority Queue)
// ======================================================
void resourceAllocator()
{
    int n;

    cout << "\n--- Resource Allocator ---\n";
    cout << "Enter Number of Systems: ";
    cin >> n;

    priority_queue<pair<int, string>> resources;

    for (int i = 0; i < n; i++)
    {
        string systemName;
        int priority;

        cout << "\nSystem Name: ";
        cin >> systemName;

        cout << "Priority: ";
        cin >> priority;

        resources.push({priority, systemName});
    }

    cout << "\nResource Allocation Order:\n";

    while (!resources.empty())
    {
        cout << resources.top().second
             << " (Priority "
             << resources.top().first
             << ")\n";

        resources.pop();
    }
}

// ======================================================
// Main Function
// ======================================================
int main()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << " DEEP OCEAN SUBMERSIBLE SIMULATION\n";
        cout << "=====================================\n";

        cout << "1. Maintenance Tracker\n";
        cout << "2. Emergency Log\n";
        cout << "3. Sonar Line\n";
        cout << "4. Pilot Check\n";
        cout << "5. Usage Sorter\n";
        cout << "6. Beacon Network\n";
        cout << "7. Noise Optimizer\n";
        cout << "8. Resource Allocator\n";
        cout << "0. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            maintenanceTracker();
            break;

        case 2:
            emergencyLog();
            break;

        case 3:
            sonarLine();
            break;

        case 4:
            pilotCheck();
            break;

        case 5:
            usageSorter();
            break;

        case 6:
            beaconNetwork();
            break;

        case 7:
            noiseOptimizer();
            break;

        case 8:
            resourceAllocator();
            break;

        case 0:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}