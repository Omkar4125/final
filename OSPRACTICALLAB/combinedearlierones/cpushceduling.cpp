#include<iostream>
#include<queue>
using namespace std;

// ============================================================
//                         FCFS
// ============================================================
void fcfs(int at[], int bt[], int n){
    int ct[n], tat[n], wt[n];
    float avgTAT=0, avgWT=0;

    // Sort by arrival time
    for(int i=0;i<n-1;i++)
        for(int j=0;j<n-i-1;j++)
            if(at[j]>at[j+1]){
                swap(at[j],at[j+1]);
                swap(bt[j],bt[j+1]);
            }

    // CT calculate
    ct[0]=at[0]+bt[0];
    for(int i=1;i<n;i++)
        ct[i]=(ct[i-1]<at[i])?at[i]+bt[i]:ct[i-1]+bt[i];

    cout<<"\n=== FCFS ===\n";
    cout<<"P\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i=0;i<n;i++){
        tat[i]=ct[i]-at[i];
        wt[i]=tat[i]-bt[i];
        avgTAT+=tat[i]; avgWT+=wt[i];
        cout<<"P"<<i+1<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"
            <<ct[i]<<"\t"<<tat[i]<<"\t"<<wt[i]<<"\n";
    }
    cout<<"Avg TAT: "<<avgTAT/n<<"\n";
    cout<<"Avg WT:  "<<avgWT/n<<"\n";
}

// ============================================================
//                         SJF
// ============================================================
void sjf(int at[], int bt[], int n){
    int ct[n], tat[n], wt[n];
    bool done[n]; fill(done,done+n,false);
    float avgTAT=0, avgWT=0;
    int time=0, completed=0;

    while(completed<n){
        int idx=-1, mn=9999;
        for(int i=0;i<n;i++)
            if(!done[i]&&at[i]<=time&&bt[i]<mn)
                {mn=bt[i]; idx=i;}
        if(idx==-1){time++; continue;}
        time+=bt[idx];
        ct[idx]=time;
        tat[idx]=ct[idx]-at[idx];
        wt[idx]=tat[idx]-bt[idx];
        done[idx]=true; completed++;
    }

    cout<<"\n=== SJF ===\n";
    cout<<"P\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i=0;i<n;i++){
        avgTAT+=tat[i]; avgWT+=wt[i];
        cout<<"P"<<i+1<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"
            <<ct[i]<<"\t"<<tat[i]<<"\t"<<wt[i]<<"\n";
    }
    cout<<"Avg TAT: "<<avgTAT/n<<"\n";
    cout<<"Avg WT:  "<<avgWT/n<<"\n";
}

// ============================================================
//                      ROUND ROBIN
// ============================================================
void roundRobin(int at[], int bt[], int n, int tq){
    int ct[n], tat[n], wt[n], rem[n];
    bool inQueue[n]; fill(inQueue,inQueue+n,false);
    float avgTAT=0, avgWT=0;
    for(int i=0;i<n;i++) rem[i]=bt[i];

    queue<int> q;
    int time=0, completed=0;
    q.push(0); inQueue[0]=true;

    while(completed<n){
        int idx=q.front(); q.pop();
        int exec=min(tq,rem[idx]);
        time+=exec;
        rem[idx]-=exec;

        // Navi processes add karo
        for(int j=0;j<n;j++)
            if(!inQueue[j]&&at[j]<=time&&rem[j]>0)
                {q.push(j); inQueue[j]=true;}

        if(rem[idx]==0){
            ct[idx]=time;
            tat[idx]=ct[idx]-at[idx];
            wt[idx]=tat[idx]-bt[idx];
            completed++;
        } else q.push(idx);
    }

    cout<<"\n=== ROUND ROBIN (TQ="<<tq<<") ===\n";
    cout<<"P\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i=0;i<n;i++){
        avgTAT+=tat[i]; avgWT+=wt[i];
        cout<<"P"<<i+1<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"
            <<ct[i]<<"\t"<<tat[i]<<"\t"<<wt[i]<<"\n";
    }
    cout<<"Avg TAT: "<<avgTAT/n<<"\n";
    cout<<"Avg WT:  "<<avgWT/n<<"\n";
}

// ============================================================
//                       PRIORITY
// ============================================================
void priority(int at[], int bt[], int pr[], int n){
    int ct[n], tat[n], wt[n];
    bool done[n]; fill(done,done+n,false);
    float avgTAT=0, avgWT=0;
    int time=0, completed=0;

    while(completed<n){
        int idx=-1, mn=9999;
        for(int i=0;i<n;i++)
            if(!done[i]&&at[i]<=time&&pr[i]<mn)
                {mn=pr[i]; idx=i;}
        if(idx==-1){time++; continue;}
        time+=bt[idx];
        ct[idx]=time;
        tat[idx]=ct[idx]-at[idx];
        wt[idx]=tat[idx]-bt[idx];
        done[idx]=true; completed++;
    }

    cout<<"\n=== PRIORITY ===\n";
    cout<<"P\tAT\tBT\tPR\tCT\tTAT\tWT\n";
    for(int i=0;i<n;i++){
        avgTAT+=tat[i]; avgWT+=wt[i];
        cout<<"P"<<i+1<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"
            <<pr[i]<<"\t"<<ct[i]<<"\t"<<tat[i]<<"\t"<<wt[i]<<"\n";
    }
    cout<<"Avg TAT: "<<avgTAT/n<<"\n";
    cout<<"Avg WT:  "<<avgWT/n<<"\n";
}

// ============================================================
//                         MAIN
// ============================================================
int main(){
    int n, tq;
    cout<<"Enter number of processes: "; cin>>n;

    int at[n], bt[n], pr[n];
    // Store original values
    int at2[n], bt2[n], at3[n], bt3[n], at4[n], bt4[n];

    cout<<"Enter AT, BT, Priority for each process:\n";
    for(int i=0;i<n;i++){
        cout<<"P"<<i+1<<" AT: "; cin>>at[i];
        cout<<"P"<<i+1<<" BT: "; cin>>bt[i];
        cout<<"P"<<i+1<<" Priority: "; cin>>pr[i];
        // Copy for each algorithm
        at2[i]=at3[i]=at4[i]=at[i];
        bt2[i]=bt3[i]=bt4[i]=bt[i];
    }

    cout<<"Enter Time Quantum for Round Robin: "; cin>>tq;

    // Run all algorithms
    fcfs(at, bt, n);
    sjf(at2, bt2, n);
    roundRobin(at3, bt3, n, tq);
    priority(at4, bt4, pr, n);

    return 0;
}