#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 20
#define MAX_PLAYERS 4

#define BOARD_FILE "C:/xampp/cgi-bin/board.txt"
#define STATE_FILE "C:/xampp/cgi-bin/state.txt"

void initBoard() {
    int temp[SIZE] = {
        1,1,2,2,3,3,4,4,5,5,
        6,6,7,7,8,8,9,9,
        10,11
    };

    for(int i=0;i<SIZE;i++) {
        int j = rand() % SIZE;
        int t = temp[i];
        temp[i] = temp[j];
        temp[j] = t;
    }

    FILE *f = fopen(BOARD_FILE,"w");
    for(int i=0;i<SIZE;i++) fprintf(f,"%d ",temp[i]);
    fclose(f);
}

void loadBoard(int board[]) {
    FILE *f = fopen(BOARD_FILE,"r");
    for(int i=0;i<SIZE;i++) fscanf(f,"%d",&board[i]);
    fclose(f);
}

void saveState(int last,int player,int scores[],int totalPlayers) {
    FILE *f = fopen(STATE_FILE,"w");
    fprintf(f,"%d %d %d ",last,player,totalPlayers);
    for(int i=0;i<totalPlayers;i++) fprintf(f,"%d ",scores[i]);
    fclose(f);
}

void loadState(int *last,int *player,int scores[],int *totalPlayers) {
    FILE *f = fopen(STATE_FILE,"r");

    if(f==NULL){
        *last=-1;
        *player=0;
        *totalPlayers=2;
        for(int i=0;i<MAX_PLAYERS;i++) scores[i]=0;
        return;
    }

    fscanf(f,"%d %d %d",last,player,totalPlayers);
    for(int i=0;i<*totalPlayers;i++) fscanf(f,"%d",&scores[i]);

    fclose(f);
}

int main() {

    printf("Content-Type: application/json\n\n");

    int board[SIZE];
    int last, player, totalPlayers = 2;
    int scores[MAX_PLAYERS];

    char *query = getenv("QUERY_STRING");

    int index = 0;

    // 🔥 HANDLE RESET
    if(query && strstr(query,"reset=1")) {
        sscanf(query,"reset=1&players=%d",&totalPlayers);

        remove(BOARD_FILE);
        remove(STATE_FILE);

        initBoard();

        for(int i=0;i<MAX_PLAYERS;i++) scores[i]=0;

        saveState(-1,0,scores,totalPlayers);
    }

    // 🔥 HANDLE NORMAL CLICK
    if(query && strstr(query,"card=")) {
        sscanf(query,"card=%d",&index);
    }

    loadBoard(board);
    loadState(&last,&player,scores,&totalPlayers);

    int value = board[index];
    int match = 0;
    char msg[100] = "";

    if(last==-1){
        last=index;
    } else {
        if(board[last]==board[index] && last!=index){
            match=1;
            scores[player]++;   // ✅ FIXED
            sprintf(msg,"Match!");
        } else {
            player = (player + 1) % totalPlayers;
            sprintf(msg,"Wrong!");
        }
        last=-1;
    }

    saveState(last,player,scores,totalPlayers);

    char status[200]="";
    sprintf(status,"Player %d",player+1);

    for(int i=0;i<totalPlayers;i++){
        char temp[20];
        sprintf(temp,"| Player %d: %d",i+1,scores[i]);
        strcat(status,temp);
    }

    printf("{\"value\":%d,\"match\":%d,\"status\":\"%s\",\"msg\":\"%s\"}",
           value,match,status,msg);

    return 0;
}