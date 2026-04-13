//unknown pixel queue ���C��board��@���A�ӬO�ئ��@global queue�A�B�C�� FP�ɧ�w���I�q queue �������A�f�tDFS���q���U�@�hrecursive call �� back up current queue,
//�H�Kbacktacking��queue���e�|���� 
// �ڭק�L�H���ɳt�ת����� �Aprobsolver.cpp �� probsolver.h �]�����ק�A��clue max ����r search  
#include "fullyprobe.h"
#include "linesolve.h"
#include "board.h"
#include "probsolver.h"
#include <cstdio>
#include <algorithm>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
#include <vector>
#include <stdlib.h>
#include <algorithm>

using namespace std;

std::vector<TempC> VtempC;
std::vector<TempC> changeC;
std::vector<TempC> newupixels;
uint64_t oldData[50]; //added by kchuang for ��� propagate 

bool cmp(const TempC &a,const TempC &b)  
{
   //return a.cal<b.cal ;    //����k  �p��j (����) 
   return a.cal>b.cal ;    //����k  �j��p (�k��) 
} 


int fp2 ( FullyProbe& fp , LineSolve& ls , Board& board) //�u�ƧǤ@����
{
    int res;
	
	res = propagate( ls , board); //�u�ݭn���Ĥ@���Y�i 
	if( res != INCOMP )
		return res;
	fp.PropagateCount=debugBoard(board);
	//printf("propaagate: %d \n",fp.PropagateCount);
	//memcpy(oldData,board.data,sizeof(board.data));//added by kchuang for ��� propagate 
	
	fp.P.clear();
	
	if (VtempC.empty())
	{
	 int forcount=0;
	 TempC tc[625]; 
	  
	 Dual_for(i,j)
		if( getBit( board,i,j ) == BIT_UNKNOWN )   
		{
				tc[forcount].i=i;
				tc[forcount].j=j;
				tc[forcount].n=i*25+j;
		
				tc[forcount].Rc=ls.r[i*25+j].R;
				tc[forcount].Cc=ls.r[i*25+j].C;
				tc[forcount].cal=ls.r[i*25+j].cal;
					
				VtempC.push_back(tc[forcount]);
				forcount++;
			
		}
	
   	sort(VtempC.begin(), VtempC.end(),cmp);
	changeC.clear();
   	changeC = VtempC; 
	}
	
	vector<TempC>::iterator VCiter;
	
    newupixels.clear();
	for(unsigned i = 0 ; i < VtempC.size() ; i++)
	{
	 if (getBit( board, VtempC.at(i).i, VtempC.at(i).j ) == BIT_UNKNOWN ) 
	   {
	   	//printf("Probe i = %d  j = %d",VtempC.at(i).i,VtempC.at(i).j); //��Xprobe����i,j
		newupixels.push_back(VtempC.at(i));
		fp.gp[VtempC.at(i).i ][VtempC.at(i).j ][0] = fp.gp[VtempC.at(i).i ][VtempC.at(i).j][1] = board;
		setBit( fp.gp[VtempC.at(i).i][VtempC.at(i).j][0], VtempC.at(i).i , VtempC.at(i).j, BIT_ZERO );
	    setBit( fp.gp[VtempC.at(i).i][VtempC.at(i).j][1], VtempC.at(i).i , VtempC.at(i).j, BIT_ONE );
		//memcpy(fp.gp[VtempC.at(i).i ][VtempC.at(i).j ][0].oldData,oldData,sizeof(oldData));
		//memcpy(fp.gp[VtempC.at(i).i ][VtempC.at(i).j ][1].oldData,oldData,sizeof(oldData));
		res = probe( fp , ls , board , VtempC.at(i).i , VtempC.at(i).j);
		fp.probGtimes++;
		if( res == SOLVED ||res == CONFLICT)
			return res;
	   }
	}
	fp.AfterProbePixels=debugBoard(board);
	//printf("\n\n"); 
	VtempC.clear(); 
	VtempC = newupixels;
	//newupixels.clear();
	
//fp2	
	/*if( !fp.oldP.isEmpty() )
			{
				while(1)
	             {
	              int p = fp.oldP.begin();
		          if( p == -1 )
		            {
			         break;
			        }
			      else
			        {
			         if( getBit(board,p/25,p%25)==BIT_UNKNOWN )
		              {
					   res = probe( fp , ls , board , p/25 , p%25);
			           if( res == SOLVED || res == CONFLICT )
				         return res;
		              }
					}
		         }
		         fp.oldP.clear();
		  }    */ 
//fp2   
	getSize(board);
	//usleep(100000);
	//system("clear");
	//debugBoard(board);
	

	fp.mainBoard = board;
	setBestPixel( fp , board );

	return INCOMP;
}


void setBestPixel( FullyProbe& fp , Board& board )
{
	//auto max = make_tuple(0,0,0);
	int max[3]={0,0,0};
	double maxPixel = -9E10;

	Dual_for(i,j)
		if( getBit(board,i,j) == BIT_UNKNOWN )
		{
			for( int k = 0 ; k < 50 ; ++k )
			{
				fp.gp[i][j][0].data[k] &= board.data[k];
				fp.gp[i][j][1].data[k] &= board.data[k];
			}

			getSize(fp.gp[i][j][1]);
			getSize(fp.gp[i][j][0]);

//#define AAAA
#ifdef AAAA
			double maxEigen = 0;
		  Dual_for(i,j)
			{
				if( fp.eigen[i][j] <= 1 )
					fp.eigen[i][j] = 1;
				if( fp.eigen[i][j] > maxEigen )
					maxEigen = fp.eigen[i][j];
			}
			Dual_for(i,j)
			{
				if( getBit(fp.gp[i][j][1],i,j) != getBit(fp.mainBoard,i,j) )
					fp.gp[i][j][1].size *= (2-fp.eigen[i][j]/maxEigen)/2;
				if( getBit(fp.gp[i][j][0],i,j) != getBit(fp.mainBoard,i,j) )
					fp.gp[i][j][0].size *= (2-fp.eigen[i][j]/maxEigen)/2;
			}
#endif

			double ch = choose( fp.method , 
						fp.gp[i][j][1].size-board.size ,
						fp.gp[i][j][0].size-board.size );
			

			if( ch > maxPixel ) 
			{
				//max = make_tuple(i,j, fp.gp[i][j][0].size > fp.gp[i][j][1].size ? 0 : 1);
				max[0] = i;
				max[1] = j;
				if(fp.setting == 0){
					max[2] = fp.gp[i][j][0].size < fp.gp[i][j][1].size ? 0 : 1;
				}
				else{
					max[2] = fp.gp[i][j][0].size > fp.gp[i][j][1].size ? 0 : 1;
				}
				maxPixel = ch;
			}
		} // big if end

	//printf("select %d %d %lf\n" , get<0>(max) , get<1>(max) , maxPixel );
	fp.max_g0 = fp.gp[max[0]][max[1]][max[2]];
	fp.max_g1 = fp.gp[max[0]][max[1]][!max[2]];

#ifdef AAAA
	Dual_for(i,j)
	{
		if( getBit(fp.max_g0,i,j) != getBit(fp.mainBoard,i,j) )
			fp.eigen[i][j]++;
		if( getBit(fp.max_g1,i,j) != getBit(fp.mainBoard,i,j) )
			fp.eigen[i][j]++;
	}
#endif
}

#define vlog(x) (log(x+1)+1)
double choose( int method , double mp1 , double mp0 )
{
	//if(mp1<=0)mp1=0;
	//if(mp0<=0)mp0=0;
	//printf("mp1=%d mp0=%d\n",mp1,mp0);
	switch(method)
	{
		case CH_SUM:
			return mp1+mp0;
			break;
		case CH_MIN:
			return min(mp1,mp0);
			break;
		case CH_MAX:
			return max(mp1,mp0);
			break;
		case CH_MUL:
			return ++mp1 * ++mp0;
			break;
		case CH_SQRT:
			return min(mp1,mp0)+sqrt( max(mp1,mp0)/(min(mp1,mp0)+1));
			break;
		case CH_MIN_LOGM:
			return min(mp1,mp0)+vlog(mp1)*vlog(mp0);
			break;
		case CH_MIN_LOGD:
			return min(mp1,mp0)+abs(vlog(mp1)-vlog(mp0));
			break;
		case CH_NEW_MIN_LOGD:
			return min(mp1,mp0)+vlog(abs(mp0-mp1)+1);
			break;
		default:
			return ++mp1*++mp0;
	}
}

int probe( FullyProbe& fp , LineSolve& ls , Board &board , int pX ,int pY )    //0-624   0-24  0-24 
{
	/*
	char filename[]="log_dots_changed.txt";
    fstream fprint;
    fprint.open(filename, ios::out|ios::app);
    
	countt++;
	fprint << countt<< " time in probe :"<< endl<<endl;//�g�J�r��
	*/
	for( int i = 0 ; i < 50 ; ++i )
	{
		fp.gp[pX][pY][0].data[i] &= board.data[i];
		fp.gp[pX][pY][1].data[i] &= board.data[i];
	}
	
//	fprint << "Paint 0 ok   "<<"pX: " << pX<< "  pY: " << pY << endl;
	
	int p0 = probeG( fp ,ls ,pX ,pY ,BIT_ZERO );
	if( p0 == SOLVED )
	{
	//	fprint << "\tPaint 0 ok   "<<"pX: " << pX+1<< "  pY: " << pY+1 << endl<<endl;
		return SOLVED;
	}
	
	int p1 = probeG( fp ,ls ,pX ,pY ,BIT_ONE );
	if( p1 == SOLVED )
	{
	//	fprint << "\tPaint 1 ok   "<<"pX: " << pX+1<< "  pY: " << pY+1 << endl<<endl;
		return SOLVED;
	}

	if( p0==CONFLICT && p1==CONFLICT )
	{
		return CONFLICT;
	}
	else if( p1==CONFLICT )
	{
		board = fp.gp[pX][pY][0];
		//memcpy(oldData,board.data,sizeof(board.data));//added by kchuang for ��� propagate 
	}
	else if( p0==CONFLICT )
	{
		board = fp.gp[pX][pY][1];
		//memcpy(oldData,board.data,sizeof(board.data));//added by kchuang for ��� propagate 
	}
	else
	{	
	//	fprint << "\tPaint 0 1 merge   "<<"pX: " << pX+1<< "  pY: " << pY+1 << endl<<endl;
		//memcpy(oldData,board.data,sizeof(board.data));//added by kchuang for ��� propagate 
		for ( int i = 0 ; i < 50 ; ++i ){
			board.data[i] = fp.gp[pX][pY][0].data[i] | fp.gp[pX][pY][1].data[i];
			
		//	fprint <<"\ti: "<<i<< "\tboard.data[i]   "<<board.data[i]<< endl;
		//	getBit(board,p/25,p%25)
		}
			
	}
//	fprint.close();
	return INCOMP;
	
}

int probeG( FullyProbe& fp ,LineSolve& ls ,int pX ,int pY ,uint64_t pVal )
{
	pVal -= BIT_ZERO;
	Board newG = fp.gp[pX][pY][pVal];
	int newGstate = propagate(ls , newG );
	if( newGstate == SOLVED || newGstate == CONFLICT )
		return newGstate;
//fp2 
    /*for( int _x = 0 ; _x < 25 ; ++_x )
	{
		uint64_t tmp = newG.data[_x] ^fp.gp[pX][pY][pVal].data[_x];
		if( !tmp )
			continue;

		int pos = 0;

		while( 0 != (pos=__builtin_ffsll(tmp)) )
		{
			pos--;
			tmp &= tmp-1;
			int _y = pos>>1,
				_v = pos&1;

			if(_x!=pX&&_y!=pY)
			{
				fp.oldP.insert( _x*25 + _y );
				setBit( fp.gp[_x][_y][_v] , pX , pY , ( !(pVal==0) ? BIT_ZERO : BIT_ONE ) );
			}
		}
	} */ 
//fp2 
	fp.gp[pX][pY][pVal] = newG;

	return newGstate;
}
