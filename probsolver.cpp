#include "probsolver.h"

int first_FP;
int NonogramSolver::doSolve(int *data)
{
	Board b;
	
	extern vector<TempC> VtempC;//for cluemax ?????A?Bunknown-pixel queue?O??b global space, ??H?????C?D?M?? 
	extern uint64_t oldData[];  //added by kchuang for ??? propagate 
	 
	ls.load(data);
	fp.clear();
	
	VtempC.clear(); //for cluemax ?????A?Bunknown-pixel queue?O??b global space, ??H?????C?D?M?? 

// for FP1???q??clue max ??k?A??l??C??pixel clues???????I??	
//?p??row ??clues?????I???`?? 
    int row[25], column[25];
    for(int i=0;i<25;i++)
	{
	   	row[i] = 0;
	   	for(int a=0;a<14;a++)
		{
			row[i]+=ls.clue[25+i].num[a];
		}
	}
	  
	for(int j=0;j<25;j++)
	{
	   	column[j] = 0;
	   	for(int a=0;a<14;a++)
		{
			column[j]+=ls.clue[j].num[a];
		}
	}
	
	for(int i=0;i<25;i++)
	{
		for(int j=0;j<25;j++)
		{
			 ls.r[i*25+j].R=row[i];
			 ls.r[i*25+j].C=column[j];
			 ls.r[i*25+j].cal=ls.r[i*25+j].C + ls.r[i*25+j].R;
		     /*if(ls.r[i*25+j].R < ls.r[i*25+j].C)
					ls.r[i*25+j].cal=ls.r[i*25+j].R;
			 else 
					ls.r[i*25+j].cal=ls.r[i*25+j].C;*/
		}
	} 
//--------------------------------------------------------------------
    Dual_for(i,j)
       {
	    fp.gp[i][j][0] = fp.u_board;
	    fp.gp[i][j][1] = fp.u_board;
       }
	   
    VtempC.clear(); 
	first_FP = 1;
	if( SOLVED != fp2( fp , ls , b ) )
	{
		//char df[]="DFS.txt";
		//printBoard(df,b,1);
		//printf("enter dfs stack\n");
		finish = false;
		times = 0;
		thres = 20;
		sw = 0;
		//max_depth = 0;
		//max_width = 0;
		MEMSET_ZERO(depth_rec);
		fp.setting = 0; // MUL0 first 
		flag = 0;
		original_b = b;
		//char df[]="DFS";
		//printBoard(df,b,1);
		//pixel=debugBoard(b); //�s�W �C�LFP�ѥX���I 
		//dfs( fp , ls , b ); 
		//printf("pixel is: %d\n",pixel);
		
		//memcpy(b.oldData, oldData,sizeof(b.oldData));//added by kchuang for ??? propagate  
		// dfs_stack(fp,ls,b,0);
	} 
	else
	{
		//printf("no enter dfs stack\n");
		//pixel=debugBoard(b); //�s�W �C�LFP�ѥX���I 
		//printf("pixel is: %d\n",pixel);
	}
	
	/*
	if( finish != true )
	{
		
		printf("Error: ALL CONFLICT\n");
		return 0;
	}
	*/
	return 1;
}

void NonogramSolver::setMethod(int n)
{
	fp.method = n;
}

void NonogramSolver::dfs_stack(FullyProbe& fp,LineSolve& ls,Board b,int depth)
{
		extern vector<TempC> VtempC;// for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n
		extern vector<TempC> changeC; 
		std::vector<TempC> backup_upixels; // for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n 
		extern uint64_t oldData[];  //added by kchuang for ??? propagate 
		
		int res;
		
		
		if( flag == 0 && depth_rec[depth] > 120 ){ 
			flag = 2;
			//max_depth = 0; 
			//max_width = 0;
			//recover_b = b;
			//changeD.clear();
			//changeD = VtempC; 
			
	
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );

			fp.setting = 1;
			
			//printf("change to MUL 1   ");
			
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			
			dfs_stack(fp,ls,b,0);
		}
		else if( flag == 2 && depth_rec[depth] > 120 ){ 
			flag = 3;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_MIN_LOGD;
			
			//printf("change to CH_MIN_LOGD 1   ");
			
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);
		}
		else if( flag == 3 && depth_rec[depth] > 120 ){ 
			flag = 4;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.setting = 0;
			
			//printf("change to CH_MIN_LOGD 0   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);
		}
		else if(flag == 4 && depth_rec[depth] > 120){
			flag = 5;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_MIN_LOGM;
			
			//printf("change to NEW_CH_MIN_LOGD0   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 5 && depth_rec[depth] > 120){
			flag = 6;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.setting = 1;
			fp.method = CH_MIN_LOGM;
			
			//printf("change to NEW_CH_MIN_LOGD 1   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 6 && depth_rec[depth] > 120 ){  // 3
			flag = 7;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_MUL;
			
			//printf("MIDDLE DEFENCE MUL1   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		} 
		else if(flag == 7 && depth_rec[depth] > 1500){  
			flag = 8;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_MIN_LOGD;
			
			//printf("MIDDLE DEFENCE MINLOGD1   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 8 && depth_rec[depth] > 700 ){
			flag = 9;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_NEW_MIN_LOGD;
			
			//printf("MIDDLE DEFENCE NEW MINLOGD1   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 9 && depth_rec[depth] > 700 ){
			flag = 10;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.setting = 0;
			fp.method = CH_MUL;
			//printf("MIDDLE DEFENCE MUL0   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 10 && depth_rec[depth] > 2000 ){
			flag = 11;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_MIN_LOGD;
			//printf("MIDDLE DEFENCE MINLOGD0   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}
		else if(flag == 11 && depth_rec[depth] > 2500 ){
			flag = 12;
			//max_depth = 0; 
			//max_width = 0;
			b = original_b;
			getSize(b);
			fp.mainBoard = b;
			setBestPixel( fp , b );
			fp.method = CH_NEW_MIN_LOGD;
			//printf("MIDDLE DEFENCE NEW MINLOGD0   ");
			//printf("depth = %d ", depth );
			//printf("width = %d\n", depth_rec[depth]);
			
			MEMSET_ZERO(depth_rec);
			
			VtempC.clear();
			VtempC = changeC; 
			
			dfs_stack(fp,ls,b,0);	
		}

		
		/*
		if( depth > max_depth )
			max_depth = depth;
		
		
		if( depth_rec[depth] > max_width ){
			max_width = depth_rec[depth];
		}
		*/
		
		depth_rec[depth]++;
		//times++; //????????
		//printf("enterDFS\n");
		if (first_FP != 1)
		{
			//printf("enterif\n");
			res = fp2( fp , ls , b ); //??@?????I?s(?Pdosolve??P) 
			//printf("%d\n",getSize(b));
			if( res == SOLVED )
		    {
			//printf("== depth:%d(%d)\twidth:%d max_width = %d\n",depth,max_depth,depth_rec[depth], max_width);
			finish = true;
			return;
		    }

		    if( res == CONFLICT )
			    return;
		}
		else
		{
			first_FP = 0;
		}
		    
		
	
		
		

		Board b1 = fp.max_g1;
		Board b0 = fp.max_g0;

		backup_upixels = VtempC;// for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n 
		//memcpy(b0.oldData, oldData,sizeof(b0.oldData));//added by kchuang for ??? propagate 
		//memcpy(b1.oldData, oldData,sizeof(b1.oldData));//added by kchuang for ??? propagate
		
		dfs_stack(fp,ls,b0,depth+1);
		if( finish == true )
			return;
        VtempC.clear();// for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n 
        VtempC = backup_upixels;// for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n 
        backup_upixels.clear();// for cluemax ?????A?????global queue?B?C??FP?|?R???w???I??~??n 
	
		dfs_stack(fp,ls,b1,depth+1);
}

void NonogramSolver::dfs( FullyProbe& fp , LineSolve& ls , Board b )
{
	queue[sw].push_back(b);

	while(1)
	{
		//cout << queue[sw].size() << endl;
		times++;
		if( queue[sw].size() == 0 )
			sw = sw==1?0:1;
		Board current = queue[sw].back();
		queue[sw].pop_back();

		if( 0 ) // times % thres == 0 )
		{
			//if(times>=1000)printf("SW! %d\n",times);
			thres *= 2;
			int nsw = sw==1 ? 0 : 1;
			if( queue[nsw].size() != 0 )
			{
				queue[sw].push_back(current);
				current = queue[sw].front();
				queue[sw].pop_front();
			}
			sw = nsw;
		}

#ifdef MIRROR
		if( times % 1000 == 1 )
		{
			//puts("Fix");
			mirror t( fp , current , PATTERN_DROP_THRESHOLD );
			if( true == t.generatePattern(current , MAX_PERM) )
			{
				for( auto subBoard : t.pattern )
					queue.push_back(subBoard);
				current = queue.back();
				queue.pop_back();
			}
		}
#endif

		int res = fp2( fp , ls , current );
		if( res == SOLVED )
		{
			finish = true;
			return;
		}

		if( res == CONFLICT )
			continue;

		queue[sw].push_back(fp.max_g1);
		queue[sw].push_back(fp.max_g0);

		if( finish == true )
			return;
	}
}


