#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"wall.h"
#include<Windows.h>
#include "snake.h"
#include"food.h"
#include<time.h>
#include<conio.h>

void gotoxy(int x, int y)
{
	if (x == 0 && y == 0)
	{
		return;
	}

	COORD coord;
	coord.X = x;
	coord.Y = y;
	//设置控制台光标位置
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void update()
{
	//遍历蛇 打印
	for (int i = 0; i < snake.size; i++)
	{
		//光标定位
		gotoxy(snake.body[i].x, snake.body[i].y);

		if (i == 0)
		{
			printf("@");
		}
		else
		{
			printf("#");
		};
	}
	//打印食物
	gotoxy(food.X, food.Y);
		printf("X");

		//更新蛇尾巴
		gotoxy(tile_X, tile_Y);
		printf(" ");

		//检测是否循环状态
		if (isRool)
		{
			gotoxy(snake.body[0].x, snake.body[0].y);
				putchar('@');
		}
}

//死亡逻辑处理
void gameOver(int mode)
{
	//蛇撞自身后，蛇头再次显示
	if (mode == 1)
	{
		gotoxy(snake.body[0].x,snake.body[0].y);
		putchar('@');
	}
	gotoxy(0, HEIGHT + 1);
	printf("Game over!\n");
	system("pause");
	exit(0);
}

int main()
{
	//随机数种子
	srand((unsigned int)time(NULL));

	//初始化墙
	initWall();

	//初始化蛇
	initSnake();

	//初始化食物
	initFood();

	//更新画面
	update();

	//当前蛇移动的方向
	char key = 'd'; //默认向右方向
	char preKey = 'd';

	//在墙内蛇可以移动
	while (snake.body[0].x > 1 && snake.body[0].x <= WIDTH - 2 && snake.body[0].y >= 1 && snake.body[0].y <= HEIGHT - 2)
	{
		if (_kbhit()) //没有键盘输入，返回假，有就进入if判断
		{
			key = _getch();
		}
		
		//判断冲突方向
		if (key == 'd' && preKey == 'a' || key == 'a' && preKey == 'd' || key == 'w' && preKey == 's' || key == 's' && preKey == 'w')
		{
			key = preKey;
		}
		else
		{
			preKey = key;
		}
		switch (key)
		{
		case'a':
			offset_X = -1;
			offset_Y = 0;
			break;
		case'd':
			offset_X = 1;
			offset_Y = 0;
			break;
		case's':
			offset_X = 0;
			offset_Y = 1;
			break;
		case'w':
			offset_X = 0;
			offset_Y = -1;
			break;
		default:
			break;
		}
		
		//检测蛇是否吃到自身
		for (int i = 1; i < snake.size; i++)
		{
			if (snake.body[0].x == snake.body[i].x && snake.body[0].y == snake.body[i].y)
			{
				gameOver(1);
			}
		}

		//记录蛇尾位置
		tile_X = snake.body[snake.size - 1].x;
		tile_Y = snake.body[snake.size - 1].y;

		//蛇每节身体更新
		for (int i = snake.size - 1; i > 0; i--)
		{
			snake.body[i].x = snake.body[i - 1].x;
			snake.body[i].y = snake.body[i - 1].y;
		}
		//蛇头更新
		snake.body[0].x += offset_X;
		snake.body[0].y += offset_Y;

		//判断是否吃到食物
		if (snake.body[0].x == food.X && snake.body[0].y == food.Y)
		{
			snake.size++;//蛇身加长
			initFood();//食物重新设置
		}
		
		if (snake.body[0].x == tile_X && snake.body[0].y == tile_Y)
		{
			isRool = 1;
		}
		else
		{
			isRool = 0;
		}
		update();


		//睡眠
		Sleep(500);
	}
	
	gameOver(2);

	//system("pause");
	getchar();
	return EXIT_SUCCESS;
}