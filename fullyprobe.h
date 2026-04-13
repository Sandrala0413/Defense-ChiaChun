#ifndef FP_H
#define FP_H

//#include <set>

//using std::make_tuple;
//using std::get;
#include "set.h"
#include "linesolve.h"
#include "cdef.h"
#include "board.h"
struct TempC{    // (2) 每個點交會的行跟列的clues 中的黑點數，用Rc, Cc 代表
	
	int i=0;    //直行 
	int j=0;    //橫列 
	int n=0;    //i*25+j
	int cal=0;  //sum、max、min 
	int Rc=0;    
	int Cc=0;
						
};

class FullyProbe {
    public:
        Board gp[25][25][2];
        Board max_g0 , max_g1, u_board;
        int method;
        int setting;
		int PropagateCount=0;
		int probGtimes=0;
		int AfterProbePixels=0;
        myset P;
				myset oldP;

				// test
				Board mainBoard;
				double eigen[25][25];
				void clear(){ MEMSET_ZERO(eigen); }
};

double choose( int method , double mp1 , double mp0 );
int fp2( FullyProbe& , LineSolve& , Board& );
int fp2_one_run( FullyProbe& , LineSolve& , Board& );
int probe( FullyProbe& , LineSolve& , Board& , int , int );
int probe_one_run( FullyProbe& , LineSolve& , Board& , int , int );
int probeG( FullyProbe&  , LineSolve& ,  int , int , uint64_t );
int probeG_one_run( FullyProbe&  , LineSolve& ,  int , int , uint64_t );
void setBestPixel( FullyProbe& , Board& );

#endif
