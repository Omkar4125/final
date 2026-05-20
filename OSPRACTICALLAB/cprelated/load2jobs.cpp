#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

char M[200][4];

ifstream fin("input.txt");

void LOAD();
void clearBuffer();
void displayMemory(int m);

void clearBuffer(){

    for(int i=0; i<200; i++){

        for(int j=0; j<4; j++){

            M[i][j] = '\0';
        }
    }
}

void displayMemory(int m){

    cout << "\nMEMORY CONTENTS:\n";

    for(int i=0; i<m; i++){

        cout << i << " : ";

        for(int j=0; j<4; j++){

            if(M[i][j] == '\0'){

                cout << " ";
            }

            else{

                cout << M[i][j];
            }
        }

        cout << endl;
    }
}

void LOAD(){

    char line[40];

    int m = 0;

    while(fin.getline(line,40)){

        // START OF PROGRAM
        if(strncmp(line,"$AMJ",4)==0){

            cout << "\nNEW PROGRAM CARD FOUND\n";

            m = 0;
        }

        // DATA CARD
        else if(strncmp(line,"$DTA",4)==0){

            cout << "DATA CARD FOUND\n";
        }

        // END CARD
        else if(strncmp(line,"$END",4)==0){

            cout << "PROGRAM ENDED\n";

            // DISPLAY MEMORY
            displayMemory(m);

            // CLEAR MEMORY
            clearBuffer();

            cout << "\nMEMORY CLEARED\n";
        }

        // LOAD PROGRAM INTO MEMORY
        else{

            int k = 0;

            for(int i=0; line[i] != '\0'; i++){

                M[m][k] = line[i];

                k++;

                if(k == 4){

                    k = 0;

                    m++;
                }
            }

            // FOR H INSTRUCTION
            if(k != 0){

                m++;
            }
        }
    }
}

int main(){

    clearBuffer();

    LOAD();

    fin.close();

    return 0;
}

/*

INPUT.TXT

$AMJ
GD10
PD10
H
$DTA
HELLO
$END

$AMJ
GD20
PD20
H
$DTA
WORLD
$END
*/