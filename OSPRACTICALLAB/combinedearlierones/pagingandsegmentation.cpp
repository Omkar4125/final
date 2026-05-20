#include<bits/stdc++.h>
using namespace std;

// ======================================================
// PAGING FUNCTION
// ======================================================
void paging(int pageSize,
            int numPages,
            int pageTable[],
            int logicalAddr){

    int pageNum =
        logicalAddr / pageSize;

    int offset =
        logicalAddr % pageSize;

    cout<<"\n===== PAGING =====\n";

    cout<<"Logical Address = "
        <<logicalAddr<<"\n";

    cout<<"Page Number = "
        <<logicalAddr<<" / "
        <<pageSize<<" = "
        <<pageNum<<"\n";

    cout<<"Offset = "
        <<logicalAddr<<" % "
        <<pageSize<<" = "
        <<offset<<"\n";

    if(pageNum >= numPages){

        cout<<"Invalid Address\n";
        return;
    }

    int frameNum =
        pageTable[pageNum];

    int physicalAddress =
        frameNum * pageSize + offset;

    cout<<"Frame Number = "
        <<frameNum<<"\n";

    cout<<"Physical Address = "
        <<frameNum<<" * "
        <<pageSize<<" + "
        <<offset<<" = "
        <<physicalAddress<<"\n";
}

// ======================================================
// SEGMENTATION FUNCTION
// ======================================================
void segmentation(int numSegments,
                  int base[],
                  int limit[],
                  int segNum,
                  int offset){

    cout<<"\n===== SEGMENTATION =====\n";

    if(segNum >= numSegments || segNum < 0){

        cout<<"Invalid Segment Number\n";
        return;
    }

    if(offset >= limit[segNum] || offset < 0){

        cout<<"Segmentation Fault\n";
        return;
    }

    int physicalAddress =
        base[segNum] + offset;

    cout<<"Segment Number = "
        <<segNum<<"\n";

    cout<<"Offset = "
        <<offset<<"\n";

    cout<<"Base = "
        <<base[segNum]<<"\n";

    cout<<"Limit = "
        <<limit[segNum]<<"\n";

    cout<<"Physical Address = "
        <<base[segNum]
        <<" + "
        <<offset
        <<" = "
        <<physicalAddress
        <<"\n";
}

// ======================================================
// MAIN
// ======================================================
int main(){

    // ==================================================
    // PAGING HARDCODED
    // ==================================================

    int pageSize = 100;

    int numPages = 4;

    int pageTable[] = {5,2,8,1};

    int logicalAddr = 250;

    paging(pageSize,
           numPages,
           pageTable,
           logicalAddr);

    /*
    // ==================================================
    // PAGING INPUT DRIVEN
    // ==================================================

    int pageSize,numPages;

    cout<<"Enter Page Size: ";
    cin>>pageSize;

    cout<<"Enter Number of Pages: ";
    cin>>numPages;

    int pageTable[numPages];

    for(int i=0;i<numPages;i++){

        cout<<"Page "<<i<<" -> ";
        cin>>pageTable[i];
    }

    int logicalAddr;

    cout<<"Enter Logical Address: ";
    cin>>logicalAddr;

    paging(pageSize,
           numPages,
           pageTable,
           logicalAddr);
    */


    // ==================================================
    // SEGMENTATION HARDCODED
    // ==================================================

    int numSegments = 3;

    int base[] = {1000,2000,5000};

    int limit[] = {400,300,200};

    int segNum = 1;

    int offset = 120;

    segmentation(numSegments,
                 base,
                 limit,
                 segNum,
                 offset);

    /*
    // ==================================================
    // SEGMENTATION INPUT DRIVEN
    // ==================================================

    int numSegments;

    cout<<"Enter Number of Segments: ";
    cin>>numSegments;

    int base[numSegments];

    int limit[numSegments];

    for(int i=0;i<numSegments;i++){

        cout<<"Segment "<<i<<"\n";

        cout<<"Base : ";
        cin>>base[i];

        cout<<"Limit : ";
        cin>>limit[i];
    }

    int segNum,offset;

    cout<<"Enter Segment Number: ";
    cin>>segNum;

    cout<<"Enter Offset: ";
    cin>>offset;

    segmentation(numSegments,
                 base,
                 limit,
                 segNum,
                 offset);
    */

    return 0;
}