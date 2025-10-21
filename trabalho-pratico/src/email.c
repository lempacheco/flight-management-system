#include "../include/email.h"

typedef struct email {
	const char* value;
} Email;

char* getUsername (Email e, char* r) {
	int i;
	int len = strlen(e.value);

	for (i=0; e.value[i] != '@'; i++);

	strncpy(r, e.value, i);
	r[i] = '/0';

	return r;
}

// ERROS
char* getDomain (Email e, char* r){
	int i;
	int len = strlen(e.value);

	for (i=0; e.value[i]!= '@'; i++);
	int lenDomain = len - i;


	strncpy(r, e.value, lenDomain);

	return r;
}

int setEmail (Email e, char* newValue){
	if (newValue == NULL ||  )
}