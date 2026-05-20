#include<bits/stdc++.h>
using namespace std;
void roundrobin(int at[],int bt[],int n,int tq){
    int ct[n],tat[n],wt[n],rt[n];
    int complete=0,timer=0;
    float avgTAT=0,avgWT=0;
    while(complete<n){
        bool found=false;
        for(int i=0;i<n;i++){
            if(rt[i]>0 && at[i]<=timer){
                if(rt[i]>tq){
                    timer+=tq;
                    rt[i]-=tq;
                }
                else{
                    timer+=rt[i];
                    complete++;
                    rt[i]=0;
                    ct[i]=timer;
                    tat[i]=ct[i]-at[i];
                    wt[i]=tat[i]-bt[i];
                }
            }
        }
        if(!found){
            timer++;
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
int main(){
    
}