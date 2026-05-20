#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

char M[400][4];

char IR[4], R[4];

int IC;

bool C;

// Page Table
int PTR[10];

ifstream fin("input.txt");
ofstream fout("output.txt");

void LOAD();
void STARTEXECUTION();
void EXECUTEUSERPROGRAM();
void MOS();
void LOADBUFFER();

void LOADBUFFER(){

    for(int i=0; i<400; i++){

        for(int j=0; j<4; j++){

            M[i][j] = '\0';
        }
    }

    for(int i=0; i<4; i++){

        IR[i] = '\0';

        R[i] = '\0';
    }

    for(int i=0; i<10; i++){

        PTR[i] = -1;
    }

    IC = 0;

    C = false;
}

int addressMap(int VA){

    int page = VA / 10;

    int offset = VA % 10;

    int frame = PTR[page];

    int RA = frame * 10 + offset;

    return RA;
}

void LOAD(){

    char line[40];

    int m = 0;

    int page = 0;

    while(fin.getline(line,40)){

        if(strncmp(line,"$AMJ",4)==0){

            // page table initialization
            PTR[0] = 5;

            PTR[1] = 8;

            PTR[2] = 12;

            page = 0;

            m = PTR[page] * 10;
        }

        else if(strncmp(line,"$DTA",4)==0){

            STARTEXECUTION();
        }

        else if(strncmp(line,"$END",4)==0){

            break;
        }

        else{

            int k = 0;

            for(int i=0; line[i]!='\0'; i++){

                M[m][k] = line[i];

                k++;

                if(k == 4){

                    k = 0;

                    m++;

                    // move to next page after 10 words
                    if(m % 10 == 0){

                        page++;

                        m = PTR[page] * 10;
                    }
                }
            }

            // for H instruction
            if(k != 0){

                m++;
            }
        }
    }
}

void STARTEXECUTION(){

    IC = 0;

    EXECUTEUSERPROGRAM();
}

void MOS(){

    int VA = (IR[2]-'0')*10 + (IR[3]-'0');

    int RA = addressMap(VA);

    // GD
    if(IR[0]=='G' && IR[1]=='D'){

        char data[40];

        fin.getline(data,40);

        int k = 0;

        for(int i=0; data[i]!='\0'; i++){

            M[RA][k] = data[i];

            k++;

            if(k == 4){

                k = 0;

                RA++;
            }
        }
    }

    // PD
    else if(IR[0]=='P' && IR[1]=='D'){

        for(int i=RA; i<RA+10; i++){

            for(int j=0; j<4; j++){

                if(M[i][j]=='\0'){

                    break;
                }

                fout << M[i][j];
            }
        }

        fout << endl;
    }

    // H
    else if(IR[0]=='H'){

        fout << "Program Halted\n";
    }
}

void EXECUTEUSERPROGRAM(){

    while(true){

        int RAIC = addressMap(IC);

        // FETCH
        for(int i=0; i<4; i++){

            IR[i] = M[RAIC][i];
        }

        IC++;

        // GD
        if(IR[0]=='G' && IR[1]=='D'){

            MOS();
        }

        // PD
        else if(IR[0]=='P' && IR[1]=='D'){

            MOS();
        }

        // LR
        else if(IR[0]=='L' && IR[1]=='R'){

            int VA = (IR[2]-'0')*10 + (IR[3]-'0');

            int RA = addressMap(VA);

            for(int i=0; i<4; i++){

                R[i] = M[RA][i];
            }
        }

        // SR
        else if(IR[0]=='S' && IR[1]=='R'){

            int VA = (IR[2]-'0')*10 + (IR[3]-'0');

            int RA = addressMap(VA);

            for(int i=0; i<4; i++){

                M[RA][i] = R[i];
            }
        }

        // CR
        else if(IR[0]=='C' && IR[1]=='R'){

            int VA = (IR[2]-'0')*10 + (IR[3]-'0');

            int RA = addressMap(VA);

            C = true;

            for(int i=0; i<4; i++){

                if(R[i] != M[RA][i]){

                    C = false;

                    break;
                }
            }
        }

        // BT
        else if(IR[0]=='B' && IR[1]=='T'){

            int VA = (IR[2]-'0')*10 + (IR[3]-'0');

            if(C == true){

                IC = VA;
            }
        }

        // H
        else if(IR[0]=='H'){

            MOS();

            break;
        }
    }
}

int main(){

    LOADBUFFER();

    LOAD();

    fin.close();

    fout.close();

    return 0;
}
/*
$AMJ
GD10
PD10
H
$DTA
HELLO
$END
*/