#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <vector>
using namespace std;

void spawnApple(int (&mat)[12][30]) {
    int i, j;
    do {
        i = 1 + rand() % 10;
        j = 1 + rand() % 28;
    } while (mat[i][j] != 0); 
    mat[i][j] = 2;
}

void printBoard(int (&mat)[12][30], int &si, int &sj){
    system("cls");
    for(int i=0; i<12; i++){
        for(int j=0; j<30; j++){
            if(mat[i][j] == 1) cout<<"#";
            else if(mat[i][j] == 2) cout<<"@";
            else if(mat[i][j] == 3) cout<<"o";
            else cout<<" ";
        }
        cout<<endl;
    }
}

void snakeMove(int &i, int &j, char &dir){
    if(_kbhit()) {
        char key = _getch();
        if(key == 'w' && dir != 's') dir = 'w';
        if(key == 's' && dir != 'w') dir = 's';
        if(key == 'd' && dir != 'a') dir = 'd';
        if(key == 'a' && dir != 'd') dir = 'a';
    }

    if(dir == 'w') i--;
    if(dir == 's') i++;
    if(dir == 'a') j--;
    if(dir == 'd') j++;
}

void eatApple(int &i, int &j, int (&mat)[12][30]) {
    mat[i][j] = 0;
}

int main() {
    srand(time(0));

    int mat[12][30] = {0};
    for(int i=0; i<12;i++){
        mat[i][0] = 1;
        mat[i][29] = 1;
    }
    for(int i=0; i<30;i++){
        mat[0][i] = 1;
        mat[11][i] = 1;
    }
    spawnApple(mat);

    vector<pair<int, int>> snake;
    int i = 1, j = 1;
    char dir = 'd';

    snake.push_back({i,j});
    mat[i][j] = 3;

    bool running = true;
    
    printBoard(mat,  i, j);
    while(running) {

        snakeMove(i, j, dir);

        bool ateApple = (mat[i][j] == 2);

        if(mat[i][j] == 1 || mat[i][j] == 3) {
            running = false;
        }

        snake.insert(snake.begin(), {i, j});

        if(!ateApple) {
            pair<int, int> tail = snake.back();
            mat[tail.first][tail.second] = 0;
            snake.pop_back();
        } else {
            spawnApple(mat);
        }

        for(const auto& segment : snake){
            mat[segment.first][segment.second] = 3;
        }
        
        printBoard(mat, i, j);
        Sleep(150);
    }

    cout<<"GAME OVER!!";
    return 0;
}