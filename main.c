#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "print.h"
#include "moves.h"
#include "input.h"
#include "init.h"


void player1(game *gameAddress);
void player2(game *gameAddress);

void playManager(game *gameAddress) {
    if(gameAddress -> p1row == 8) {
        printf("Player 1 won!!!\n");
        return;
    }
    else if(gameAddress -> p2row == 0) {
        printf("Player 2 won!!!\n");
        return;
    }
    else if(gameAddress -> turn == 0) {
        player1(gameAddress);
    }
    else if(gameAddress -> turn == 1) {
        player2(gameAddress);
    }
}

void player1(game *gameAddress){
    printf("Player 1 Walls Remaining: %hd\n", gameAddress -> p1Walls);
    printf("Player 1 turn: ");

    bool success = inputMove(0, gameAddress);
    while(!success) {
        printf("Player 1 turn: ");
        success = inputMove(0, gameAddress);
    }
    
    gameAddress -> turn = 1;
    allowedMoves(gameAddress); // This function saves all the allowed Moves!
    printBoard(gameAddress);
    playManager(gameAddress);
}

void player2(game *gameAddress){
    printf("Player 2 Walls Remaining: %hd\n", gameAddress -> p2Walls);
    printf("Player 2 turn: ");

    bool success = inputMove(1, gameAddress);
    while(!success) {
        printf("Player 2 turn: ");
        success = inputMove(1, gameAddress);
    }
    
    gameAddress -> turn = 0;
    allowedMoves(gameAddress); // This function saves all the allowed Moves!
    printBoard(gameAddress);
    playManager(gameAddress);
}

int main(void) {
    game *gameAddress = initGame();
    allowedMoves(gameAddress);

    printBoard(gameAddress);
    playManager(gameAddress);
    free(gameAddress);
    return 0;
}