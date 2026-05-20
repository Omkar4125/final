#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

char M[200][4];

char IR[4], R[4];

int IC;

bool C;

ifstream fin("input.txt");
ofstream fout("output.txt");

void LOAD();
void STARTEXECUTION();
void EXECUTEUSERPROGRAM();
void MOS();
void LOADBUFFER();

void LOADBUFFER(){

    for(int i=0; i<200; i++){

        for(int j=0; j<4; j++){

            M[i][j] = '\0';
        }
    }

    for(int i=0; i<4; i++){

        IR[i] = '\0';

        R[i] = '\0';
    }

    IC = 0;

    C = false;
}

void LOAD(){

    char line[40];

    int m = 0;

    while(fin.getline(line,40)){

        if(strncmp(line,"$AMJ",4)==0){

            m = 0;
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

    int loc = (IR[2]-'0')*10 + (IR[3]-'0');

    // operand error
    if(loc >= 200){

        fout << "ERROR: INVALID OPERAND\n";

        return;
    }

    // GD
    if(IR[0]=='G' && IR[1]=='D'){

        char data[40];

        fin.getline(data,40);

        int k = 0;

        for(int i=0; data[i]!='\0'; i++){

            M[loc][k] = data[i];

            k++;

            if(k == 4){

                k = 0;

                loc++;
            }
        }
    }

    // PD
    else if(IR[0]=='P' && IR[1]=='D'){

        for(int i=loc; i<loc+10; i++){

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

        // FETCH
        for(int i=0; i<4; i++){

            IR[i] = M[IC][i];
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

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            if(loc >= 200){

                fout << "ERROR: INVALID OPERAND\n";

                break;
            }

            for(int i=0; i<4; i++){

                R[i] = M[loc][i];
            }
        }

        // SR
        else if(IR[0]=='S' && IR[1]=='R'){

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            if(loc >= 200){

                fout << "ERROR: INVALID OPERAND\n";

                break;
            }

            for(int i=0; i<4; i++){

                M[loc][i] = R[i];
            }
        }

        // CR
        else if(IR[0]=='C' && IR[1]=='R'){

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            if(loc >= 200){

                fout << "ERROR: INVALID OPERAND\n";

                break;
            }

            C = true;

            for(int i=0; i<4; i++){

                if(R[i] != M[loc][i]){

                    C = false;

                    break;
                }
            }
        }

        // BT
        else if(IR[0]=='B' && IR[1]=='T'){

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            if(loc >= 200){

                fout << "ERROR: INVALID OPERAND\n";

                break;
            }

            if(C == true){

                IC = loc;
            }
        }

        // H
        else if(IR[0]=='H'){

            MOS();

            break;
        }

        // ERROR
        else{

            fout << "ERROR: INVALID INSTRUCTION\n";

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
AB10
H
$DTA
HELLO
$END
*/