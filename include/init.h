#ifndef INIT_H
#define INIT_H
#include <stdbool.h>

typedef struct {
    bool hwall[9][9];
    bool vwall[9][9];
    bool wallCenter[8][8];
    
    short p1row;
    short p1col;
    short p1Walls;
    short p2row;
    short p2col;
    short p2Walls;
    bool turn;

    //     0        1      2      3         4          5      6         7            8       9        10          11
    // Double Up; Up-Left; Up; Up-Right; double left; left; right; double right; down left; down; down-right; double down
    short allowedMoves[12][2];

} game;

game* initGame();

#endif