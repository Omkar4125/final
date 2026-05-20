#include<iostream>
using namespace std;

void firstFit(int holes[], int n, int process[], int m){
    int h[n];
    for(int i=0;i<n;i++) h[i]=holes[i];
    int alloc[m]; fill(alloc,alloc+m,-1);

    for(int i=0;i<m;i++)
        for(int j=0;j<n;j++)
            if(h[j]>=process[i]){
                alloc[i]=j;
                h[j]-=process[i];
                break;
            }

    cout<<"\n=== FIRST FIT ===\n";
    cout<<"Process\tSize\tHole\n";
    for(int i=0;i<m;i++){
        cout<<"P"<<i+1<<"\t"<<process[i]<<"\t";
        if(alloc[i]==-1) cout<<"Not Allocated\n";
        else cout<<"Hole "<<alloc[i]+1<<"\n";
    }
}

void bestFit(int holes[], int n, int process[], int m){
    int h[n];
    for(int i=0;i<n;i++) h[i]=holes[i];
    int alloc[m]; fill(alloc,alloc+m,-1);

    for(int i=0;i<m;i++){
        int bestIdx=-1;
        for(int j=0;j<n;j++)
            if(h[j]>=process[i])
                if(bestIdx==-1||h[j]<h[bestIdx])
                    bestIdx=j;
        if(bestIdx!=-1){
            alloc[i]=bestIdx;
            h[bestIdx]-=process[i];
        }
    }

    cout<<"\n=== BEST FIT ===\n";
    cout<<"Process\tSize\tHole\n";
    for(int i=0;i<m;i++){
        cout<<"P"<<i+1<<"\t"<<process[i]<<"\t";
        if(alloc[i]==-1) cout<<"Not Allocated\n";
        else cout<<"Hole "<<alloc[i]+1<<"\n";
    }
}

void worstFit(int holes[], int n, int process[], int m){
    int h[n];
    for(int i=0;i<n;i++) h[i]=holes[i];
    int alloc[m]; fill(alloc,alloc+m,-1);

    for(int i=0;i<m;i++){
        int worstIdx=-1;
        for(int j=0;j<n;j++)
            if(h[j]>=process[i])
                if(worstIdx==-1||h[j]>h[worstIdx])
                    worstIdx=j;
        if(worstIdx!=-1){
            alloc[i]=worstIdx;
            h[worstIdx]-=process[i];
        }
    }

    cout<<"\n=== WORST FIT ===\n";
    cout<<"Process\tSize\tHole\n";
    for(int i=0;i<m;i++){
        cout<<"P"<<i+1<<"\t"<<process[i]<<"\t";
        if(alloc[i]==-1) cout<<"Not Allocated\n";
        else cout<<"Hole "<<alloc[i]+1<<"\n";
    }
}

void nextFit(int holes[], int n, int process[], int m){
    int h[n];
    for(int i=0;i<n;i++) h[i]=holes[i];
    int alloc[m]; fill(alloc,alloc+m,-1);
    int lastPos=0;

    for(int i=0;i<m;i++){
        int j=lastPos, count=0;
        while(count<n){
            if(h[j]>=process[i]){
                alloc[i]=j;
                h[j]-=process[i];
                lastPos=j;
                break;
            }
            j=(j+1)%n;
            count++;
        }
    }

    cout<<"\n=== NEXT FIT ===\n";
    cout<<"Process\tSize\tHole\n";
    for(int i=0;i<m;i++){
        cout<<"P"<<i+1<<"\t"<<process[i]<<"\t";
        if(alloc[i]==-1) cout<<"Not Allocated\n";
        else cout<<"Hole "<<alloc[i]+1<<"\n";
    }
}

int main(){
    int n, m;
    cout<<"Enter number of holes: "; cin>>n;
    int holes[n];
    for(int i=0;i<n;i++){
        cout<<"Hole "<<i+1<<": "; cin>>holes[i];
    }
    cout<<"Enter number of processes: "; cin>>m;
    int process[m];
    for(int i=0;i<m;i++){
        cout<<"Process "<<i+1<<": "; cin>>process[i];
    }

    firstFit(holes,n,process,m);
    bestFit(holes,n,process,m);
    worstFit(holes,n,process,m);
    nextFit(holes,n,process,m);

    return 0;
}
int main(){
    int holes[]   = {100,500,200,300,600};
    int process[] = {212,417,112,426};
    int n=5, m=4;
    firstFit(holes,n,process,m);
}