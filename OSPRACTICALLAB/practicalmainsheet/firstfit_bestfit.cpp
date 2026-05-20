#include<iostream>
using namespace std;

// ============================================================
//                       FIRST FIT
// ============================================================
void firstFit(int holes[],
              int n,
              int process[],
              int m){

    int h[n];

    for(int i = 0; i < n; i++){
        h[i] = holes[i];
    }

    int alloc[m];

    for(int i = 0; i < m; i++){
        alloc[i] = -1;
    }

    for(int i = 0; i < m; i++){

        for(int j = 0; j < n; j++){

            if(h[j] >= process[i]){

                alloc[i] = j;

                h[j] = h[j] - process[i];

                break;
            }
        }
    }

    cout << "\n=== FIRST FIT ===\n";

    cout << "Process\tSize\tHole\n";

    for(int i = 0; i < m; i++){

        cout << "P" << i + 1
             << "\t"
             << process[i]
             << "\t";

        if(alloc[i] == -1){
            cout << "Not Allocated\n";
        }
        else{
            cout << "Hole "
                 << alloc[i] + 1
                 << endl;
        }
    }
}

// ============================================================
//                        BEST FIT
// ============================================================
void bestFit(int holes[],
             int n,
             int process[],
             int m){

    int h[n];

    for(int i = 0; i < n; i++){
        h[i] = holes[i];
    }

    int alloc[m];

    for(int i = 0; i < m; i++){
        alloc[i] = -1;
    }

    for(int i = 0; i < m; i++){

        int bestIdx = -1;

        for(int j = 0; j < n; j++){

            if(h[j] >= process[i]){

                if(bestIdx == -1 ||
                   h[j] < h[bestIdx]){

                    bestIdx = j;
                }
            }
        }

        if(bestIdx != -1){

            alloc[i] = bestIdx;

            h[bestIdx] =
            h[bestIdx] - process[i];
        }
    }

    cout << "\n=== BEST FIT ===\n";

    cout << "Process\tSize\tHole\n";

    for(int i = 0; i < m; i++){

        cout << "P" << i + 1
             << "\t"
             << process[i]
             << "\t";

        if(alloc[i] == -1){
            cout << "Not Allocated\n";
        }
        else{
            cout << "Hole "
                 << alloc[i] + 1
                 << endl;
        }
    }
}

// ============================================================
//                          MAIN
// ============================================================
int main(){

    // =====================================================
    //                 HARDCODED INPUT
    // =====================================================
    int holes[]   = {100, 500, 200, 300, 600};

    int process[] = {212, 417, 112, 426};

    int n = 5;

    int m = 4;

    cout << "HARDCODED INPUT\n";

    cout << "Holes: ";

    for(int i = 0; i < n; i++){
        cout << holes[i] << " ";
    }

    cout << "\nProcesses: ";

    for(int i = 0; i < m; i++){
        cout << process[i] << " ";
    }

    cout << endl;

    // =====================================================
    //               INPUT DRIVEN VERSION
    // =====================================================
    /*
    int n, m;

    cout << "Enter number of holes: ";
    cin >> n;

    int holes[n];

    for(int i = 0; i < n; i++){

        cout << "Hole "
             << i + 1
             << ": ";

        cin >> holes[i];
    }

    cout << "Enter number of processes: ";
    cin >> m;

    int process[m];

    for(int i = 0; i < m; i++){

        cout << "Process "
             << i + 1
             << ": ";

        cin >> process[i];
    }
    */

    firstFit(holes, n, process, m);

    bestFit(holes, n, process, m);

    return 0;
}