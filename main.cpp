#define _CRT_SECURE_NO_WARNINGS
using namespace std;
#include<graphics.h>
#include "gomoku.h"
#include "render.h"
int main()
{
	bool aiMode = true;
	int aiTime = 0;
	initgraph(600, 680);
	setbkcolor (RGB(238, 206, 150));
	bool running = true;
	ExMessage msg;
	int mx = -1, my = -1;
	BeginBatchDraw();
	while (running)
	{
		while (running&&peekmessage(&msg, EM_MOUSE | EM_KEY))
		{
			if (msg.message == WM_KEYDOWN)
			{
				if(msg.vkcode== VK_ESCAPE){
					running = false;
					break;
				}
				if (msg.vkcode == 'U') {
					undo();
					if (aiMode)undo();
				}
				if (msg.vkcode == 'R')resetGame();
				if (msg.vkcode == 'M')aiMode=!aiMode;
			}
			if (msg.message == WM_MOUSEMOVE)
			{
				mx = msg.x;
				my = msg.y;
			}
			if (!gameOver &&(!aiMove||curPlayer==1)&& msg.message == WM_LBUTTONDOWN)
			{
				mx = msg.x;
				my = msg.y;
				int c = toGrid(msg.x);
				int r = toGrid(msg.y);
				if (r >= 0 && r < N && c >= 0 && c < N && board[r][c] == 0)
				{
					board[r][c] = curPlayer;
					history.push_back({ r,c });
					if (isWin(r, c, curPlayer))
					{
						gameOver = true;
						winner = curPlayer;
						findWinLine();
					}
					curPlayer = (curPlayer == 1) ? 2 : 1;
				}
			}
		}
		if (aiMove && !gameOver && curPlayer == 2)
		{
			if (++aiTime >= 20) {
				aiMove();
				aiTime = 0;
			}
		}
		drawAll();
		if (mx >= 0 && !gameOver)
		{
			drawHover(toGrid(my), toGrid(mx));
		}
		FlushBatchDraw();
		Sleep(10);
	}
	closegraph();
	return 0;
}



