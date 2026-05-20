#include<iostream>
using namespace std;

void deadlockDetection() {

    int n, r;

    cout << "\n=== DEADLOCK DETECTION ===\n";
    cout << "Enter number of processes and resources: ";
    cin >> n >> r;

    int alloc[n][r], request[n][r];
    int avail[r], total[r];

    bool finish[n];

    // Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            cin >> alloc[i][j];
        }
    }

    // Request Matrix
    cout << "\nEnter Request Matrix:\n";

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            cin >> request[i][j];
        }
    }

    // Total Resources
    cout << "\nEnter Total Resources:\n";

    for(int j = 0; j < r; j++) {
        cin >> total[j];
    }

    // Calculate Available Resources
    for(int j = 0; j < r; j++) {

        int sum = 0;

        for(int i = 0; i < n; i++) {
            sum = sum + alloc[i][j];
        }

        avail[j] = total[j] - sum;
    }

    cout << "\nAvailable Resources:\n";

    for(int j = 0; j < r; j++) {
        cout << avail[j] << " ";
    }

    cout << endl;

    int work[r];

    for(int j = 0; j < r; j++) {
        work[j] = avail[j];
    }

    // Finish Initialization
    for(int i = 0; i < n; i++) {

        bool allZero = true;

        for(int j = 0; j < r; j++) {

            if(alloc[i][j] != 0) {
                allZero = false;
                break;
            }
        }

        finish[i] = allZero;
    }

    bool found = true;

    while(found) {

        found = false;

        for(int i = 0; i < n; i++) {

            if(finish[i] == false) {

                bool possible = true;

                for(int j = 0; j < r; j++) {

                    if(request[i][j] > work[j]) {
                        possible = false;
                        break;
                    }
                }

                if(possible == true) {

                    for(int j = 0; j < r; j++) {
                        work[j] = work[j] + alloc[i][j];
                    }

                    finish[i] = true;
                    found = true;

                    cout << "P" << i << " can complete\n";
                }
            }
        }
    }

    bool deadlock = false;

    cout << "\nDeadlocked Processes: ";

    for(int i = 0; i < n; i++) {

        if(finish[i] == false) {
            cout << "P" << i << " ";
            deadlock = true;
        }
    }

    if(deadlock == false) {
        cout << "None - No Deadlock";
    }
    else {
        cout << "\nDEADLOCK DETECTED!";
    }

    cout << endl;
}

int main() {

    deadlockDetection();

    return 0;
}