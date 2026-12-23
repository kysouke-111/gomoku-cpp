#include"gomoku.h"
#include<cstdlib>
#include<algorithm>
using namespace std;
int board[N][N] = { 0 };
int curPlayer = 1;
bool gameOver = false;
int winner = 0;
int winCells[5][2];
bool hasWinLine = false;
std::vector<Move>history;
int countDir(int r, int c, int dr, int dc, int who)
{
	int cnt = 0;
	for (int k = 0;k < 5;k++)
	{
		int rr = r + k * dr;
		int cc = c + k * dc;
		if (rr > N - 1 || cc > N - 1 || cc < 0 || rr < 0)break;
		if (board[rr][cc] != who)break;
		cnt++;
	}
	return cnt;
}
void findWinLine()
{
	int dr[4] = { 0,1,1,1 };
	int dc[4] = { 1,0,1,-1 };
	for (int i = 0;i < N;i++)
	{
		for (int j = 0;j < N;j++)
		{
			if (board[i][j] == 0)continue;
			int who = board[i][j];
			for (int d = 0;d < 4;d++)
			{
				int k;
				for (k = 0;k < 5;k++)
				{
					int rr = i + k * dr[d];
					int cc = j + k * dc[d];
					if (rr > N - 1 || cc > N - 1 || cc < 0 || rr < 0)break;
					if (board[rr][cc] != who)break;
					winCells[k][0] = rr;
					winCells[k][1] = cc;
				}
				if (k == 5)
				{
					hasWinLine = true;
					return;
				}

			}
		}
	}
}
bool isWin(int r, int c, int who)
{
	int dr[4] = { 0,1,1,1 };
	int dc[4] = { 1,0,1,-1 };
	for (int d = 0;d < 4;d++)
	{
		int a = countDir(r, c, dr[d], dc[d], who);
		int b = countDir(r, c, -dr[d], -dc[d], who);
		if (a + b - 1 >= 5)return true;
	}
	return false;
}
int lineScore(int r, int c, int who)
{
	const int dr[4] = { 0, 1, 1, 1 };
	const int dc[4] = { 1, 0, 1, -1 };
	int best = 0;
	for (int d = 0;d < 4;d++)
	{
		int n = countDir(r, c, dr[d], dc[d], who) + countDir(r, c, -dr[d], -dc[d], who) - 1;
		best = max(n, best);
	}
	return best;
}
int scoreOf(int n)
{
	if (n >= 5)return 10000;
	if (n == 4)return 1000;
	if (n == 3)return 100;
	if (n == 2)return 10;
	return 1;
}
int aiScore(int r, int c, int me)
{
	int opp = 3 - me;
	board[r][c] = me;
	int atk = lineScore(r, c, me);
	board[r][c] = opp;
	int def = lineScore(r, c, opp);
	board[r][c] = 0;
	int center = 10 - (std::abs(r - N / 2) + std::abs(c - N / 2));
	return scoreOf(atk) * 2 + scoreOf(def) + center;
}
void aiMove()
{
	int br = -1, bc = -1, best = -1;
	for (int r = 0;r < N;r++)
	{
		for (int c = 0;c < N;c++)
		{
			if (board[r][c] != 0)continue;
			int s = aiScore(r, c, curPlayer);
			if (s > best)
			{
				best = s;
				br = r;
				bc = c;
			}
		}
	}
	if (br < 0)return;
	board[br][bc] = curPlayer;
	history.push_back({ br,bc });
	if (isWin(br, bc, curPlayer))
	{
		gameOver = true;
		winner = curPlayer;
		findWinLine();
	}
	curPlayer = (curPlayer == 1) ? 2 : 1;
}
void undo()
{
	if (history.empty())return;
	Move last = history.back();
	history.pop_back();
	curPlayer = board[last.r][last.c];
	board[last.r][last.c] = 0;
	gameOver = false;
	winner = 0;
	hasWinLine = false;
}
void resetGame()
{
	for (int r = 0;r < 15;r++)
	{
		for (int c = 0;c < 15;c++)
		{
			board[r][c] = 0;
		}
	}
	history.clear();
	curPlayer = 1;
	gameOver = false;
	winner = 0;
	hasWinLine = false;
}
