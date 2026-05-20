#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;

// ============================================================
//                         FCFS
// ============================================================
void fcfs(int requests[], int n, int head){
    int totalMovement=0;
    int current=head;

    cout<<"\n=== FCFS ===\n";
    cout<<"Sequence: "<<current;
    for(int i=0;i<n;i++){
        totalMovement+=abs(requests[i]-current);
        current=requests[i];
        cout<<" → "<<current;
    }
    cout<<"\nTotal Head Movement: "<<totalMovement<<"\n";
}

// ============================================================
//                         SSTF
// ============================================================
void sstf(int requests[], int n, int head){
    vector<int> req(requests, requests+n);
    bool visited[n]; fill(visited,visited+n,false);
    int totalMovement=0;
    int current=head;

    cout<<"\n=== SSTF ===\n";
    cout<<"Sequence: "<<current;

    for(int i=0;i<n;i++){
        // Sabse closest request shoda
        int idx=-1, minDist=9999;
        for(int j=0;j<n;j++)
            if(!visited[j]&&abs(req[j]-current)<minDist)
                {minDist=abs(req[j]-current); idx=j;}

        visited[idx]=true;
        totalMovement+=abs(req[idx]-current);
        current=req[idx];
        cout<<" → "<<current;
    }
    cout<<"\nTotal Head Movement: "<<totalMovement<<"\n";
}

// ============================================================
//                         SCAN
// ============================================================
void scan(int requests[], int n, int head, int diskSize){
    vector<int> req(requests, requests+n);
    req.push_back(head);
    sort(req.begin(), req.end());

    int totalMovement=0;
    int current=head;
    int pos=find(req.begin(),req.end(),head)-req.begin();

    cout<<"\n=== SCAN ===\n";
    cout<<"Sequence: "<<current;

    // Pehle right jaato
    for(int i=pos+1;i<req.size();i++){
        totalMovement+=abs(req[i]-current);
        current=req[i];
        cout<<" → "<<current;
    }

    // Mag left jaato
    for(int i=pos-1;i>=0;i--){
        totalMovement+=abs(req[i]-current);
        current=req[i];
        cout<<" → "<<current;
    }

    cout<<"\nTotal Head Movement: "<<totalMovement<<"\n";
}

// ============================================================
//                        C-SCAN
// ============================================================
void cscan(int requests[], int n, int head, int diskSize){
    vector<int> req(requests, requests+n);
    req.push_back(head);
    req.push_back(0);
    req.push_back(diskSize-1);
    sort(req.begin(), req.end());

    int totalMovement=0;
    int current=head;
    int pos=find(req.begin(),req.end(),head)-req.begin();

    cout<<"\n=== C-SCAN ===\n";
    cout<<"Sequence: "<<current;

    // Right end paryant jaato
    for(int i=pos+1;i<req.size();i++){
        totalMovement+=abs(req[i]-current);
        current=req[i];
        cout<<" → "<<current;
    }

    // Jump to beginning
    totalMovement+=abs(current-0);
    current=0;
    cout<<" → "<<current;

    // Left pasun head paryant
    for(int i=1;i<pos;i++){
        totalMovement+=abs(req[i]-current);
        current=req[i];
        cout<<" → "<<current;
    }

    cout<<"\nTotal Head Movement: "<<totalMovement<<"\n";
}

// ============================================================
//                          MAIN
// ============================================================
int main(){

    // ============================================
    // HARDCODED VERSION
    // ============================================
    int requests[] = {176,79,34,60,92,11,41,114};
    int n          = 8;
    int head       = 50;
    int diskSize   = 200;

    cout<<"Requests: 176 79 34 60 92 11 41 114\n";
    cout<<"Head: 50  DiskSize: 200\n";

    // ============================================
    // INPUT DRIVEN VERSION — uncomment below
    // ============================================
    // int n, head, diskSize;
    // cout<<"Enter number of requests: "; cin>>n;
    // int requests[n];
    // cout<<"Enter requests: ";
    // for(int i=0;i<n;i++) cin>>requests[i];
    // cout<<"Enter initial head position: "; cin>>head;
    // cout<<"Enter disk size: "; cin>>diskSize;
    // ============================================

    fcfs(requests, n, head);
    sstf(requests, n, head);
    scan(requests, n, head, diskSize);
    cscan(requests, n, head, diskSize);

    return 0;
}