#include "ai.h"
#include "board.h"
#include <stdlib.h>

void spawn(int board[3][3]){
	int count=0;
	int empty[9];

	count=collect_empty(board, empty);
	if (count == 0){
		return; 
	}

	int index=rand()%count;	
	int choose=empty[index];
	
	int r=choose/3;				//index -> coordinates
	int c=choose%3;
	board[r][c]=AI; 
}

void normal_move(int board[3][3]){
	int count=0;
	int i,j,r,c; 
	int empty[9];
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(board[i][j]==EMPTY){
				
				board[i][j]=AI;		
				if(is_win(board,AI)){
					return;
				}
				board[i][j]=EMPTY;
				
				board[i][j]=HUMAN; 
				if(is_win(board,HUMAN)){
					board[i][j]=AI;
					return;
				}
				board[i][j]=EMPTY;
			}	
		}
	}
	count=collect_empty(board, empty);
	if (count == 0){
		return; 
	}
	int index=rand()%count;	
	int choose=empty[index];
	
	r=choose/3;				//index -> coordinates
	c=choose%3;
	board[r][c]=AI; 
}

static int minimax(int board[3][3], int player){

	if(is_win(board,AI)){
		return 10;
	}
	else if(is_win(board,HUMAN)){
		return -10;
	}
	else if(is_full(board)){
		return 0;
	}

	int i,j;

	if(player==AI){
		int score,best=-999;
		for(i=0;i<3;i++){
			for(j=0;j<3;j++){
				if(board[i][j]==EMPTY){
				board[i][j]=AI;
				score=minimax(board,HUMAN);
				board[i][j]=EMPTY;

				if(best<score){
					best=score;
					}
				}
			}
		}
		return best;
	}

	if (player==HUMAN){
		int score,best=999;
		for(i=0;i<3;i++){
			for(j=0;j<3;j++){
				if(board[i][j]==EMPTY){
				board[i][j]=HUMAN;
				score=minimax(board,AI);
				board[i][j]=EMPTY;

				if(best>score){
					best=score;
					}
				}
			}
		}
		return best;
	}
}

void best_move(int board[3][3]){
	int i,j,score;
	int best_score=-999,best_i=-1,best_j=-1;
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(board[i][j]==EMPTY){
				board[i][j]=AI;
				score=minimax(board,HUMAN);
				board[i][j]=EMPTY;
				if(score>best_score){
					best_score=score;
					best_i=i;
					best_j=j;
				}
			}
			else{
				continue;
			}
		}
	}
	if(best_i==-1){
		return;
	}
	board[best_i][best_j]=AI;
}


