#include <stdio.h>

int sr;
int tab[10]={0,2,5,7,8,11,16,19,22,29};

int szukaj(int tab[],int l, int p, int n)
{
	
	
	while(l<=p)
	{
		int sr = (l+p)/2;
		
		if(tab[sr]==n)
			return sr;
			
		if(tab[sr]>n)
			p = sr-1;
			
		else
			l=sr+1;
	}
	
	return 0;
	
}
 main()
 {
 	int n;
 	printf("Jaka liczba: ");
 	scanf("%d", &n);
 	
 	if(szukaj(tab,0,9,n)==0)
 		printf("Twojej liczby nie ma na liscie");
 	else
 		printf("Twoja liczba jest na pozycji %d",szukaj(tab,0,9,n));
 	
 	
 return 0;	
 }
