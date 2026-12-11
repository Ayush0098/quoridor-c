#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"
#include "path.h"
#include "init.h"

bool inputMove(int turn, game* gameAddress) {
    char str[100];
    if(scanf("%99s", str) != 1) {
        printf("\nInput ended, closing the game.\n");
        free(gameAddress);
        exit(0);
    }
    if(strcmp(str, "quit") == 0) {
        printf("Game closed.\n");
        free(gameAddress);
        exit(0);
    }
    if(strlen(str) != 3) {
        printf("Invalid Input! Please enter in form of MXx or VXx or HXx\n");
        return 0;
    }
    // Input Validation
    // MD4, HD3, VE7
    // Valid Input: Update values
    if(str[1] >= 'A' && str[1] <= 'I') {
        str[1] += 32;
    }
    // Out of Board Checking:
    if (str[2] < '1' || str[2] > '9' || str[1] < 'a' || str[1] > 'i') {
        printf("What do you expect me to do out of board?\n");
        return 0;
    }

    if(str[0] == 'V' || str[0] == 'v' || str[0] == 'H' || str[0] == 'h') {
        if(str[2] >= '9' || str[1] >= 'i') {
            printf("What do you expect me to do out of board?\n");
            return 0;
        }
    }

    // Case for Move
    if(str[0] == 'M' || str[0] == 'm') {

        short rowDest = str[2]-'1';
        short colDest = str[1]-'a';
        bool allowed = 0;
        for(int i = 0; i < 12; i++) {
            if((gameAddress -> allowedMoves[i][0] == rowDest) && (gameAddress -> allowedMoves[i][1] == colDest)) {
                allowed = 1;
            }
        }

        if(!allowed) {
            printf("You Can't step on that dude! Your Eligible Move Choice are: ");
            for(int i = 0; i < 12; i++) {
                if(gameAddress -> allowedMoves[i][0] != -1 && gameAddress -> allowedMoves[i][1] != -1) {
                    printf("M%c%c ", gameAddress -> allowedMoves[i][1] + 'A',  gameAddress -> allowedMoves[i][0] + '1');
                }
            }
            if((turn == 0 && gameAddress -> p1Walls) || (turn == 1 && gameAddress -> p2Walls)) {
                printf("or try Placing Walls!");
            }
            printf("\n");
            return 0;
        }

        // Valid Case
        if(turn == 0) {
            gameAddress -> p1col = colDest;
            gameAddress -> p1row = rowDest;

            return 1;
        }
        else if(turn == 1) {
            gameAddress -> p2col = colDest;
            gameAddress -> p2row = rowDest;

            return 1;
        }
    }

    // Case for Making Vertical Wall
    else if(str[0] == 'V' || str[0] == 'v') {
        // Already Vertical Wall checking
        if(gameAddress -> vwall[str[2]-'1'][str[1]-'a'+1] || gameAddress -> vwall[str[2]-'1' + 1][str[1]-'a'+1]) {
            printf("Can't place a wall there, because a Vertical Wall already exists there!\n");
            return 0;
        }

        // Already Horizontal Wall Checking
        else if(gameAddress -> wallCenter[str[2]-'1'][str[1]-'a']) {
            printf("Can't place a wall there, because a Horizontal Wall already exists there!\n");
            return 0;
        }

        // Valid Case: 
        if(turn == 0) {
            if(!gameAddress -> p1Walls) {
                printf("You Don't Have Walls Remaining...\n");
                return 0;
            }
            gameAddress -> vwall[str[2]-'1'][str[1]-'a'+1] = 1;
            gameAddress -> vwall[str[2]-'1' + 1][str[1]-'a'+1] = 1;
            gameAddress -> p1Walls--;

            if(!pathCheck(gameAddress)) {
                printf("Bro, why you wanna trap? Try another move!\n");

                gameAddress -> vwall[str[2]-'1'][str[1]-'a'+1] = 0;
                gameAddress -> vwall[str[2]-'1' + 1][str[1]-'a'+1] = 0;
                gameAddress -> p1Walls++;

                return 0;
            }

            gameAddress -> wallCenter[str[2]-'1'][str[1]-'a'] = 1;
            return 1;
        }
        else if(turn == 1) {
            if(!gameAddress -> p2Walls) {
                printf("You Don't Have Walls Remaining...\n");
                return 0;
            }
            gameAddress -> vwall[str[2]-'1'][str[1]-'a'+1] = 1;
            gameAddress -> vwall[str[2]-'1' + 1][str[1]-'a'+1] = 1;
            gameAddress -> p2Walls--;

            if(!pathCheck(gameAddress)) {
                printf("Bro, why you wanna trap? Try another move!\n");

                gameAddress -> vwall[str[2]-'1'][str[1]-'a'+1] = 0;
                gameAddress -> vwall[str[2]-'1' + 1][str[1]-'a'+1] = 0;
                gameAddress -> p2Walls++;

                return 0;
            }
            gameAddress -> wallCenter[str[2]-'1'][str[1]-'a'] = 1;
            return 1;
        }
    }

    // Case for Making Horizontal Wall
    else if(str[0] == 'H' || str[0] == 'h') {
        // Case for checking already Horizontal Wall
        if(gameAddress -> hwall[str[2]-'0'][str[1]-'a'] || gameAddress -> hwall[str[2]-'0'][str[1]-'a' + 1]) {
            printf("Can't place a wall there, because a Horizontal Wall already exists there!\n");
            return 0;
        }

        // Case for Checking already Vertical wall
        else if(gameAddress -> wallCenter[str[2]-'1'][str[1]-'a']) {
            printf("Can't place a wall there, because a Vertical Wall already exists there!\n");
            return 0;
        }

        // Valid Case: 
        if(turn == 0) {
            if(!gameAddress -> p1Walls) {
                printf("You Don't Have Walls Remaining...\n");
                return 0;
            }
            gameAddress -> hwall[str[2]-'0'][str[1]-'a'] = 1;
            gameAddress -> hwall[str[2]-'0'][str[1]-'a'+1] = 1;
            gameAddress -> p1Walls--;

            if(!pathCheck(gameAddress)) {
                printf("Bro, why you wanna trap? Try another move!\n");

                gameAddress -> hwall[str[2]-'0'][str[1]-'a'] = 0;
                gameAddress -> hwall[str[2]-'0'][str[1]-'a'+1] = 0;
                gameAddress -> p1Walls++;

                return 0;
            }

            gameAddress -> wallCenter[str[2]-'1'][str[1]-'a'] = 1;
            return 1;
        }
        else if(turn == 1) {
            if(!gameAddress -> p2Walls) {
                printf("You Don't Have Walls Remaining...\n");
                return 0;
            }
            gameAddress -> hwall[str[2]-'0'][str[1]-'a'] = 1;
            gameAddress -> hwall[str[2]-'0'][str[1]-'a'+1] = 1;
            gameAddress -> p2Walls--;

            if(!pathCheck(gameAddress)) {
                printf("Bro, why you wanna trap? Try another move!\n");
                
                gameAddress -> hwall[str[2]-'0'][str[1]-'a'] = 0;
                gameAddress -> hwall[str[2]-'0'][str[1]-'a'+1] = 0;
                gameAddress -> p2Walls++;
                
                return 0;
            }
            gameAddress -> wallCenter[str[2]-'1'][str[1]-'a'] = 1;
            return 1;
        }
    }
    
    else {
        printf("Invalid Input! Please enter in form of MXx or VXx or HXx\n");
        return 0;
    }
    return 0;
}