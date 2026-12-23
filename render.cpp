#include"render.h"
#include<tchar.h>
#include <graphics.h>
#include"gomoku.h"
int pos(int i)
{
	return MARGIN + i * GRID;
}
int toGrid(int p)
{
	return (p - MARGIN + GRID / 2) / GRID;
}
void drawStone(int r, int c, int who)
{
	if (who == 1)
		setfillcolor(BLACK);
	else
		setfillcolor(WHITE);
	setlinecolor(BLACK);
	fillcircle(pos(c), pos(r), GRID / 2 - 2);
}
void drawGrid()
{
	setlinecolor(BLACK);
	for (int i = 0;i < N;i++)
	{
		line(pos(0), pos(i), pos(N - 1), pos(i));
		line(pos(i), pos(0), pos(i), pos(N - 1));
	}
}
void drawStones()
{
	for (int i = 0;i < N;i++)
	{
		for (int j = 0;j < N;j++)
		{
			if (board[i][j] != 0)
				drawStone(i, j, board[i][j]);
		}
	}
}
void drawHover(int r, int c)
{
	if (r < 0 || r >= N || c < 0 || c >= N)return;
	if (board[r][c] != 0)return;
	setlinecolor(RGB(70, 70, 70));
	circle(pos(c), pos(r), GRID / 2);
}
void drawStatus()
{
	setlinecolor(RGB(150, 120, 90));
	line(MARGIN, 606, 600 - MARGIN, 606);
	settextstyle(26, 0, _T("微软雅黑"));
	settextcolor(RGB(60, 60, 60));
	outtextxy(30, 628, curPlayer == 1 ? _T("●黑方落子") : _T("○白方落子"));
	TCHAR buf[32];
	_stprintf_s(buf, _T("第 %d 手"), (int)history.size());
	outtextxy(430, 628, buf);
}
void drawAll()
{
	cleardevice();
	drawGrid();
	drawStones();
	drawStatus();
	if (gameOver && hasWinLine)
	{
		setlinecolor(RED);
		for (int i = 0;i < 5;i++)
		{
			circle(pos(winCells[i][1]), pos(winCells[i][0]), GRID / 2 - 3);
		}
	}
	if (gameOver)
	{
		setbkmode(TRANSPARENT);
		settextstyle(40, 0, _T("微软雅黑"));
		settextcolor(RED);
		outtextxy(220, 270, winner == 1 ? _T("黑方胜利") : _T("白方胜利"));
	}
}