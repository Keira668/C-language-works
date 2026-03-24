#include"food.h"

//设置食物位置
void initFood()
{
	int flag = 0; //0 代表没有冲突

	while (1)
	{
		flag = 0;

		//随机食物位置
		food.X = rand() % (WIDTH - 2) + 1;
		food.Y = rand() % (HEIGHT - 2) + 1;

		//检测位置是否和蛇发生冲突
		for (int i = 0; i < snake.size; i++)
		{
			if (snake.body[i].x == food.X && snake.body[i].y == food.Y)
			{
				flag = 1;
				break;
			}
		}
		//如果通过上述检测后，flag依然为0，说明食物没有和蛇发生位置冲突
		if (flag == 0)
		{
			break;
		}
	}
}