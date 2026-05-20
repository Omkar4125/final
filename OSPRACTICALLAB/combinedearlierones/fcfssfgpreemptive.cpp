#include<bits/stdc++.h>
using namespace std;

void fcfs(int at[], int bt[], int n){

    int tat[n], ct[n], wt[n];

    float avgtat = 0, avgwt = 0;

    for(int i=0;i<n;i++){

        for(int j=0;j<n-i-1;j++){

            if(at[j] > at[j+1]){

                swap(at[j], at[j+1]);

                swap(bt[j], bt[j+1]);
            }
        }
    }

    ct[0] = at[0] + bt[0];

    for(int i=1;i<n;i++){

        if(ct[i-1] < at[i]){

            ct[i] = at[i] + bt[i];
        }
        else{

            ct[i] = ct[i-1] + bt[i];
        }
    }

    cout << "\n=== FCFS ===\n";

    cout << "P\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i=0;i<n;i++){

        tat[i] = ct[i] - at[i];

        wt[i] = tat[i] - bt[i];

        avgtat += tat[i];

        avgwt += wt[i];

        cout << "P" << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\n";
    }

    cout << "Avg TAT : " << avgtat/n << "\n";

    cout << "Avg WT  : " << avgwt/n << "\n";
}

void srtf(int at[], int bt[], int n){

    int rt[n], tat[n], wt[n], ct[n];

    for(int i=0;i<n;i++)
        rt[i] = bt[i];

    int complete = 0, timer = 0;

    float avgTAT = 0, avgWT = 0;

    while(complete < n){

        int idx = -1;

        int mn = 9999;

        for(int i=0;i<n;i++){

            if(at[i] <= timer && rt[i] > 0 && rt[i] < mn){

                mn = rt[i];

                idx = i;
            }
        }

        if(idx == -1){

            timer++;

            continue;
        }

        rt[idx]--;

        timer++;

        if(rt[idx] == 0){

            complete++;

            ct[idx] = timer;

            tat[idx] = ct[idx] - at[idx];

            wt[idx] = tat[idx] - bt[idx];
        }
    }

    cout << "\n=== SRTF ===\n";

    cout << "P\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i=0;i<n;i++){

        avgTAT += tat[i];

        avgWT += wt[i];

        cout << "P" << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\n";
    }

    cout << "Avg TAT : " << avgTAT/n << "\n";

    cout << "Avg WT  : " << avgWT/n << "\n";
}

int main(){

    int at[] = {0,1,2,3};

    int bt[] = {5,3,8,6};

    int n = 4;

    fcfs(at, bt, n);

    srtf(at, bt, n);

    return 0;
}