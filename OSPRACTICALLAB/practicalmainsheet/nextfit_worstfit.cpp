#include<iostream>
using namespace std;

// ============================================================
//                       WORST FIT
// ============================================================
void worstFit(int holes[],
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

        int worstIdx = -1;

        for(int j = 0; j < n; j++){

            if(h[j] >= process[i]){

                if(worstIdx == -1 ||
                   h[j] > h[worstIdx]){

                    worstIdx = j;
                }
            }
        }

        if(worstIdx != -1){

            alloc[i] = worstIdx;

            h[worstIdx] =
            h[worstIdx] - process[i];
        }
    }

    cout << "\n=== WORST FIT ===\n";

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
//                        NEXT FIT
// ============================================================
void nextFit(int holes[],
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

    int lastPos = 0;

    for(int i = 0; i < m; i++){

        int j = lastPos;

        int count = 0;

        while(count < n){

            if(h[j] >= process[i]){

                alloc[i] = j;

                h[j] = h[j] - process[i];

                lastPos = j;

                break;
            }

            j = (j + 1) % n;

            count++;
        }
    }

    cout << "\n=== NEXT FIT ===\n";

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

    worstFit(holes, n, process, m);

    nextFit(holes, n, process, m);

    return 0;
}