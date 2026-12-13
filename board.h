#ifndef BOARD_H
#define BOARD_H

#define HUMAN  1
#define AI    -1
#define EMPTY  0

int is_gameover(int board[3][3]);
int is_win(int board[3][3], int player);
int is_full(int board[3][3]);
int collect_empty(int board[3][3], int empty[9]);

#endif

