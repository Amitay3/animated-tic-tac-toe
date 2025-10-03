#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h> 
#include <unistd.h>
#include "tic_tac_logic.h"
#include "Animation.h"
#include "animations_global.h" 

void initialize_Grid(char grid[3][3]) {             
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void make_Move(char player, char grid[3][3], int i, int j) { 
    grid[i][j] = player;
    return;
}

int check_Win(char grid[3][3]) {
    // Check rows for a potential win
    for(int i = 0; i < 3; i++) {
        if ((grid[i][0] == grid[i][1]) && (grid[i][1] == grid[i][2]) && (grid[i][0] != '.')) { 
            return (grid[i][0] == O_PLAYER) ? 2 : 1;
        }
    }
    // Check columns for a potential win
    for(int j = 0; j < 3; j++) {
        if ((grid[0][j] == grid[1][j]) && (grid[1][j] == grid[2][j]) && (grid[0][j] != '.')) { 
            return (grid[0][j] == O_PLAYER) ? 2 : 1;
        }
    }
    // Check the diagonals for a potential win
    if ((grid[0][0] == grid[1][1]) && (grid[1][1] == grid[2][2]) && (grid[0][0] != '.')) {
        return (grid[0][0] == O_PLAYER) ? 2 : 1;
    }
    if ((grid[0][2] == grid[1][1]) && (grid[1][1] == grid[2][0]) && (grid[0][2] != '.')) {
        return (grid[0][2] == O_PLAYER) ? 2 : 1;
    }
    else if (check_Full(grid)) {
        return 0;
    }
    return -1;
}
int check_Full(char grid[3][3]) {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if (grid[i][j] == '.') {
                return 0;
            }
        }
    }
    return 1;
}

int minimax_Move(char grid[3][3], int depth, int maximizingPlayer) {
    int score = check_Win(grid);

    if (score == 2) return 10 - depth;
    if (score == 1) return depth - 10;
    if (score == 0) return 0;

    int count;
    int** actions = available_Actions(grid, &count);
    if (maximizingPlayer) {
        int maxEval = INT_MIN;
        for (int i = 0; i < count; i++) {
            int row = actions[i][0];
            int col = actions[i][1];
            grid[row][col] = O_PLAYER;
            int eval = minimax_Move(grid, depth + 1, 0);
            if (eval > maxEval) {
                maxEval = eval;
            }
            grid[row][col] = EMPTY;
        }
        freeActions(actions, count);
        return maxEval;
    }
    else {
        int minEval = INT_MAX;
        for (int i = 0; i < count; i++) {
            int row = actions[i][0];
            int col = actions[i][1];
            grid[row][col] = X_PLAYER;
            int eval = minimax_Move(grid, depth + 1, 1);
            if (eval < minEval) {
                minEval = eval;
            }
            grid[row][col] = EMPTY;
        }
        freeActions(actions, count);
        return minEval;
    }
}

void impossible_Diff(char grid[3][3]) {
    int max = INT_MIN;
    int row = -1, col = -1;
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if (grid[i][j] == EMPTY) {
                grid[i][j] = O_PLAYER;
                int best = minimax_Move(grid, 0, 0);
                grid[i][j] = EMPTY;
                if (best > max) {
                    max = best;
                    row = i;
                    col = j;
                }
            }
        }
    }
    grid[row][col] = O_PLAYER;
    animations.push_back(Animation(row, col, O_PLAYER));
}

void easy_Diff(char ai, char grid[3][3]) {
    int rand_i = rand() % 3;
    int rand_j = rand() % 3;
    while (grid[rand_i][rand_j] != EMPTY){
        rand_i = rand() % 3;
        rand_j = rand() % 3;
    }
    grid[rand_i][rand_j] = ai;
    animations.push_back(Animation(rand_i, rand_j, ai));
    return;
}
void medium_Diff(char grid[3][3]) {
    int row, col;
    // Check if we can win, if so, make that move
    if (check_Imminent_Win(grid, &row, &col, O_PLAYER)) {
        grid[row][col] = O_PLAYER;
        animations.push_back(Animation(row, col, O_PLAYER));
        return;
    }
    // Check if the player is about to win, if so, block their move.
    if (check_Imminent_Win(grid, &row, &col, X_PLAYER)) {
        grid[row][col] = O_PLAYER;
        animations.push_back(Animation(row, col, O_PLAYER));
        return;
    }
    // Prioritize the middle spot and the edges.
    if (grid[1][1] == '.') {
        grid[1][1] = O_PLAYER; 
        animations.push_back(Animation(1, 1, O_PLAYER));
        return; 
    }
    if (grid[0][0] == '.') { 
        grid[0][0] = O_PLAYER; 
        animations.push_back(Animation(0, 0, O_PLAYER));
        return; 
    }
    if (grid[0][2] == '.') { 
        grid[0][2] = O_PLAYER; 
        animations.push_back(Animation(0, 2, O_PLAYER));
        return; 
    }
    if (grid[2][0] == '.') { 
        grid[2][0] = O_PLAYER;
        animations.push_back(Animation(2, 0, O_PLAYER)); 
        return; 
    }
    if (grid[2][2] == '.') { 
        grid[2][2] = O_PLAYER; 
        animations.push_back(Animation(2, 2, O_PLAYER));
        return; 
    }

    else easy_Diff('O', grid);
}
// Function to check if there is an imminent win for the player, and if so, updates row and col
int check_Imminent_Win(char grid[3][3], int* winRow, int* winCol, char player) {
    int count;
    int** actions = available_Actions(grid, &count);
    for (int i = 0; i < count; i++) {
        int row = actions[i][0];
        int col = actions[i][1];
        grid[row][col] = player;
        if ((check_Win(grid) == 1 && player == X_PLAYER) || (check_Win(grid) == 2 && player == O_PLAYER)) {
            *winRow = row;
            *winCol = col;
            grid[row][col] = EMPTY;
            return 1;
        }
        grid[row][col] = EMPTY;
    }
    freeActions(actions, count);
    return 0;
}
// Function to take the current state of the board and return an array of all the places where the player can play next move.
int** available_Actions(char grid[3][3], int* count) {
    int** actions = (int**) malloc(sizeof(int*) * 9);
    *count = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j< 3; j++) {
            if (grid[i][j] == EMPTY) {
                actions[*count] = (int*) malloc(sizeof(int) * 2);
                actions[*count][0] = i;
                actions[*count][1] = j;
                (*count)++;
            }
        }
    }
    return actions;
}
void freeActions(int** actions, int count) {
    for (int i = 0; i < count; i++) {
        free(actions[i]);
    }
    free(actions);
}


void checkWinningLine(char grid[3][3], int* type, int* num) {
    // Check rows for a potential win
    for(int i = 0; i < 3; i++) {
        if ((grid[i][0] == grid[i][1]) && (grid[i][1] == grid[i][2]) && (grid[i][0] != '.')) { 
            *type = 1;
            *num = i;
        }
    }
    // Check columns for a potential win
    for(int j = 0; j < 3; j++) {
        if ((grid[0][j] == grid[1][j]) && (grid[1][j] == grid[2][j]) && (grid[0][j] != '.')) { 
            *type = 2;
            *num = j; 
        }
    }
    // Check the diagonals for a potential win
    if ((grid[0][0] == grid[1][1]) && (grid[1][1] == grid[2][2]) && (grid[0][0] != '.')) {
        *type = 3;
        *num = 1;
    }
    if ((grid[0][2] == grid[1][1]) && (grid[1][1] == grid[2][0]) && (grid[0][2] != '.')) {
        *type = 3;
        *num = 2;    
    }
    else if (check_Full(grid)) {
        *type = 0;
    }
    return;
}