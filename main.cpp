#include <iostream>
#include "Board.h"
#include "Move.h"
#include "structures/Stack.h"
#include "structures/LinkedList.h"
using namespace std;

void show(Board& b, int r, int c) {
    Piece* p = b.getPieceAt(r, c);
    cout << "(" << r << "," << c << "): ";
    if (p == nullptr) cout << "empty";
    else cout << "piece, stored pos (" << p->getRow() << "," << p->getCol() << ")";
    cout << endl;
}

int main() {
    Board board;

    LinkedList<int> list;
list.add(1); list.add(2); list.add(3);
cout << list.getCurrent() << endl;   // 3
list.moveBackward(); list.moveBackward();
cout << list.getCurrent() << endl;   // 1
list.moveBackward();                 // stays on 1 (at the head)
cout << list.getCurrent() << endl;   // 1
list.moveForward();
cout << list.getCurrent() << endl;   // 2

list.removeLast();                   // removes 3
list.removeLast();                   // removes 2 (current was on it)
list.removeLast();                   // removes 1, list is now empty
cout << list.getSize() << endl;      // 0

try { list.removeLast(); }
catch (const std::runtime_error& e) { cout << e.what() << endl; }
    return 0;
}