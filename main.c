#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>

int randtime();
void printhello();
void arrayrotation(char*, int);
int deletespaceinchararray(char*, int);
int gentable_hand(char*, int, char*, int);

//for programstatus
// 1 = start
// 2 = fail
// 3 = end or sucess
// 4 = complete quit

int main()
{
	int rand_num = 6, _seed, x, y, index = 0, oriindex = 0, ch = 0, flag = 0, matchdotflag = 0, canmoveflag = 0;
	int finddotindex = 0, programstatus = 1;
	char zuma_table[100] = { 0 };
	char zuma_hand[100] = { 0 };
	char line[5][100] = { 0 };
	char check_char[5] = "WRGBY";
	char temp, a, b;
	int wordcheckmatchcomplete = 0, ishandfinished = 0, istablefinished = 0, ishandleftover = 0, istableleftover = 0;
	int userselection;
	int i = 9, c = 0;

	while (programstatus != 4)
	{
		//system("cls");
		//reinitization
		if (programstatus == 4)
		{
			return 0;
		}
		else if (programstatus != 4)
		{
			printhello(programstatus);

			for (int lineclearrow = 0; lineclearrow < 5; lineclearrow++)
			{
				for (int lineclearcol = 0; lineclearcol < strlen(line[lineclearrow]); lineclearcol++)
				{
					line[lineclearrow][lineclearcol] = ' ';
				}
			}

			int status = gentable_hand(zuma_table, strlen(zuma_table), zuma_hand, strlen(zuma_hand));


			if (status != 2)
			{
				return -1;
			}


			line[0][0] = '.';
			line[1][0] = '.';
			line[2][0] = '.';
			line[3][0] = '.';
			line[4][i] = zuma_hand[i];

		}

		while (ch != 27)
		{
			ch = _getch();

			c = 0;
			if (ch == 224)
			{
				flag = 0;
				matchdotflag = 0;
				canmoveflag = 1;
				wordcheckmatchcomplete = 0;
				temp = ' ';
				ch = _getch();
				if (ch == 77)
				{
					system("cls");

					for (int a = 0; a < strlen(zuma_table); a++)
					{
						printf("%c   ", zuma_table[a]);
					}
					printf("\n");

					for (int findchar = 0; findchar < strlen(line[1]); findchar++)
					{
						if (findchar < strlen(zuma_table) * 4 && matchdotflag == 0)
						{
							if (line[1][findchar] == '.')
							{
								index = findchar;
								matchdotflag = 1;
							}

							if (matchdotflag == 1 && index > (strlen(zuma_table) * 4))
							{
								canmoveflag = 1;
								index = (strlen(zuma_table) - 1) * 4;
							}
						}

					}

					if (canmoveflag == 1)
					{
						for (int linechange = 0; linechange < 5; linechange++)
						{

							line[linechange][index] = ' ';
							line[linechange][index + 1] = '.';

						}

						line[4][index + 1] = zuma_hand[i];
					}

					for (int z = 0; z < 5; z++)
					{
						for (int z1 = 0; z1 < strlen(line[z]); z1++)
						{
							printf("%c", line[z][z1]);
						}
						printf("\n");
					}
				}
				else if (ch == 75)
				{
					system("cls");

					for (int a = 0; a < strlen(zuma_table); a++)
					{
						printf("%c   ", zuma_table[a]);
					}
					printf("\n");

					for (int findchar = 0; findchar < strlen(line[1]); findchar++)
					{
						if (findchar < strlen(zuma_table) * 4 && matchdotflag == 0)
						{
							if (line[1][findchar] == '.' && matchdotflag == 0)
							{
								index = findchar;
								matchdotflag = 1;
							}
						}

						if (matchdotflag == 1 && index == 0)
						{
							index = 0;
							canmoveflag = 0;
						}

					}

					if (canmoveflag == 1)
					{
						for (int linechange = 0; linechange < 5; linechange++)
						{

							line[linechange][index] = ' ';
							line[linechange][index - 1] = '.';

						}

						line[4][index - 1] = zuma_hand[i];
					}

					for (int z = 0; z < 5; z++)
					{
						for (int z1 = 0; z1 < strlen(line[z]); z1++)
						{
							printf("%c", line[z][z1]);
						}
						printf("\n");
					}
				}
				else if (ch == 72)
				{

					for (int finddot = 0; finddot < strlen(line[1]); finddot++)
					{
						if (line[1][finddot] == '.')
						{
							finddotindex = finddot;
						}
					}


					int finddotcurrentloc = finddotindex / 4;
					int modfinddotcurrentloc = finddotindex % 4;
					int movedot = strlen(zuma_table);

					if (modfinddotcurrentloc == 0)
					{
						while (movedot < strlen(zuma_table) + 1 && movedot > finddotcurrentloc)
						{
							temp = zuma_table[movedot];
							zuma_table[movedot + 1] = temp;
							temp = ' ';
							movedot--;
						}

						zuma_table[finddotcurrentloc + 1] = zuma_hand[i];
						zuma_hand[i] = ' ';
						i--;
					}
					else if (modfinddotcurrentloc != 0)
					{
						while (movedot < strlen(zuma_table) + 1 && movedot >= finddotcurrentloc)
						{
							temp = zuma_table[movedot];
							zuma_table[movedot + 1] = temp;
							temp = ' ';
							movedot--;
						}

						zuma_table[finddotcurrentloc + 1] = zuma_hand[i];
						zuma_hand[i] = ' ';
						i--;
					}
					while (wordcheckmatchcomplete != 1)
					{
						char keyword = zuma_table[finddotcurrentloc + 1];
						int keywordloc = finddotcurrentloc + 1;
						int orikeywordloc = keywordloc;
						int keyfoundforward = 0;
						int keyfoundbackward = 0;
						int charcountsame = 0, keywordfoundall = 0, startpoint, endpoint;
						int nextlocofcurrent = finddotcurrentloc + 1;
						int backlocofcurrent = finddotcurrentloc - 1;
						//to check if the char near it

						for (int check = keywordloc + 1; check < strlen(zuma_table); ++check)
						{
							if (zuma_table[nextlocofcurrent] == zuma_table[keywordloc] && check < strlen(zuma_table))
							{
								keyfoundforward++;
								endpoint = keywordloc;
								keywordloc++;
							}
						}
						keyfoundforward--;
						keywordloc = orikeywordloc;

						if (backlocofcurrent >= 0)
						{
							for (int check = keywordloc; check >= 0; --check)
							{
								if (zuma_table[backlocofcurrent] == zuma_table[keywordloc] && check >= 0)
								{
									keyfoundbackward++;
									startpoint = keywordloc;
									keywordloc--;
								}
							}
						}

						keywordfoundall = keyfoundbackward + keyfoundforward + 1;

						if (keywordfoundall < 3)
						{
							wordcheckmatchcomplete = 1;
						}
						else if (!(keywordfoundall < 3))
						{
							for (int betweenloc = startpoint; betweenloc <= endpoint; betweenloc++)
							{
								zuma_table[betweenloc] = ' ';
							}
							arrayrotation(zuma_table, strlen(zuma_table));
							deletespaceinchararray(zuma_table, strlen(zuma_table));
							wordcheckmatchcomplete = 1;

						}

					}

					int checkarraycomplete = 0, zumatableloc = 0, zumahandloc = 0;
					int emptiedarray = 0;

					// emptiedarray = 1  zuma_table , =2  zuma_hand , =3 all empty 

					while (checkarraycomplete == 0)
					{
						for (int checked = 0; checked < strlen(zuma_table); checked++)
						{
							for (int checkchar = 0; checkchar < 5; checkchar++)
							{
								if (zuma_table[checked] == check_char[checkchar])
								{
									istableleftover++;
								}
								else if (zuma_table[checked] == ' ' && checked == 0)
								{
									emptiedarray = 1;
									istablefinished = 1;
								}
							}
						}


						for (int checked = 0; checked < strlen(zuma_hand); checked++)
						{
							for (int checkchar = 0; checkchar < 5; checkchar++)
							{
								if (zuma_hand[checked] == check_char[checkchar])
								{
									ishandleftover++;
								}
								else if (zuma_hand[checked] == ' ' && checked == 0)
								{
									if (emptiedarray == 1)
									{
										emptiedarray = 3;
										ishandfinished = 1;
									}
									else if (emptiedarray == 0)
									{
										emptiedarray = 2;
										ishandfinished = 1;
									}
								}
							}
						}

						if (istablefinished == 1 && ishandfinished == 0 && emptiedarray == 1)
						{
							system("cls");
							programstatus = 3;
							printhello(programstatus);
							int status = gentable_hand(zuma_table, strlen(zuma_table), zuma_hand, strlen(zuma_hand));
							i = 9;
						}
						else if (ishandfinished == 1 && istablefinished == 0 && emptiedarray == 2)
						{
							system("cls");
							programstatus = 2;
							printhello(programstatus);
							int status = gentable_hand(zuma_table, strlen(zuma_table), zuma_hand, strlen(zuma_hand));
							i = 9;
						}
						else if (ishandfinished == 1 && istablefinished == 2 && emptiedarray == 3)
						{
							system("cls");
							programstatus = 2;
							printhello(programstatus);
							int status = gentable_hand(zuma_table, strlen(zuma_table), zuma_hand, strlen(zuma_hand));
							i = 9;
						}
						else
						{
							system("cls");

							for (int a = 0; a < strlen(zuma_table); a++)
							{
								printf("%c   ", zuma_table[a]);
							}
							printf("\n");

							line[4][finddotindex] = zuma_hand[i];

							for (int z = 0; z < 5; z++)
							{
								for (int z1 = 0; z1 < strlen(line[z]); z1++)
								{
									printf("%c", line[z][z1]);
								}
								printf("\n");
							}
						}

						checkarraycomplete = 1;
					}
				}
			}
			else if (ch == 27)
			{
				system("cls");
				programstatus = 4;
				printhello(programstatus);
				getchar();
			}
		}
	}

	return 0;
}



int randtime()
{
	time_t rawtime;
	struct tm* timeinfo;
	time(&rawtime);

	return rawtime;
}

void arrayrotation(char* chararr, int size)
{
	int k = 0;
	int temp_var;
	char a, b;
	char tempshift;

	for (int j = 0; j < size; j++)
	{
		for (int i = 0; i < size; i++)
		{
			if (i - 1 >= 0)
			{
				char a = chararr[i - 1];
				char b = chararr[i];
				if (a == ' ')
				{
					tempshift = a;
					chararr[i - 1] = b;
					chararr[i] = a;
				}
			}
		}
	}
}

int gentable_hand(char* tablearray, int size, char* handarray, int sizehand)
{
	int gentable_handstatus = 0;
	int gentable_handrng = 0, rand_num, gentable_result = 0;
	char check_char[5] = "WRGBY";

	while (gentable_handrng != 1)
	{

		gentable_handrng = randtime();
		srand(gentable_handrng);
		for (int i = 0; i < 10; i++)
		{
			rand_num = 6;
			while (rand_num > 4)
			{
				rand_num = rand() % 10;
			}

			if (rand_num == 0) { tablearray[i] = 'W'; }
			else if (rand_num == 1) { tablearray[i] = 'R'; }
			else if (rand_num == 2) { tablearray[i] = 'G'; }
			else if (rand_num == 3) { tablearray[i] = 'B'; }
			else if (rand_num == 4) { tablearray[i] = 'Y'; }

		}

		int length = strlen(tablearray);
		tablearray[10] = '\0';
		fflush(stdin);

		gentable_handrng = randtime;
		srand(gentable_handrng);
		for (int i = 0; i < 10; i++)
		{
			rand_num = 6;
			while (rand_num > 4)
			{
				rand_num = rand() % 10;
			}

			if (rand_num == 0) { handarray[i] = 'W'; }
			else if (rand_num == 1) { handarray[i] = 'R'; }
			else if (rand_num == 2) { handarray[i] = 'G'; }
			else if (rand_num == 3) { handarray[i] = 'B'; }
			else if (rand_num == 4) { handarray[i] = 'Y'; }

		}

		length = strlen(handarray);
		handarray[length] = '\0';
		fflush(stdin);

		gentable_handrng = 1;
	}

	for (int i = 0; i < strlen(tablearray); i++)
	{
		for (int j = 0; j < strlen(check_char); j++)
		{
			if (tablearray[i] == check_char[j])
			{
				gentable_result++;
			}
		}
	}

	for (int i = 0; i < strlen(handarray); i++)
	{
		for (int j = 0; j < strlen(check_char); j++)
		{
			if (handarray[i] == check_char[j])
			{
				gentable_result++;
			}
		}
	}

	if (gentable_result == 20)
	{
		return 2;
	}
	else if (gentable_result == 10)
	{
		return 1;
	}
	else if (gentable_result == 0)
	{
		return 0;
	}
	else if (gentable_result > 20)
	{
		return 3;
	}
}

void printhello(int caller)
{
	if (caller == 1)
	{
		printf("==================================================================\n");
		printf("|    =======  =========      =====       =========   ==========  |\n");
		printf("|    |            |         |     |      |       |       |       |\n");
		printf("|    |            |        |       |     |       |       |       |\n");
		printf("|    =======      |       |         |    |=======|       |       |\n");
		printf("|          |      |       |=========|    | |             |       |\n");
		printf("|          |      |       |         |    |    |          |       |\n");
		printf("|    =======      |       |         |    |       |       |       |\n");
		printf("==================================================================\n");
		printf("\n");
		printf("\n");
		printf("               Press any arrow key to start                       \n");
	}
	else if (caller == 2)
	{
		printf("==================================================================\n");
		printf("|    =======  =========   ============   ==========   |        | |\n");
		printf("|    |     |  |                 |        |        |     |    |   |\n");
		printf("|    |     |  |                 |        |        |       | |    |\n");
		printf("|    =======  =======           |        ==========        |     |\n");
		printf("|    | |      |                 |        |  |              |     |\n");
		printf("|    |   |    |                 |        |    |            |     |\n");
		printf("|    |     |  =========         |        |       |         |     |\n");
		printf("==================================================================\n");
		printf("\n");
		printf("\n");
		printf("        Press any arrow key to retry , or press esc to quit.      \n");
	}
	else if (caller == 3)
	{
		printf("==================================================================\n");
		printf("|             =========   ||           |    |========|           |\n");
		printf("|             |           |  |         |    |         |          |\n");
		printf("|             |           |    |       |    |          |         |\n");
		printf("|             =======     |      |     |    |          |         |\n");
		printf("|             |           |        |   |    |          |         |\n");
		printf("|             |           |          | |    |         |          |\n");
		printf("|             =========   |            |    |========|           |\n");
		printf("==================================================================\n");
		printf("\n");
		printf("\n");
		printf("    Press any arrow key to play again , or press esc to quit.     \n");
	}
	else if (caller == 4)
	{
		printf("==================================================================\n");
		printf("|      =========   |           |   =========  ==========         |\n");
		printf("|      |             |       |         |           |             |\n");
		printf("|      |               |    |          |           |             |\n");
		printf("|      =======           |=|           |           |             |\n");
		printf("|      |                |   |          |           |             |\n");
		printf("|      |              |      |         |           |             |\n");
		printf("|      =========    |          |   =========       |             |\n");
		printf("==================================================================\n");
		printf("\n");
		printf("\n");
		printf("             You pressed esc. See you next time.                  \n");
	}

}

int deletespaceinchararray(char* array, int size)
{
	char tempspace;
	int counterspacebar = 0, endloc, startloc, counter = 0;
	int toreplacecounter = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] == ' ')
		{
			counterspacebar++;
			if (counter == 0)
			{
				startloc = i;
				counter++;
			}
			else if (counter == 1)
			{
				endloc = i;
				counter++;
			}
		}
	}

	for (int deletespace = 0; deletespace < size; deletespace++)
	{
		if (deletespace >= startloc && deletespace <= endloc)
		{

			tempspace = array[deletespace + (++toreplacecounter)];
			array[deletespace] = tempspace;
		}
	}

	printf("%s hand", array);

	return 0;
}
