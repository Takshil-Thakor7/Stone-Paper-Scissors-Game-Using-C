/*
  STONE PAPER SCISSORS GAME
  Date: 25-07-25
  Author: Takshil N Thakor
  Roll No: 9
*/

#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <time.h>
#define SIZE 30

void Rules(){
    printf("\n========== GAME RULES ==========\n");
    printf("Welcome to the Stone Paper Scissors Game!");

    printf("\n-- How to Play --\n");
    printf("1. Choose one of the three options: Stone, Paper, or Scissors.\n");
    printf("2. The computer will randomly select one as well.\n");
    printf("3. Game Rules:\n");
    printf("   - Stone crushes Scissors\n");
    printf("   - Scissors cuts Paper\n");
    printf("   - Paper covers Stone\n");
    printf("4. If both choices are the same, it's a draw.\n");
    printf("5. Try to beat the computer!\n");
    printf("\n===============================\n");
    printf("Press Enter Key For Back To Menu...");
    getch();
}

void ReadHistory(char ruser[100]){
	FILE *rf;
	char rh;
	rf = fopen(ruser, "r");
	do {
		rh = getc(rf);
		printf("%c", rh);
	}while(rh != EOF);
    fclose(rf);
    printf("\nPress Enter Key For Back To Menu...");
    getch();
}

void SaveGameResult(char ruser[100], char result[20], char self[15], char comp[15]){
    FILE *ra;
    ra = fopen(ruser,"a");
    fprintf(ra, "\n==============================\n");
    fprintf(ra, "Your Choice   : %s\n", self);
    fprintf(ra, "Computer Chose: %s\n", comp);
    fprintf(ra, "Result        : %s\n", result);
    fprintf(ra, "==============================\n");
    fclose(ra);
}

int getComputer(){
    return rand()%3+1;
}

int getSelf(){
	int ch;
	printf("\n1. Stone");
	printf("\n2. Paper");
	printf("\n3. Scissors");
	printf("\n4. Replay the Game");
	printf("\n5. Exit");
	printf("\nEnter Your Choice: ");
	scanf("%d", &ch);
	if(ch<1||ch>5){
		printf("Invalid Choice. Please enter a number between 1 and 5.\n");
		return getSelf();
	}
	return ch;
}

int Winner(int self, int computer){
	if(self==computer){
		return 0;
	}
	if((self==1 && computer==3) || (self==2 && computer==1) || (self==3 && computer==2)){
		return 1;
	}
	else{
		return -1;
	}
}

void DisplayChoice(int ch, char *str){
	switch(ch){
		case 1:
		strcpy(str,"Stone");
		break;

		case 2:
		strcpy(str,"Paper");
		break;

		case 3:
		strcpy(str,"Scissors");
		break;
    }
}

void Menu(){
    printf("\n1. Start Game");
    printf("\n2. Rules");
    printf("\n3. Game History");
    printf("\n4. Exit");
    printf("\nEnter Choice: ");
}

struct Var{
    char name[SIZE];
    char user[100];
    int ch;
    FILE *checkfile, *f1;
};

void main(){
	struct Var v1;
	int found=0,userWin=0;
	clrscr();
	srand(time(NULL));
	printf("************************************************************************");
	printf("\n\t\t\"Welcome TO Stone Paper Scissors Game\"\n");
	printf("************************************************************************");

	while(!found){
		printf("\nEnter username: ");
		scanf("%s",v1.name);

		strcpy(v1.user,"C:\\TURBOC3\\BIN\\game2\\game2\\user\\");
		strcat(v1.user,v1.name);
		strcat(v1.user,".txt");

		v1.checkfile=fopen(v1.user,"r");
		if(v1.checkfile!=NULL){
			printf("Welcome back, %s! (User logged in)\n",v1.name);
			fclose(v1.checkfile);
			found = 1;
			getch();
			break;
		}
		else{
			printf("New user! Creating account for %s\n",v1.name);
			v1.f1=fopen(v1.user,"w");
			fprintf(v1.f1,"%s\n",v1.name);
			fclose(v1.f1);
			found = 1;
			getch();
			break;
		}
	}
	clrscr();
	do{
		Menu();
		scanf("%d",&v1.ch);
		switch(v1.ch){
			case 1:{
			int self, computer, result;
			char selfStr[15], compStr[15], resultStr[20];
			userWin=0;
			while(1){
				clrscr();
				self = getSelf();
				if(self==5){
					printf("\nThank You for Playing!\n");
					break;
				}
				else if(self == 4){
					printf("\nRestarting The Game...\n");
					continue;
				}

				computer = getComputer();
				DisplayChoice(self,selfStr);
				DisplayChoice(computer,compStr);

				printf("\nYou Chose     : %s",selfStr);
				printf("\nComputer Chose: %s",compStr);

				result=Winner(self,computer);

				if(result==0){
					printf("\nThe Game Is  Draw!\n");
					strcpy(resultStr,"Draw");
				}
				else if(result==1)
				{
					userWin++;
					printf("\nCongratulations! You The Win Game!\n");
					strcpy(resultStr,"Win");
					if(userWin==3){
						printf("\n****************************************************");
						printf("\nGreat Job!! You Have Won 3 Time!! The Game Is Over\n",v1.name);
						printf("******************************************************\n");
						SaveGameResult(v1.user,resultStr,selfStr,compStr);
						return;
					}
				}
				else{
					printf("\nSorry! Computer Wins The Game!\n");
					strcpy(resultStr,"Loss");
				}
			SaveGameResult(v1.user, resultStr, selfStr, compStr);
			printf("\n-----------------------------------------------\n");
			getch();
			}
			break;
		}
			case 2:
			clrscr();
			Rules();
			break;

			case 3:
			clrscr();
			ReadHistory(v1.user);
			break;

			case 4:
			clrscr();
			gotoxy(25, 12);
			printf("Thank You For Playing Game");
			getch();
			break;

			default:
			printf("\n\nInvalid Choice. Please Select (1-4)\n");
		}
		clrscr();
	}while(v1.ch!=4);
	getch();
}

