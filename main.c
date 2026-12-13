#include "ai.h"
#include "board.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void move(int board[3][3]);
void draw(int board[3][3]);

int main()
{
	srand((unsigned int)time(NULL));
	while(1){
	int board[3][3]={0};
	
	printf("+---+---+---+\n");
	printf("| 1 | 2 | 3 |\n");
	printf("+---+---+---+\n");
	printf("| 4 | 5 | 6 |\n");
	printf("+---+---+---+\n");
	printf("| 7 | 8 | 9 |\n");
	printf("+---+---+---+\n");
	
	int difficulty; 
	printf("Welcome to Tic-Tac-Toe!\n");
	printf("You are 'x' and the computer is 'o'.\n");
	printf("Enter a number from 1 to 9 to place your mark.\n");
	printf("Get three in a row to win. Good luck!\n");
	
	int flag=0;
	char input;
	
	while(1){
		printf("Select difficulty level(easy:1/normal:2/hard:3):");
		if (scanf("%d", &difficulty) != 1) {
			while (getchar() != '\n');          
			printf("please input a number!\n");
			continue;
    	}
		if(difficulty==1){
			break; 
		}
		else if(difficulty==2){
			break;
		}
		else if(difficulty==3){
			break;
		}
		else{
			printf("please input 1/2/3 to select difficulty level !\n");
			continue;
		}
	}
	while(1){
		printf("Do you want to go first?(y/n/q):");
		scanf(" %c",&input);
		
		if(input=='y'||input=='Y'){
			flag=1;
			break;
		}
		else if(input=='n'||input=='N'){
			flag=0;
			break;
		}
		else if(input=='q'||input=='Q'){
			return 0;
		}
		else{
			printf("please input y/n/quit!\n");
		}
	}
	
	int state;
	
	while(1){
		
		if(flag==1){
			move(board);
			draw(board);
			state=is_gameover(board);
			// state=1 -> win
			if(state==1){
				printf("You win!\n");
				break;
			}
			// state=2 -> draw
			else if(state==2){
				printf("No one win the game :(\n");
				break;
			}
			// state=0 -> continnue
			else if(state==0){
				flag=0;
				continue;
			}
		}
		else if(flag==0){
			if(difficulty==1){
				spawn(board);
			}
			else if(difficulty==2){
				normal_move(board);
			}
			else if(difficulty==3){
				best_move(board);
			}
			draw(board);
			state=is_gameover(board);
			if(state==1){
				printf("Computer win!\n");
				break;
			}
			else if(state==2){
				printf("No one win the game :(\n");
				break;
			}
			else if(state==0){
				flag=1;
				continue;
			}
		}
	}
	printf("Play again?(y/n)\n");
	scanf(" %c",&input);
		
	if(input=='y'||input=='Y'){
		continue;
	}
	else{
		return 0;
	}
	}
}

void move(int board[3][3]){
	int input;
	printf("please input number 1~9:");
	while(1){
		if (scanf("%d", &input) != 1){
			while (getchar() != '\n');
			printf("please input a number:");
			continue;
		}
		if(input<1||input>9){
			continue;
		}
		else{
			int r=(input-1)/3;				
			int c=(input-1)%3;
			if(board[r][c]==EMPTY){
				board[r][c]=HUMAN;
				break;
			}
			else{
				printf("please input number again:");
	 			continue;
			}
		}
	}	
}

void draw(int board[3][3]){
	char symbol[3][3];
	int i,j;
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(board[i][j]==HUMAN){
				symbol[i][j]='x';
			}
			else if(board[i][j]==AI){
				symbol[i][j]='o';
			}
			else{
				symbol[i][j]=' ';
			}
		}
	}

	printf("+---+---+---+\n");
	printf("| %c | %c | %c |\n",symbol[0][0],symbol[0][1],symbol[0][2]);
	printf("+---+---+---+\n");
	printf("| %c | %c | %c |\n",symbol[1][0],symbol[1][1],symbol[1][2]);
	printf("+---+---+---+\n");
	printf("| %c | %c | %c |\n",symbol[2][0],symbol[2][1],symbol[2][2]);
	printf("+---+---+---+\n");
}
