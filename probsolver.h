#ifndef PROB_SOLVER_H
#define PROB_SOLVER_H

#include <deque>

#include "board.h"
#include "scanner.h"
#include "linesolve.h"
#include "fullyprobe.h"
#include "help.h"
#include "mirror.h"

using std::deque;

class NonogramSolver
{
	public:
		NonogramSolver() {}
		int doSolve(int *data);
		void setMethod(int n);
		void dfs(FullyProbe&,LineSolve&,Board);	
		void dfs_stack(FullyProbe&,LineSolve&,Board,int);
		Board getSolvedBoard(){ return ls.solvedBoard; }
		int pixel=0;
	//private:
		LineSolve ls;
		FullyProbe fp;
	private:
		bool finish;
		int times;
		int thres;
		int sw;
		deque<Board> queue[2];
		int depth_rec[626];
		//int max_depth;
		//int max_width;
		int flag = 0;
		Board original_b;
};

#endif

