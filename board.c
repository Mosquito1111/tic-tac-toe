#include "board.h"

int collect_empty(int board[3][3], int empty[9])
{
    int count = 0, i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                empty[count++] = i * 3 + j;
    return count;
}
int is_win(int board[3][3], int player)
{
    int i;
	if (player == EMPTY){
		 return 0;
	}
    for (i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
    }
    for (i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;

    return 0;
}
int is_full(int board[3][3]){
	int i,j;
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(board[i][j]==EMPTY){
				return 0;
			}
		}
	}
	return 1;
}
int is_gameover(int board[3][3])
{
    if (is_win(board, HUMAN) || is_win(board, AI))
        return 1;
    if (is_full(board))
        return 2;
    return 0;
}

