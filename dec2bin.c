#include <stdio.h>


void dec2bin(int n)
{
	if(n==0)
		return;
		
	
	dec2bin(n/2);
	printf("%d", n%2);
}

int main()
{
	int n;
	
	printf("POdaj liczbe: ");
	scanf("%d", &n);
	
	dec2bin(n);
	
	
	return 0;
}
