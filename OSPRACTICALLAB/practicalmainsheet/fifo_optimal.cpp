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

        for(int j=0;j<frame.size();j++){

            if(frame[j]==pages[i]){

                found=true;

                break;
            }
        }

        if(!found){

            faults++;

            if(frame.size()<frames){

                frame.push_back(pages[i]);
            }

            else{

                frame.erase(frame.begin());

                frame.push_back(pages[i]);
            }

            cout<<"Page "<<pages[i]<<" -> FAULT | Frames: ";
        }

        else{

            hits++;

            cout<<"Page "<<pages[i]<<" -> HIT   | Frames: ";
        }

        for(int j=0;j<frame.size();j++)
            cout<<frame[j]<<" ";

        cout<<endl;
    }

    cout<<"Faults: "<<faults<<endl;

    cout<<"Hits: "<<hits<<endl;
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

        for(int j=0;j<frame.size();j++){

            if(frame[j]==pages[i]){

                found=true;

                break;
            }
        }

        if(!found){

            faults++;

            if(frame.size()<frames){

                frame.push_back(pages[i]);
            }

            else{

                int replaceIdx=0;

                int farthest=-1;

                for(int j=0;j<frame.size();j++){

                    int nextUse=n;

                    for(int k=i+1;k<n;k++){

                        if(pages[k]==frame[j]){

                            nextUse=k;

                            break;
                        }
                    }

                    if(nextUse>farthest){

                        farthest=nextUse;

                        replaceIdx=j;
                    }
                }

                frame[replaceIdx]=pages[i];
            }

            cout<<"Page "<<pages[i]<<" -> FAULT | Frames: ";
        }

        else{

            hits++;

            cout<<"Page "<<pages[i]<<" -> HIT   | Frames: ";
        }

        for(int j=0;j<frame.size();j++)
            cout<<frame[j]<<" ";

        cout<<endl;
    }

    cout<<"Faults: "<<faults<<endl;

    cout<<"Hits: "<<hits<<endl;
}

// ============================================================
//                           MAIN
// ============================================================
int main(){

    int pages[]={7,0,1,2,0,3,0,4,2,3,0,3};

    int n=12;

    int frames=3;

    fifo(pages,n,frames);

    optimal(pages,n,frames);

    return 0;
}