#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

char M[200][4];

char IR[4], R[4];

int IC;

bool C;

struct PCB{

    int TTL;
    int TLL;

    int TTC;
    int LLC;

}pcb;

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

    pcb.TTL = 0;
    pcb.TLL = 0;

    pcb.TTC = 0;
    pcb.LLC = 0;
}

void LOAD(){

    char line[40];

    int m = 0;

    while(fin.getline(line,40)){

        // AMJ CARD
        if(strncmp(line,"$AMJ",4)==0){

            // Read TTL manually
            pcb.TTL =
            (line[9]-'0')*1000 +
            (line[10]-'0')*100 +
            (line[11]-'0')*10 +
            (line[12]-'0');

            // Read TLL manually
            pcb.TLL =
            (line[13]-'0')*1000 +
            (line[14]-'0')*100 +
            (line[15]-'0')*10 +
            (line[16]-'0');

            pcb.TTC = 0;

            pcb.LLC = 0;

            m = 0;
        }

        // DTA CARD
        else if(strncmp(line,"$DTA",4)==0){

            STARTEXECUTION();
        }

        // END CARD
        else if(strncmp(line,"$END",4)==0){

            break;
        }

        // LOAD PROGRAM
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

        pcb.LLC++;

        // Line Limit Exceeded
        if(pcb.LLC > pcb.TLL){

            fout << "ERROR: LINE LIMIT EXCEEDED\n";

            return;
        }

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

        // Time Counter
        pcb.TTC++;

        // Time Limit Exceeded
        if(pcb.TTC > pcb.TTL){

            fout << "ERROR: TIME LIMIT EXCEEDED\n";

            break;
        }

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

            for(int i=0; i<4; i++){

                R[i] = M[loc][i];
            }
        }

        // SR
        else if(IR[0]=='S' && IR[1]=='R'){

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            for(int i=0; i<4; i++){

                M[loc][i] = R[i];
            }
        }

        // CR
        else if(IR[0]=='C' && IR[1]=='R'){

            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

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

            if(C == true){

                IC = loc;
            }
        }

        // H
        else if(IR[0]=='H'){

            MOS();

            break;
        }

        // OPCODE ERROR
        else{

            fout << "ERROR: INVALID OPCODE\n";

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