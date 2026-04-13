#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <vector>

#include "probsolver.h"
#include "options.h"

using namespace std;

/*
 * startClock is from program start solving
 * thisClock is from current problem start solving
 *
 * clock_t is high resolution but overflow after 3600s
 * time_t support bigger range but only count by seconds
 */
void writePerDuration(const Options& option, int probN, time_t startTime, clock_t thisClock , clock_t startClock )
{
		if(!option.simple)
		{
			printf ( "$%3d Done\n" , probN );
			//printf ( "time:%4lfs\ttotal:%ld\n", (double)(clock()-thisClock)/CLOCKS_PER_SEC, time(NULL)-startTime);
		}
		else
		{
			if( probN%100==0 )
				printf ( "$%3d Done\n" , probN );
				//printf("time:%4ld\t%11.6lf\n",time(NULL)-startTime,(double)(clock()-startClock)/CLOCKS_PER_SEC);
		}

		if(option.keeplog)
		{
			FILE* log = fopen( option.logFileName , "a+" );
			fprintf ( log , "%3d\t\t%11.6lf\n" , probN
					, (double)(clock()-thisClock)/CLOCKS_PER_SEC);
			fclose(log);
		}
}

void writeTotalDuration(const Options& option, time_t startTime, clock_t startClk )
{
	printf("Total:\n%4ld\t%11.6lf\n",time(NULL)-startTime,(double)(clock()-startClk)/CLOCKS_PER_SEC);
	if(option.keeplog)
	{
		FILE* log = fopen( option.logFileName , "a+" );
		fprintf(log,"Total:\n%4ld\t%11.6lf\n",time(NULL)-startTime,(double)(clock()-startClk)/CLOCKS_PER_SEC);
		fclose(log);
	}
}

int main(int argc , char *argv[])
{
	
	  
	Options option;
	if(!option.readOptions(argc, argv))
	{
		printf("\nAborted: Illegal Options.\n");
		return 0;
	}

	if(option.genLogFile())
	{
		printf("\nopen log(%s) and write info failed\n",option.logFileName);
		return 0;
	}

	clearFile(option.outputFileName);

	int *inputData;
	int probData[50*14];
	inputData = allocMem(1001*50*14);
	readFile(option.inputFileName,inputData);

	time_t startTime = time(NULL);
	clock_t startClk = clock();
	clock_t thisClk;

	NonogramSolver nngSolver;
	//nngSolver.setMethod(option.method);
	initialHash();
	Dual_for(i,j)
	  setBit(nngSolver.fp.u_board, i, j, BIT_UNKNOWN);

	vector<Board> answer;
	answer.resize(option.problemEnd-option.problemStart+1);
	//for( int probN = option.problemStart ; probN <= option.problemEnd ; ++probN )
	
	//�s�W
	//int totalpixels=0; 
	int total=0;
	int ProblemNumber=option.problemEnd;
	printf("Running problems from %d to %d\n", option.problemStart, option.problemEnd);
	for( int probN = option.problemStart ; probN <= option.problemEnd ; ++probN )
	{
		nngSolver.setMethod(option.method);
		thisClk = clock();
        getData( inputData ,probN ,probData );
	
		/*int a;
        for(a = 0;a < 700;a++){
        	printf("%3d",probData[a]);
		}
		printf("\n");*/ 
		
		if( !nngSolver.doSolve(probData) ){}
		Board ans = nngSolver.getSolvedBoard();
		total+=nngSolver.pixel;
		/*if( option.selfCheck && !checkAns(ans, probData) ) //�������� 
		{
			printf("Fatal Error: Answer not correct\n");
			return 1;
		}*/

		answer[probN-option.problemStart] = ans; 
		
		writePerDuration(option,probN,startTime,thisClk,startClk);
		
		
	}
	printf("Average pixel: %d\n",total/(option.problemEnd-option.problemStart+1));
	printf("Completed %d problems\n", option.problemEnd-option.problemStart+1);
	delete[] inputData;

    writeTotalDuration(option,startTime,startClk);
	
	for( int probN = option.problemStart, i = 0 ; probN <= option.problemEnd ; ++probN, ++i )
		printBoard(option.outputFileName, answer[i], probN);

	

	return 0;
}


