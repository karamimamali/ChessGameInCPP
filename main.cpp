#include "jeu.h"
#include <iostream>
using namespace std;

/**
 * @brief Entry point.
 *
 * The project spec interface: display board, then loop reading algebraic moves.
 * Also supports /quit, /resign, /draw, O-O, O-O-O via Jeu::coup().
 *
 * Usage:
 *   ./chess            — interactive
 *   cat game.txt | ./chess  — pipe moves from file
 *   grep -v "^#" game.txt | ./chess  — strip comments first
 */
int main() {
    Jeu monjeu;
    monjeu.affiche();

    bool stop = false;
    do {
        stop = monjeu.coup();
        if (!stop) monjeu.affiche();
    } while (!stop);

    return 0;
}
