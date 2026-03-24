#pragma once
#include "wall.h"

//蛇的每个关节的结构体
struct BODY
{
	int x; //x坐标
	int y; //y坐标
};

//蛇的结构体
struct SNAKE
{
	struct BODY body[(WIDTH - 2) * (HEIGHT - 2)]; //保存蛇每个关节的一维数组
	int size;//蛇的长度
}snake; //snake是结构体变量，也就是蛇

int offset_X;//蛇移动方向x偏移量
int offset_Y;//蛇移动方向y偏移量

int tile_X;//蛇尾x坐标
int tile_Y;//蛇尾y坐标

int isRool;//蛇头尾循环标志，1是循环

//初始化蛇
void initSnake();