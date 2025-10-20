#include "../include/utils.h"

int string2Int(char* str, int N){
	int r=0;
	int p;
	int i, j;
	for (i=0; i<N; i++){
		p=1;
		for (j=0; j<i; j++){
			p*=10;
		}
		r+=(int)(str[i]-'0') * p;
	}

	return r;
}
