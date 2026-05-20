#include<iostream>
using namespace std;

// ======================================================
// PAGING FUNCTION
// ======================================================
void paging(int pageSize,
            int numPages,
            int pageTable[],
            int logicalAddr){

    // Calculate Page Number
    int pageNum =
        logicalAddr / pageSize;

    // Calculate Offset
    int offset =
        logicalAddr % pageSize;

    cout << "\n===== PAGING =====\n";

    cout << "Logical Address = "
         << logicalAddr << endl;

    cout << "Page Number = "
         << logicalAddr
         << " / "
         << pageSize
         << " = "
         << pageNum
         << endl;

    cout << "Offset = "
         << logicalAddr
         << " % "
         << pageSize
         << " = "
         << offset
         << endl;

    // Check Valid Page
    if(pageNum >= numPages){

        cout << "Invalid Address\n";

        return;
    }

    // Find Frame Number
    int frameNum =
        pageTable[pageNum];

    // Calculate Physical Address
    int physicalAddress =
        frameNum * pageSize + offset;

    cout << "Frame Number = "
         << frameNum
         << endl;

    cout << "Physical Address = "
         << frameNum
         << " * "
         << pageSize
         << " + "
         << offset
         << " = "
         << physicalAddress
         << endl;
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

    int pageTable[] = {5, 2, 8, 1};

    int logicalAddr = 250;

    cout << "HARDCODED INPUT\n";

    cout << "Page Size = "
         << pageSize
         << endl;

    cout << "Number of Pages = "
         << numPages
         << endl;

    cout << "Page Table = ";

    for(int i = 0; i < numPages; i++){

        cout << pageTable[i]
             << " ";
    }

    cout << "\nLogical Address = "
         << logicalAddr
         << endl;

    paging(pageSize,
           numPages,
           pageTable,
           logicalAddr);

    // ==================================================
    // INPUT DRIVEN VERSION
    // ==================================================
    /*
    int pageSize;

    int numPages;

    cout << "Enter Page Size: ";
    cin >> pageSize;

    cout << "Enter Number of Pages: ";
    cin >> numPages;

    int pageTable[numPages];

    for(int i = 0; i < numPages; i++){

        cout << "Page "
             << i
             << " -> ";

        cin >> pageTable[i];
    }

    int logicalAddr;

    cout << "Enter Logical Address: ";
    cin >> logicalAddr;

    paging(pageSize,
           numPages,
           pageTable,
           logicalAddr);
    */

    return 0;
}
