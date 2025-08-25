#include <iostream>
#include <conio.h>  // Not standard, but works in some compilers
using namespace std;

int main() {
    int key;
    cout << "Press any key to continue...\n";
    key = _getch();   // waits for a single key press
    cout << "You pressed: " << key << endl;
    return 0;
}