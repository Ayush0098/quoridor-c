#include "path.h"
#include "init.h"

// memo[row][col] = 1 means this square is already visited
bool dpCheck(game* gameAddress, int memo[9][9], bool turn, int curRow, int curCol) {
    // Base Case
    if(turn == 0 && curRow == 8) return 1;
    else if(turn == 1 && curRow == 0) return 1;

    // Already visited
    if(memo[curRow][curCol]) return 0;
    memo[curRow][curCol] = 1;

    // Up
    if(curRow < 8 && !gameAddress -> hwall[curRow+1][curCol] && dpCheck(gameAddress, memo, turn, curRow+1, curCol)) return 1;
    // Down
    if(curRow > 0 && !gameAddress -> hwall[curRow][curCol] && dpCheck(gameAddress, memo, turn, curRow-1, curCol)) return 1;
    // Right
    if(curCol < 8 && !gameAddress -> vwall[curRow][curCol+1] && dpCheck(gameAddress, memo, turn, curRow, curCol+1)) return 1;
    // Left
    if(curCol > 0 && !gameAddress -> vwall[curRow][curCol] && dpCheck(gameAddress, memo, turn, curRow, curCol-1)) return 1;

    return 0;
}

// Wall is allowed only if both players can still reach their goal row
bool pathCheck(game* gameAddress) {
    int memo[9][9] = {{0}};
    bool p1Reach = dpCheck(gameAddress, memo, 0, gameAddress -> p1row, gameAddress -> p1col);

    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) memo[i][j] = 0;
    }
    bool p2Reach = dpCheck(gameAddress, memo, 1, gameAddress -> p2row, gameAddress -> p2col);

    return p1Reach && p2Reach;
}
