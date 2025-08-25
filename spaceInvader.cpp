#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

struct Bullet {
    int x, y;
    bool active;
    Bullet(int a, int b) : x(a), y(b) {}
};

struct Stars {
    int x, y;
};

struct Aliens {
    int x, y;
};

void clearBoard(int (&mat)[25][40]) {
    for(int i = 1; i < 24; i++){
        for (int j = 1; j < 39; j++){
            mat[i][j] = 0;
        }
    }
}

void printBoard(int (&mat)[25][40]) {
    for(int i = 0; i < 25; i++) {
        for(int j = 0; j < 40; j++) {
            if(mat[i][j] == 1) cout << "|";
            else if(mat[i][j] == 2) cout << "_";
            else if(mat[i][j] == 9) cout << "|";
            else if(mat[i][j] == 8) cout << "i";
            else if(mat[i][j] == 3) cout << "e";
            else if(mat[i][j] == 5) cout << ":";
            else if(mat[i][j] == 6) cout << ".";
            else if(mat[i][j] == 7) cout << "M";
            else cout << " ";
        }
        cout<<endl;
    }
}

void printShip(int (&mat)[25][40], int ship){
    
    mat[23][ship] = 8;
    mat[23][ship + 2] = 8;
    mat[23][ship + 1] = 9;
    mat[22][ship + 1] = 9;
}

void handleInput(int &ship, vector<Bullet> &bullets) {
    if(_kbhit()) {
        char key = _getch();
        if(key == 'a'&& ship > 1) ship--;
        if(key == 'd' && ship < 36) ship++;

        if(key == 's') {
            bullets.push_back(Bullet(ship + 1, 22));
        }
    }
}

void enterStars(vector<Stars> &stars, int count) {
    for(int i = 1; i < count; i++) {
        Stars s;
        s.x = (rand() % 38) + 1;
        s.y = (rand() % 20) + 1;
        stars.push_back(s);
    }
}

void spawnAliens(vector<Aliens> &aliens) {
    Aliens a;
    a.x = rand() % 38 + 1;
    a.y = 1;
    aliens.push_back(a);
}

int main() {
    int mat[25][40] = {0};
    
    for(int i = 0; i < 25; i++) {
        mat[i][0] = 1;
        mat[i][39] = 1;
    }

    for(int i = 0; i < 40; i++) {
        mat[0][i] = 2;
        mat[24][i] = 2;
    }

    int ship = 19, lives = 5, score = 0;
    printShip(mat, ship);
    printBoard(mat);

    vector<Bullet> bullets;
    vector<Stars> stars;
    vector<Aliens> aliens;

    enterStars(stars, 50);

    int spawnCounter = 0;
    int alienSpeed = 0;

    while(lives > 0) {
        handleInput(ship, bullets);
        
        spawnCounter++;
        if(spawnCounter > 15) {
            spawnAliens(aliens);
            spawnCounter = 0;
        }

        for(auto &b : bullets) {
            b.y--;
        }

        alienSpeed++;
        if(alienSpeed > 5){
            for(auto it = aliens.begin(); it != aliens.end(); ++it) {
                it -> y++;
                if(it -> y > 23) {
                    aliens.erase(it);
                    lives--;
                }
            }
        }

        bullets.erase(
            remove_if(bullets.begin(), bullets.end(), [&](Bullet &b){
                if(b.y <= 1) {
                    return true;
                }

                for(auto it = aliens.begin(); it != aliens.end(); ++it) {
                    if(b.x == it->x && b.y == it->y) {
                        score++;
                        aliens.erase(it);
                        return true;
                    }
                }

                return false;
            }),
            bullets.end()
        );

        for(auto &s : stars) {
            s.y++;
            if(s.y > 23) {
                s.y = 1;
                s.x = (rand() % 38) + 1;
            }
        }

        system("cls");
        clearBoard(mat);

        for(auto &b : bullets) {
            mat[b.y][b.x] = 5;
        }

        for(auto &s : stars) {
            mat[s.y][s.x] = 6;
        }

        for(auto &a : aliens) {
            mat[a.y][a.x] = 7;
        }

        printShip(mat, ship);
        printBoard(mat);
        cout << "Lives : " << lives << endl;
        cout << "Scores : " << score << endl;

        Sleep(200);
    }
    return 0;
}