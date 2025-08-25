#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

void printBoard(int (&mat)[15][35]) {
    for(int i = 0; i< 15; i++){
        for(int j = 0; j < 35; j++) {
            if(mat[i][j] == 1) cout<< "#";
            else if(mat[i][j] == 9) cout << "_";
            else if(mat[i][j] == 2) cout << "o";
            else if(mat[i][j] == 5) cout << "=";
            else cout << " ";
        }
        cout << "\n";
    }
}

void printPaddle(int (&mat)[15][35], int paddle) {
    for(int j = 1; j < 34; j++) {
        mat[12][j] = 0;
    }
    for(int i = 0; i < 7; i++) {
        mat[12][i + paddle] = 9;
    }
}

void bricks(int (&mat)[15][35]) {
    for(int i = 1; i < 5; i+= 2) {
        for(int j = 2 ; j < 33; j += 2){
            mat[i][j] = 5; 
        }
    }
    for(int i = 2; i < 5; i+= 2) {
        for(int j = 1 ; j < 33; j += 2){
            mat[i][j] = 5; 
        }
    }

}

void movePaddle(int &paddle) {
    if(_kbhit()) {
        char key = _getch();
        if(key == 'a' && paddle > 1) paddle--;
        if(key == 'd' && paddle < 27) paddle++;
    }
}
int main() {
    int mat[15][35] = {0}, paddle = 14, ballX = 14, ballY = 11, dx = 1, dy = 1, lives = 5, score = 0;
    for(int i = 0; i < 15; i++) {
        mat[i][0] = 1;
        mat[i][34] = 1;
    }
    for(int i = 0; i < 35; i++) {
        mat[0][i] = 1;
        // mat[14][i] = 1;
    }

    bricks(mat);
    
    while(lives > 0){
        movePaddle(paddle);
        
        mat[ballY][ballX] = 0;
        ballX += dx;
        ballY += dy;

        if(ballX == 1 || ballX == 33) {
            dx = -dx;
        }

        if(ballY == 1) dy = -dy;
        if(ballY == 12 && ballX >= paddle && ballX <= paddle + 6) dy = -dy;

        if(mat[ballY][ballX] == 5) {
            mat[ballY][ballX] = 0;
            score++;
            dy = -dy;
        }

        if(ballY >= 13) {
            lives--;
            ballX = paddle; 
            ballY = 11;
            dx = 1;
            dy = 1;
        }

        system("cls");

        mat[ballY][ballX] = 2;
        
        printPaddle(mat, paddle);
        printBoard(mat);

        cout << "Lives: " << lives << endl;

        Sleep(50);
    }

    cout << "=====================\n";
    cout << "     GAME OVER!      \n";
    cout << "=====================\n";
    cout << "You lost all lives.\n";
    cout << "Press any key to exit...\n";
    return 0;
}