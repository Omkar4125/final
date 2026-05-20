#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;

// ============================================================
//                         SSTF
// ============================================================
void sstf(int requests[], int n, int head){

    vector<int> req(requests, requests + n);

    bool visited[n];

    for(int i = 0; i < n; i++){
        visited[i] = false;
    }

    int totalMovement = 0;

    int current = head;

    cout << "\n=== SSTF DISK SCHEDULING ===\n";

    cout << "Sequence: " << current;

    for(int i = 0; i < n; i++){

        int idx = -1;

        int minDist = 99999;

        // Find closest request
        for(int j = 0; j < n; j++){

            if(visited[j] == false &&
               abs(req[j] - current) < minDist){

                minDist = abs(req[j] - current);

                idx = j;
            }
        }

        visited[idx] = true;

        totalMovement = totalMovement +
                        abs(req[idx] - current);

        current = req[idx];

        cout << " -> " << current;
    }

    cout << "\nTotal Head Movement: "
         << totalMovement << endl;
}

// ============================================================
//                         C-SCAN
// ============================================================
void cscan(int requests[],
           int n,
           int head,
           int diskSize){

    vector<int> req(requests, requests + n);

    // Add head and boundaries
    req.push_back(head);

    req.push_back(0);

    req.push_back(diskSize - 1);

    // Sort requests
    sort(req.begin(), req.end());

    int totalMovement = 0;

    int current = head;

    // Find head position
    int pos = find(req.begin(),
                   req.end(),
                   head) - req.begin();

    cout << "\n=== C-SCAN DISK SCHEDULING ===\n";

    cout << "Sequence: " << current;

    // Move Right
    for(int i = pos + 1;
        i < req.size();
        i++){

        totalMovement =
        totalMovement +
        abs(req[i] - current);

        current = req[i];

        cout << " -> " << current;
    }

    // Jump to beginning
    totalMovement =
    totalMovement +
    abs(current - 0);

    current = 0;

    cout << " -> " << current;

    // Continue from beginning
    for(int i = 1; i < pos; i++){

        totalMovement =
        totalMovement +
        abs(req[i] - current);

        current = req[i];

        cout << " -> " << current;
    }

    cout << "\nTotal Head Movement: "
         << totalMovement << endl;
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

    cout << "\nHead Position: "
         << head;

    cout << "\nDisk Size: "
         << diskSize << endl;

    // =====================================================
    //              INPUT DRIVEN VERSION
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
    sstf(requests, n, head);

    cscan(requests, n, head, diskSize);

    return 0;
}