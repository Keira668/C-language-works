#include "wall.h"

//初始化墙
void initWall()
{
	for (int i = 0; i < HEIGHT; i++)
	{
		for (int j = 0; j < WIDTH; j++)
		{
			if (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1)
			{
				printf("*");
			}
			else
			{
				printf(" ");
			}
		}

		if (i == 5)
		{
			printf("\t欢迎来到简易版贪吃蛇");
		}
		if (i == 6)
		{
			printf("\t制作者：Keira");
		}
		if (i == 7)
		{
			printf("\t操控指南");
		}
		if (i == 8)
		{
			printf("\t向上：w   向下：s");
		}
		if (i == 9)
		{
			printf("\t向左：a   向右：d");
		}
		printf("\n");
	}

}