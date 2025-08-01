#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <windows.h>
#define T_WIDTH 10
#define T_LENGTH 20
#define CAR 1
#define MAX_OBS 10
#define HIGH_SCORE "D:\\highscore.txt"

struct Car 
{
	int posX;
	int posY;
};

struct Obstacle 
{
	int posX;
	int posY;
	int isActive;
};

struct GameState 
{
	struct Car car[CAR];
	struct Obstacle obstacles[MAX_OBS];
	int score;
	int highScore;
};

void initializeGame(struct GameState *game) 
{
	game->car[0].posX=T_WIDTH / 2;
	game->car[0].posY=T_LENGTH - 1;

	FILE *highScore=fopen(HIGH_SCORE, "r");
	if (highScore!=NULL) {
		fscanf(highScore,"%d",&(game->highScore));
		fclose(highScore);
	} else {
		game->highScore = 0;
	}
	for(int i=0;i<MAX_OBS;i++) 
	{
		game->obstacles[i].isActive=0;
		game->obstacles[i].posX=rand()%(T_WIDTH-2)+1;
		game->obstacles[i].posY=rand()%(T_LENGTH-1);
	}
}

void drawGame(struct GameState *game) 
{
	system("cls");
	printf("Score:%d\n",game->score);
	printf("High Score:%d\n",game->highScore);
	for(int i=0; i<T_LENGTH; i++) 
	{
		for(int j=0; j<T_WIDTH; j++) 
		{
			if(j==0 || j==T_WIDTH-1) 
			{
				printf("|");
			} 
			else 
			{
				int isCar=0;
				for(int k=0; k<CAR; k++) 
				{
					if(i==game->car[k].posY && j==game->car[k].posX) 
					{
						printf("C");
						isCar=1;
						break;
					}
				}
				if(!isCar) 
				{
					int isObstacle=0;
					for(int k=0; k<MAX_OBS; k++) 
					{
						if(game->obstacles[k].isActive && i==game->obstacles[k].posY && j==game->obstacles[k].posX) 
						{
							printf("O");
							isObstacle = 1;
							break;
						}
					}
					if(!isObstacle) 
					{
						printf(" ");
					}
				}
			}
		}
		printf("\n");
	}
	printf("Press 'a' to move left\n");
	printf("Press 'd' to move right\n");
	printf("Press 'q' to quit\n");
}

void handleCollision(struct GameState *game, int *lifes) 
{
	system("cls");
	if (*lifes>0) 
	{
		(*lifes)--;
		printf("You hit an obstacle! Lives left: %d\n",*lifes+1);
		printf("Press any key to continue...\n");
		getch();
		initializeGame(game);
	} 
	else 
	{
		printf("Game Over! You ran out of lives\n");
		if (game->score > game->highScore) 
		{
			game->highScore = game->score;
			FILE *highScoreFile = fopen(HIGH_SCORE, "w");
			if (highScoreFile != NULL) 
			{
				fprintf(highScoreFile, "%d",game->highScore);
				fclose(highScoreFile);
			}
		}
		printf("Your final score: %d\n",game->score);
		printf("The high score: %d\n",game->highScore);
		exit(0);
	}
}

void updateGame(struct GameState *game, int *lifes) 
{
	if (_kbhit()) 
	{
		char input = _getch();
		switch (input) 
		{
			case 'a':	if (game->car[0].posX > 1)
							game->car[0].posX--;
						break;
			case 'd':	if (game->car[0].posX < T_WIDTH - 2)
							game->car[0].posX++;
						break;
			case 'q':	system("cls");
						printf("Game Over! You quit the game\n");
						if (game->score > game->highScore) 
						{
							game->highScore = game->score;
							FILE *highScoreFile = fopen(HIGH_SCORE, "w");
							if (highScoreFile != NULL) 
							{
								fprintf(highScoreFile, "%d", game->highScore);
								fclose(highScoreFile);
							}
						}
						printf("Your final score: %d\n", game->score);
						printf("The high score: %d\n", game->highScore);
						exit(0);
		}
	}
	for(int i=0;i<MAX_OBS;i++) 
	{
		if(game->obstacles[i].isActive && game->obstacles[i].posY==game->car[0].posY && game->obstacles[i].posX==game->car[0].posX) 
		{
			handleCollision(game,lifes);
		}
	}
	for(int i=0;i<MAX_OBS;i++) 
	{
		if(game->obstacles[i].isActive) 
		{
			game->obstacles[i].posY++;
			if (game->obstacles[i].posY==T_LENGTH) 
			{
				game->obstacles[i].isActive=0;
			}
		}
		if (!game->obstacles[i].isActive && rand()%10==0) 
		{
			game->obstacles[i].isActive=1;
			game->obstacles[i].posX=rand()%(T_WIDTH-2)+1;
			game->obstacles[i].posY=0;
		}
	}
	game->score++;
}

void resetHighScore(struct GameState *game) 
{
	game->highScore=0;
	FILE *highScore=fopen(HIGH_SCORE,"w");
	if (highScore!=NULL) 
	{
		fprintf(highScore,"%d",game->highScore);
		fclose(highScore);
	}
	printf("High score reset to 0\n");
}

int main() 
{
	struct GameState game;
	srand(time(NULL));
	printf("Press any key to start the game");
	getch();
	system("cls");
	printf("Select which mode do you want to play\n");
	printf("1.Easy\n2.Medium\n3.Hard\n");
	int choice;
	scanf("%d",&choice);
	system("cls");
	printf("Do you want to reset the highscore\n");
	printf("1.Yes\n2.No\n");
	int r;
	scanf("%d",&r);
	if(r==1) 
	{
		resetHighScore(&game);
		int lifes=2;
		if(choice==1) 
		{
			int FRAME_DELAY=300;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
		else if(choice==2) 
		{
			int FRAME_DELAY=200;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
		else 
		{
			int FRAME_DELAY = 100;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
	}
	else 
	{
		int lifes=2;
		if(choice==1) 
		{
			int FRAME_DELAY=300;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
		else if(choice==2) 
		{
			int FRAME_DELAY=200;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
		else 
		{
			int FRAME_DELAY = 100;
			initializeGame(&game);
			do 
			{
				drawGame(&game);
				Sleep(FRAME_DELAY);
				updateGame(&game,&lifes);
			} while (1);
			return 0;
		}
	}
	return 0;
}