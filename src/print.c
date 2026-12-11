#include <stdio.h>
#include "print.h"
#include "init.h"

void printBoard(game *gameAddress) {
    // First Two Lines Print
    printf("    a   b   c   d   e   f   g   h   i  \n");
    printf("  +---+---+---+---+---+---+---+---+---+\n");

    
    for(int row = 8; row >= 0; row--) {
        // Numbered Row
        printf("%d |", row+1);
        for(int col = 0; col < 9; col++) {
            bool allowed = 0;
            for(int i = 0; i < 12; i++) {
                if((gameAddress -> allowedMoves[i][0] == row) && (gameAddress -> allowedMoves[i][1] == col)) {
                    allowed = 1;
                }
            }
            printf(" ");
            // Player 1 position
            if(row == gameAddress->p1row && col == gameAddress->p1col) {
                printf("1");
            }
            // Player 2 position
            else if(row == gameAddress->p2row && col == gameAddress->p2col) {
                printf("2");
            }

            // Current Player Move Choices
            else if(allowed) {
                printf("?");
            }


            // None is there(Empty .)
            else {
                printf(".");
            }
            printf(" ");

            // Vertical Wall implementation
            if(col != 8) {
                if(gameAddress->vwall[row][col+1] == 1) {
                    printf("|");
                }
                else {
                    printf(" ");
                }
            }
        }
        printf("| %d\n", row+1);

        

        if(row != 0) {
            // Horizontal Wall Implementation
            printf("  ");
            for(int col = 0; col < 9; col++){
                // Printing corner +
                if(col > 0 && gameAddress -> wallCenter[row-1][col-1] && gameAddress->hwall[row][col-1] == 1 && gameAddress->hwall[row][col] == 1) {
                    printf("-");
                }
                else if(col > 0 && gameAddress -> wallCenter[row-1][col-1] && gameAddress -> vwall[row][col] && gameAddress -> vwall[row-1][col]) printf("|");

                else printf("+");

                // Printing wall(-) or no wall( )
                if(gameAddress->hwall[row][col] == 1) {
                    for(int k = 0; k < 3; k++) {
                        printf("-");
                    }
                }
                else {
                    for(int k = 0; k < 3; k++) {
                        printf(" ");
                    }
                }
            }
            printf("+\n");
        }
    }
    // Last 2 lines print
    printf("  +---+---+---+---+---+---+---+---+---+\n");
    printf("    a   b   c   d   e   f   g   h   i  \n");

    
}
