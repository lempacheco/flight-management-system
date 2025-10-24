#include "../include/utils.h"

int string2Int(const char* str, int N){
	int i, j=0, p=1, r=0;
	for (i=0; i<N; i++){
		for (; j<i; j++){
			p*=10;
		}
		r+=(int)(str[i]-'0') * p;
	}

	return r;
}

char* int2String(int i, int N){
	char* r = malloc(sizeof(char)*(N+1));

	int j;
	for (j=0; i; j++){
		r[j] = (i % 10) + '0';
		i /= 10;
	}
	r[N] = '\0';

	return r;
}

// separates string

char *myStrsep(char **stringp, const char *delim){
	if (*stringp == NULL) return NULL;

	char* start = *stringp;
	char* end = strpbrk(start, delim);

	if (end!=NULL){
		*end = '\0';
		*stringp = end + 1;
	}
	else{
		*stringp = NULL;
	}

	return start;
}

// separates lines and generates tokens

int parseLine (char *line, char* tokens[], int nTokens, const char *delim){
	int count = 0;

	char* token = myStrsep(&line, delim);

	while(token != NULL && count < nTokens) {
		tokens[count] = token;
		count++;

		token = myStrsep(&line, delim);
	}

	return count;
}

