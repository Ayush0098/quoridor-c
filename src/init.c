#include <stdio.h>
#include <stdlib.h>
#include "init.h"


game* initGame() {
    game *GameStatus = calloc(1, sizeof(game));
    if(GameStatus == NULL) {
        printf("Not enough memory!\n");
        exit(1);
    }
    GameStatus -> p1row = 0;
    GameStatus -> p1col = 4;
    GameStatus -> p1Walls = 10;
    GameStatus -> p2row = 8;
    GameStatus -> p2col = 4;
    GameStatus -> p2Walls = 10;
    GameStatus -> turn = 0;

    return GameStatus;
}