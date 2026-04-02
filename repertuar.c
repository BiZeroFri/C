#include <stdio.h>

struct repertuar{
	int pocz;
	int kon;
};

struct repertuar tab[11] =
{
	{9,11},
   	{8,12},
	{11,13},
	{10,12},
	{11,15},
	{12,16},
	{14,17},
	{16,18},
	{15,19},
	{18,21},
	{19,21},   
};


void sort()
{
	int i,j,k;
	struct repertuar temp;
	for(i=0;i<11;i++)
	{
		for(j=0;j<10;j++)
		{
			if(tab[j].pocz>tab[j+1].pocz)
			{
				temp=tab[j];
				tab[j]=tab[j+1];
				tab[j+1]=temp;
			}
		}
	}
	for(k=0;k<10;k++)
	{
		if(tab[k].pocz==tab[k+1].pocz)
			{
				if(tab[k+1].kon<tab[k].kon)
				{
				temp=tab[k];
				tab[k]=tab[k+1];
				tab[k+1]=temp;
				}
			}
	}
	
}
int ktore[11]={0};
int licznik=1;

void kinoman()
{
	int i;	
	ktore[0]=1;
	int pop=0;
	for(i=1;i<=11;i++)
	{
		if(tab[i].pocz>=tab[pop].kon)
		{
			ktore[i]=1;
			pop=i;
			licznik++;	
		}
	}
	
}

int main()
{
	sort();
	int i;
	printf("Repertuar: \n");
	for(i=0;i<11;i++)
	{
		printf("Pocz: %d, Kon: %d \n",tab[i].pocz, tab[i].kon);
	}

	kinoman();
	
	printf("Kinoman obejrzy: %d filmow\n",licznik);
	for(i=0;i<11;i++)
	{
		if(ktore[i]==1)
			printf("Pocz: %d, Kon: %d \n",tab[i].pocz, tab[i].kon);
	}
	
	
	return 0;
}
