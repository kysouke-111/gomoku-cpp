#pragma once
#include<vector>
const int N = 15;
const int GRID = 40;
const int MARGIN = 20;
struct Move {
	int r, c;
};
extern int board[N][N] ;
extern int curPlayer ;
extern bool gameOver ;
extern int winner ;
extern int winCells[5][2];
extern bool hasWinLine ;
extern std::vector<Move>history;
int countDir(int r, int c, int dr, int dc, int who);
void findWinLine();
bool isWin(int r, int c, int who);
void undo();
void resetGame();
int  lineScore(int r, int c, int who);
int  scoreOf(int n);
int  aiScore(int r, int c, int me);
void aiMove();