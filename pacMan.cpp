#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
using namespace std;

class pacMan {
public: 
    int x, y;
    bool pac;
    char dir;
    void moveMan(int (&mat)[30][60], int &X, int &Y) {
        if(_kbhit()) {
            char key = _getch();
            if(key == 'w' && mat[Y - 1][X] != 1) Y--;
            if(key == 's' && mat[Y + 1][X] != 1) Y++;
            if(key == 'a' && mat[Y][X - 1] != 1) {
                dir = 'l'; 
                X--;
            }
            if(key == 'd' && mat[Y][X + 1] != 1) {
                dir = 'r';
                X++;
            }
        }
    }
};

class ghost {
public : 
    int x, y, dir, prevTile;
    void ghostMove(int (&mat)[30][60]) {
        int dx[4] = {-1,0,1,0}; //up, right, down, left
        int dy[4] = {0,1,0,-1};

        mat[y][x] = prevTile;

        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if(nx >= 60 || nx < 0 || ny >= 30 || ny < 0 || mat[ny][nx] == 1 ) {
            int newDir;
            do {
                newDir = rand() % 4;
                nx = x + dx[newDir];
                ny = y + dy[newDir];
            } while(nx < 0 || nx >= 60 || ny < 0 || ny >= 30 || mat[ny][nx] == 1);
            dir = newDir;
        }

        prevTile = mat[ny][nx];
        x = nx;
        y = ny;

        mat[y][x] = 4;
    }
};

void printBoard(int (&mat)[30][60], pacMan pm) {
    for(int i = 0; i < 30; i++) {
        for(int j =0 ; j < 60; j++) {
            if(i == pm.y && j == pm.x) {
                if(pm.pac) cout << "O";
                else {
                    if(pm.dir == 'l') cout << ")";
                    else cout << "(";
                }
            }
            else if(mat[i][j] == 1) cout << "#"; 
            else if(mat[i][j] == 9) cout << ".";
            else if(mat[i][j] == 4) cout << "G";
            else cout << " ";
        }
        cout << "\n";
    }
}

void createMaze(int (&mat)[30][60]) {
    for(int i = 0; i< 30; i++) {
        mat[i][0] = 1;
        mat[i][59] = 1;
    }

    for(int i = 0; i < 60; i++) {
        mat[0][i] = 1;
        mat[29][i] = 1;
    }

    for(int i = 0; i < 15; i++) {
        mat[5][i] = mat[8][i] = mat[5][59 - i] = mat[8][59 - i] = mat[24][i] = mat[21][i] = mat[21][59 - i] = mat[24][59 - i] = mat[12][21 - i] = mat[12][38 + i] = mat[17][21 - i] = mat[17][38 + i] = 1;
        mat[14][21 - i] = 1;
        mat[14][38 + i] = 1;
    }

    for(int i = 0; i < 4; i++) {
        mat[5 + i][14] = 1;
        mat[21 + i][14] = 1;
        mat[5 + i][45] = 1;
        mat[21 + i][45] = 1;
    }

    for(int i = 0; i < 8; i++) {
        mat[3][5 + i] = 1;
        mat[3][54 - i] = 1;
        mat[26][5 + i] = 1;
        mat[26][54 - i] = 1;
    }

    for(int i = 0; i < 20; i++) {
        mat[2][20 + i] = mat[27][20 + i] = 1;
    }

    for(int i =0; i < 7; i++) mat[3 + i][30] = mat[27 - i][30] = 1;
    for(int i = 0; i < 7; i++) mat[5 + i][21] = mat[24 - i][21] = mat[5 + i][38] = mat[24 - i][38] = 1;

    // Zig-zag barrier across the middle

    // Cross in the exact center
    for(int i = 12; i <= 18; i++) mat[i][30] = 1;
    for(int j = 25; j <= 35; j++) mat[15][j] = 1;

    for(int i = 1; i < 29; i++) {
        for(int j = 1; j < 59; j++) {
            if(mat[i][j] == 0 && j % 2 == 0) {
                if(i == 6 || i == 7 || i==22 || i==23){
                    if(j > 14 && j < 45) {
                        mat[i][j] = 9;
                    } else mat[i][j] = 0;
                } else mat[i][j] = 9;       
            }
        }
    }

    // Random vertical lines near sides
}

int main() {

    srand(time(0));

    int mat[30][60] = {0};
    pacMan pm;
    pm.x = 1, pm.y = 1;
    pm.dir = 'r';
    createMaze(mat);

    pm.pac = false;

    ghost g1;
    g1.x = 30;
    g1.y = 15;
    g1.dir = 0;
    g1.prevTile = mat[g1.y][g1.x];

    while(true) {
        pm.moveMan(mat, pm.x, pm.y);
        // g1.ghostMove(mat);

        if(pm.pac) pm.pac = false;
        else pm.pac = true;

        if(mat[pm.y][pm.x] == 9) {
            mat[pm.y][pm.x] = 0;
        }
        
        system("cls");

        printBoard(mat,pm);

        Sleep(100);
    }
    return 0;
}