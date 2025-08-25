#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

void clearBoard(int (&mat)[13][31]) {
    for(int i = 1; i < 12; i++) {
        for(int j = 1; j < 30; j++) {
            mat[i][j] = 0; 
        }
    }
}

void printBoard(int (&mat)[13][31]){
    for(int i = 0; i< 13; i++){
        for(int j = 0; j < 31; j++){
            if(mat[i][j] == 1) cout<<"|";
            else if(mat[i][j] == -1) cout<<"=";
            else if(mat[i][j] == 9) cout<<"|";
            else if(mat[i][j] == 8) cout<<"|";
            else if(mat[i][j] == 5) cout<<"o";
            else cout<<" ";
        }
        cout<<endl;
    }
}

void displayScore(int s1, int s2){
    cout<<"Player 1 score: "<<s1<<endl;
    cout<<"Player 2 score: "<<s2<<endl;
}

void handleInput(int &paddle1, int &paddle2) {
    if (_kbhit()) {
        int key = _getch();

        if (key == 'w' && paddle1 > 1) paddle1--;
        if (key == 's' && paddle1 < 8) paddle1++;

        if (key == 'j' && paddle2 > 1) paddle2--;
        if (key == 'm' && paddle2 < 8) paddle2++;
    }
}

void drawPaddles(int (&mat)[13][31], int paddle1, int paddle2){
    int size = 4;
    for(int i = 0; i < size; i++){
        if(i + paddle1 < 13) {
            mat[i + paddle1][1] = 9;
        }
    }

    for(int i = 0; i < size; i++){
        if(i + paddle2 < 13) {
            mat[i + paddle2][29] = 8;
        }
    }
}

int main() {
    int play1 = 0;
    int play2 = 0;
    int mat[13][31] = {0};
    int paddle1 = 4, paddle2 = 4;
    int ballX = 15, ballY = 6;
    int dx = 1, dy = -1;

    for(int i = 0; i< 13; i++) {
        mat[i][0] = 1;
        mat[i][30] = 1;
    }

    for(int i = 0; i< 31; i++) {
        mat[0][i] = -1;
        mat[12][i] = -1;
    }

    for(int i = 1; i< 12; i++) {
        mat[i][15] = 1;
    }

    drawPaddles(mat, paddle1, paddle2);
    while(true) {
        handleInput(paddle1, paddle2);

        clearBoard(mat);  
        for(int i = 1; i < 12; i++) {
            mat[i][15] = 1;
        }   

        drawPaddles(mat, paddle1, paddle2);

        ballX += dx;
        ballY += dy;

        if(ballY <= 1 || ballY >= 11) {
            dy = -dy;
        }

        if(ballX == 2 && ballY >= paddle1 && ballY < paddle1 + 4) {
            dx = 1;    
        }

        if(ballX == 28 && ballY >= paddle2 && ballY < paddle2 + 4) {
            dx = -1;
        }

        if(ballX <= 0) {
            play2++;
            ballX = 15;
            ballY = 6;
            dx = 1;
            dy = 1;
        }

        if(ballX >= 30) {
            play1++;
            ballX = 15;
            ballY = 6;
            dx = -1;
            dy = 1;
        }

        system("cls"); 
        
        mat[ballY][ballX] = 5;
        printBoard(mat);
        displayScore(play1, play2);
        Sleep(50);
    }

    cout<<"GAME OVER!!"<<endl;
    return 0;
}