#include<iostream>
using namespace std;

void bankers() {
    int n, r;

    cout << "\n=== BANKER'S ALGORITHM ===\n";
    cout << "Enter number of processes and resources: ";
    cin >> n >> r;

    int alloc[n][r], max[n][r], need[n][r];
    int avail[r], total[r];
    bool finish[n];

    // Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            cin >> alloc[i][j];
        }
    }

    // Max Matrix
    cout << "\nEnter Max Matrix:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            cin >> max[i][j];
        }
    }

    // Total Resources
    cout << "\nEnter Total Resources:\n";
    for(int j = 0; j < r; j++) {
        cin >> total[j];
    }

    // Calculate Available
    for(int j = 0; j < r; j++) {
        int sum = 0;

        for(int i = 0; i < n; i++) {
            sum = sum + alloc[i][j];
        }

        avail[j] = total[j] - sum;
    }

    // Calculate Need Matrix
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // Print Available
    cout << "\nAvailable Resources:\n";
    for(int j = 0; j < r; j++) {
        cout << avail[j] << " ";
    }

    // Print Need Matrix
    cout << "\n\nNeed Matrix:\n";

    for(int i = 0; i < n; i++) {
        cout << "P" << i << " : ";

        for(int j = 0; j < r; j++) {
            cout << need[i][j] << " ";
        }

        cout << endl;
    }

    int work[r];

    for(int j = 0; j < r; j++) {
        work[j] = avail[j];
    }

    for(int i = 0; i < n; i++) {
        finish[i] = false;
    }

    int safeSeq[n];
    int count = 0;

    while(count < n) {

        bool found = false;

        for(int i = 0; i < n; i++) {

            if(finish[i] == false) {

                bool possible = true;

                for(int j = 0; j < r; j++) {

                    if(need[i][j] > work[j]) {
                        possible = false;
                        break;
                    }
                }

                if(possible == true) {

                    for(int j = 0; j < r; j++) {
                        work[j] = work[j] + alloc[i][j];
                    }

                    safeSeq[count] = i;
                    count++;

                    finish[i] = true;
                    found = true;

                    cout << "\nP" << i << " executed";
                }
            }
        }

        if(found == false) {
            cout << "\n\nUNSAFE STATE! Deadlock may occur.\n";
            return;
        }
    }

    cout << "\n\nSAFE STATE\n";
    cout << "Safe Sequence: ";

    for(int i = 0; i < n; i++) {

        cout << "P" << safeSeq[i];

        if(i != n - 1) {
            cout << " -> ";
        }
    }

    cout << endl;
}

int main() {

    bankers();

    return 0;
}
/*
Enter number of processes and resources:
5 3

Enter Allocation Matrix:
0 1 0
2 0 0
3 0 2
2 1 1
0 0 2

Enter Max Matrix:
7 5 3
3 2 2
9 0 2
2 2 2
4 3 3

Enter Total Resources:
10 5 7
*/