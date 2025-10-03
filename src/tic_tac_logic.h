#ifndef TIC_TAC_TOE_H
#define TIC_TAC_TOE_H

#define O_PLAYER 'O'
#define X_PLAYER 'X'
#define EMPTY '.'

void print_grid(char grid[3][3]);
void make_Move(char player, char grid[3][3], int i, int j);
int check_Win(char grid[3][3]);
void easy_Diff(char ai, char grid[3][3]);
int check_Full(char grid[3][3]);
void clear_screen();
void initialize_Grid(char grid[3][3]);
int check_Valid_Input(char grid[3][3], int i, int j);
int** available_Actions(char grid[3][3], int* count);
int minimax_Move(char grid[3][3], int depth, int maximizingPlayer);
void impossible_Diff(char grid[3][3]);
int check_Imminent_Win(char grid[3][3], int* winRow, int* winCol, char player);
void medium_Diff(char grid[3][3]);
void freeActions(int** actions, int count);
void printMsg(int eval);
void checkWinningLine(char grid[3][3], int* type, int* num);

#endif
