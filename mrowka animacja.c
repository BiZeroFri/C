#include <stdio.h>
#include <time.h>

#define N 30

int szachownica[N][N]={0};
int aimxy=0;
int x=N/2;
int y=N/2;

void wait(int ms)
{
	clock_t start = clock();
	clock_t dur = (ms * CLOCKS_PER_SEC) / 1000;
	
	while((clock() - start) < dur){
		;
	}
}

void spr_kolor()
{
    if(szachownica[x][y]==1)
    {
    	szachownica[x][y]=0;
    	aimxy++;
	}
    else if(szachownica[x][y]==0)
    {
    	szachownica[x][y]=1;
    	aimxy--;
	}
    
    if(aimxy>3)
    	aimxy=0;
    	
    if(aimxy<0)
    	aimxy=3;
}


void aim()
{
	// 0 - polnoc, 1 wschod, 2 poludnie, 3 zachod
	
	switch (aimxy)
	{
		case 0:
			x--;
		break;
		
		case 1:
			y--;
		break;
		
		case 2:
			x++;
		break;
		
		case 3:
			y++;
		break;
	}	
	
			
}

void pokaz()
{
    int i,j;
    
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            printf("%2d", szachownica[i][j]);
        }
        printf("\n");
    }
}

void linia()
{
    printf("__________\n");
}

int main()
{
    pokaz();
   
    szachownica[x][y]=1;
    
    
    int j;
    for(j=0; j<100;j++)
    {
    		
    wait(400);
    system("cls");
     
    aim();
    
    spr_kolor();
    
    pokaz();
    
    	
	}
    
    

    return 0;
}


