#include<iostream>
#include<vector>
using namespace std;

// ============================================================
//                         FIFO
// ============================================================
void fifo(int pages[], int n, int frames){
    vector<int> frame;
    int faults=0, hits=0;

    cout<<"\n=== FIFO ===\n";
    for(int i=0;i<n;i++){
        bool found=false;
        for(int j=0;j<frame.size();j++)
            if(frame[j]==pages[i])
                {found=true; break;}

        if(!found){
            faults++;
            if(frame.size()<frames)
                frame.push_back(pages[i]);
            else{
                frame.erase(frame.begin());
                frame.push_back(pages[i]);
            }
            cout<<"Page "<<pages[i]<<" → FAULT | Frames: ";
        } else {
            hits++;
            cout<<"Page "<<pages[i]<<" → HIT   | Frames: ";
        }
        for(int j=0;j<frame.size();j++) cout<<frame[j]<<" ";
        cout<<"\n";
    }
    cout<<"Faults: "<<faults<<" Hits: "<<hits;
    cout<<" Hit Ratio: "<<(float)hits/n;
    cout<<" Miss Ratio: "<<(float)faults/n<<"\n";
}

// ============================================================
//                          LRU
// ============================================================
void lru(int pages[], int n, int frames){
    vector<int> frame;
    int faults=0, hits=0;

    cout<<"\n=== LRU ===\n";
    for(int i=0;i<n;i++){
        bool found=false;
        for(int j=0;j<frame.size();j++)
            if(frame[j]==pages[i]){
                found=true;
                frame.erase(frame.begin()+j);
                frame.push_back(pages[i]);
                break;
            }

        if(!found){
            faults++;
            if(frame.size()<frames)
                frame.push_back(pages[i]);
            else{
                frame.erase(frame.begin());
                frame.push_back(pages[i]);
            }
            cout<<"Page "<<pages[i]<<" → FAULT | Frames: ";
        } else {
            hits++;
            cout<<"Page "<<pages[i]<<" → HIT   | Frames: ";
        }
        for(int j=0;j<frame.size();j++) cout<<frame[j]<<" ";
        cout<<"\n";
    }
    cout<<"Faults: "<<faults<<" Hits: "<<hits;
    cout<<" Hit Ratio: "<<(float)hits/n;
    cout<<" Miss Ratio: "<<(float)faults/n<<"\n";
}

// ============================================================
//                        OPTIMAL
// ============================================================
void optimal(int pages[], int n, int frames){
    vector<int> frame;
    int faults=0, hits=0;

    cout<<"\n=== OPTIMAL ===\n";
    for(int i=0;i<n;i++){
        bool found=false;
        for(int j=0;j<frame.size();j++)
            if(frame[j]==pages[i])
                {found=true; break;}

        if(!found){
            faults++;
            if(frame.size()<frames){
                frame.push_back(pages[i]);
            } else {
                int replaceIdx=0, farthest=-1;
                for(int j=0;j<frame.size();j++){
                    int nextUse=n;
                    for(int k=i+1;k<n;k++)
                        if(pages[k]==frame[j])
                            {nextUse=k; break;}
                    if(nextUse>farthest)
                        {farthest=nextUse; replaceIdx=j;}
                }
                frame[replaceIdx]=pages[i];
            }
            cout<<"Page "<<pages[i]<<" → FAULT | Frames: ";
        } else {
            hits++;
            cout<<"Page "<<pages[i]<<" → HIT   | Frames: ";
        }
        for(int j=0;j<frame.size();j++) cout<<frame[j]<<" ";
        cout<<"\n";
    }
    cout<<"Faults: "<<faults<<" Hits: "<<hits;
    cout<<" Hit Ratio: "<<(float)hits/n;
    cout<<" Miss Ratio: "<<(float)faults/n<<"\n";
}

// ============================================================
//                          MAIN
// ============================================================
int main(){

    // ============================================
    // HARDCODED VERSION
    // ============================================
    int pages[] = {7,0,1,2,0,3,0,4,2,3,0,3};
    int n       = 12;
    int frames  = 3;

    cout<<"Pages:  7 0 1 2 0 3 0 4 2 3 0 3\n";
    cout<<"Frames: 3\n";

    // ============================================
    // INPUT DRIVEN VERSION — uncomment below
    // ============================================
    // int n, frames;
    // cout<<"Enter number of pages: "; cin>>n;
    // int pages[n];
    // cout<<"Enter page string: ";
    // for(int i=0;i<n;i++) cin>>pages[i];
    // cout<<"Enter frames: "; cin>>frames;
    // ============================================

    fifo(pages, n, frames);
    lru(pages, n, frames);
    optimal(pages, n, frames);

    return 0;
}