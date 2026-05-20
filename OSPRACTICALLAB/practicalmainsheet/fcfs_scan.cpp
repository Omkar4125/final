#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;

// ============================================================
//                         FCFS
// ============================================================
void fcfs(int requests[], int n, int head){

    int totalMovement = 0;
    int current = head;

    cout << "\n=== FCFS DISK SCHEDULING ===\n";

    cout << "Sequence: " << current;

    for(int i = 0; i < n; i++){

        totalMovement = totalMovement + abs(requests[i] - current);

        current = requests[i];

        cout << " -> " << current;
    }

    cout << "\nTotal Head Movement: " << totalMovement << endl;
}

// ============================================================
//                         SCAN
// ============================================================
void scan(int requests[], int n, int head, int diskSize){

    vector<int> req(requests, requests + n);

    // Add head
    req.push_back(head);

    // Sort requests
    sort(req.begin(), req.end());

    int totalMovement = 0;
    int current = head;

    // Find head position
    int pos = find(req.begin(), req.end(), head) - req.begin();

    cout << "\n=== SCAN DISK SCHEDULING ===\n";

    cout << "Sequence: " << current;

    // Move Right
    for(int i = pos + 1; i < req.size(); i++){

        totalMovement = totalMovement + abs(req[i] - current);

        current = req[i];

        cout << " -> " << current;
    }

    // Move Left
    for(int i = pos - 1; i >= 0; i--){

        totalMovement = totalMovement + abs(req[i] - current);

        current = req[i];

        cout << " -> " << current;
    }

    cout << "\nTotal Head Movement: " << totalMovement << endl;
}

// ============================================================
//                          MAIN
// ============================================================
int main(){

    // =====================================================
    //                 HARDCODED INPUT
    // =====================================================
    int requests[] = {176, 79, 34, 60, 92, 11, 41, 114};

    int n = 8;

    int head = 50;

    int diskSize = 200;

    cout << "HARDCODED INPUT\n";

    cout << "Requests: ";

    for(int i = 0; i < n; i++){
        cout << requests[i] << " ";
    }

    cout << "\nHead Position: " << head;

    cout << "\nDisk Size: " << diskSize << endl;

    // =====================================================
    //                 INPUT DRIVEN VERSION
    // =====================================================
    /*
    int n;
    int head;
    int diskSize;

    cout << "Enter number of requests: ";
    cin >> n;

    int requests[n];

    cout << "Enter disk requests:\n";

    for(int i = 0; i < n; i++){
        cin >> requests[i];
    }

    cout << "Enter initial head position: ";
    cin >> head;

    cout << "Enter disk size: ";
    cin >> diskSize;
    */

    // Function Calls
    fcfs(requests, n, head);

    scan(requests, n, head, diskSize);

    return 0;
}