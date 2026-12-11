#include "moves.h"
#include "init.h"

void allowedMoves(game* gameAddress) {
    for(int i = 0; i < 12; i++) {
        gameAddress -> allowedMoves[i][0] = -1;
        gameAddress -> allowedMoves[i][1] = -1;

    }
    
    bool turn = gameAddress -> turn;
    short cpRow;
    short cpCol; // current player
    short npRow;
    short npCol; // next player
    if(turn == 0) {
        cpRow = gameAddress -> p1row;
        cpCol = gameAddress -> p1col;
        npRow = gameAddress -> p2row;
        npCol = gameAddress -> p2col;
    }
    else if(turn == 1) {
        cpRow = gameAddress -> p2row;
        cpCol = gameAddress -> p2col;
        npRow = gameAddress -> p1row;
        npCol = gameAddress -> p1col;
    }

    // Up
    if((cpRow < 8) && !((npRow == cpRow + 1) && (npCol == cpCol)) && (gameAddress -> hwall[cpRow+1][cpCol] != 1)) {
        gameAddress -> allowedMoves[2][0] = cpRow+1;
        gameAddress -> allowedMoves[2][1] = cpCol;
    }
    else if((cpRow < 8) && (npRow == cpRow + 1) && (npCol == cpCol) && (gameAddress -> hwall[cpRow+1][cpCol] != 1)) {
        if((cpRow < 7) && gameAddress -> hwall[cpRow+2][cpCol] != 1) {
            // UP JUMP
            gameAddress -> allowedMoves[0][0] = cpRow+2;
            gameAddress -> allowedMoves[0][1] = cpCol;
        }
        else {
            // Up Left
            if(cpCol > 0 && gameAddress -> vwall[cpRow+1][cpCol] != 1) {
                gameAddress -> allowedMoves[1][0] = cpRow+1;
                gameAddress -> allowedMoves[1][1] = cpCol-1;
            }
            // Up Right
            if(cpCol < 8 && gameAddress -> vwall[cpRow+1][cpCol+1] != 1) {
                gameAddress -> allowedMoves[3][0] = cpRow+1;
                gameAddress -> allowedMoves[3][1] = cpCol+1;
            }
        }
    }


    // Down
    if((cpRow > 0) && !((npRow == cpRow - 1) && (npCol == cpCol)) && (gameAddress -> hwall[cpRow][cpCol] != 1)) {
        gameAddress -> allowedMoves[9][0] = cpRow-1;
        gameAddress -> allowedMoves[9][1] = cpCol;
    }
    else if((cpRow > 0) && ((npRow == cpRow - 1) && (npCol == cpCol)) && (gameAddress -> hwall[cpRow][cpCol] != 1)){
        if(cpRow > 1 && gameAddress -> hwall[cpRow-1][cpCol] != 1) {
            // Down JUMP
            gameAddress -> allowedMoves[11][0] = cpRow-2;
            gameAddress -> allowedMoves[11][1] = cpCol;
        }
        else {
            // Down Left
            if(cpCol > 0 && gameAddress -> vwall[cpRow-1][cpCol] != 1) {
                gameAddress -> allowedMoves[8][0] = cpRow-1;
                gameAddress -> allowedMoves[8][1] = cpCol-1;
            }
            // Down Right
            if(cpCol < 8 && gameAddress -> vwall[cpRow-1][cpCol+1] != 1) {
                gameAddress -> allowedMoves[10][0] = cpRow-1;
                gameAddress -> allowedMoves[10][1] = cpCol+1;
            }
        }
    }

    // Right
    if((cpCol < 8) && !((npCol == cpCol + 1) && (npRow == cpRow)) && (gameAddress -> vwall[cpRow][cpCol+1] != 1)) {
        gameAddress -> allowedMoves[6][0] = cpRow;
        gameAddress -> allowedMoves[6][1] = cpCol+1;
    }
    else if((cpCol < 8) && (npCol == cpCol + 1) && (npRow == cpRow) && (gameAddress -> vwall[cpRow][cpCol+1] != 1)){
        if(cpCol < 7 && (gameAddress -> vwall[cpRow][cpCol+2] != 1)) {
            // Right Jump
            gameAddress -> allowedMoves[7][0] = cpRow;
            gameAddress -> allowedMoves[7][1] = cpCol+2;
        }
        else {
            if(cpRow < 8 && gameAddress -> hwall[cpRow+1][cpCol+1] != 1) {
                // Right Up
                gameAddress -> allowedMoves[3][0] = cpRow+1;
                gameAddress -> allowedMoves[3][1] = cpCol+1;
            }

            if(cpRow > 0 && gameAddress -> hwall[cpRow][cpCol+1] != 1) {
                // Right Down 
                gameAddress -> allowedMoves[10][0] = cpRow-1;
                gameAddress -> allowedMoves[10][1] = cpCol+1;
            }
        }

    }
        
    
    // Left
    if((cpCol > 0) && !((npCol == cpCol - 1) && (npRow == cpRow)) && (gameAddress -> vwall[cpRow][cpCol] != 1)) {
        gameAddress -> allowedMoves[5][0] = cpRow;
        gameAddress -> allowedMoves[5][1] = cpCol-1;
    }
    else if((cpCol > 0) && ((npCol == cpCol - 1) && (npRow == cpRow)) && (gameAddress -> vwall[cpRow][cpCol] != 1)) {
        if(cpCol > 1 && (gameAddress -> vwall[cpRow][cpCol-1] != 1)) {
            // Left Jump
            gameAddress -> allowedMoves[4][0] = cpRow;
            gameAddress -> allowedMoves[4][1] = cpCol-2;
        }
        else{
             if(cpRow < 8 && gameAddress -> hwall[cpRow+1][cpCol-1] != 1) {
                // Left Up
                gameAddress -> allowedMoves[1][0] = cpRow+1;
                gameAddress -> allowedMoves[1][1] = cpCol-1;
            }

            if(cpRow > 0 && gameAddress -> hwall[cpRow][cpCol-1] != 1) {
                // Left Down 
                gameAddress -> allowedMoves[8][0] = cpRow-1;
                gameAddress -> allowedMoves[8][1] = cpCol-1;
            }
        }
    }
}
