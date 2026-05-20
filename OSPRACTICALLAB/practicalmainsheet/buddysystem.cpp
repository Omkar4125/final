#include<iostream>
using namespace std;

int nextPower(int n){
    int p=1;
    while(p<n) p*=2;
    return p;
}

void buddySystem(int total, int requests[], int m){
    int memory[total];
    fill(memory, memory+total, 0); // 0=free

    cout<<"\n=== BUDDY SYSTEM ===\n";
    cout<<"Total Memory: "<<total<<"\n\n";

    for(int req=0;req<m;req++){
        int size = requests[req];
        int allocSize = nextPower(size);

        cout<<"Request: "<<size<<" → Allocating: "<<allocSize<<"\n";

        // Free block shoda
        bool allocated=false;
        for(int i=0;i<=total-allocSize;i+=allocSize){
            // Block free ahe ka?
            bool free=true;
            for(int j=i;j<i+allocSize;j++)
                if(memory[j]==1){free=false; break;}

            if(free){
                // Allocate karo
                for(int j=i;j<i+allocSize;j++)
                    memory[j]=1;
                cout<<"Allocated at address "<<i<<"\n";
                allocated=true;
                break;
            }
        }

        if(!allocated) cout<<"Not enough memory!\n";

        // Memory state print
        cout<<"Memory: ";
        for(int i=0;i<total;i++)
            cout<<memory[i]<<" ";
        cout<<"\n\n";
    }
}

int main(){
    // Hardcoded input
    int total    = 64;
    int requests[] = {5, 10, 3, 7};
    int m = 4;

    cout<<"Total Memory = "<<total<<"\n";
    cout<<"Requests: 5 10 3 7\n";

    buddySystem(total, requests, m);

    return 0;
}