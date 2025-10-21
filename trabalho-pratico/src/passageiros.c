#include "../include/passageiros.h"


typedef struct passenger {
	int documentNumber[9]; // len = 9
	char* firstName;
	char* lastName;
	Datetime* dob;
	char* nationality;
	Gender gender;
	char* email;
	int phone;
	char* address;
	char* photo; // path
} Passenger;

/* #include "../include/email.h"


const char* getUsername (Email* e, char* r) {
	int i;

	for (i=0; e.value[i] != '@'; i++);

	strncpy(r, e.value, i);
	r[i] = '\0';

	return r;
}

// ERROS
const char* getDomain (Email* e, char* r){
	int i;
	int len = strlen(e.value);

	for (i=0; e.value[i]!= '@'; i++);
	int lenDomain = len - i;


	strncpy(r, (e.value)+(i+1), lenDomain);

	return r;
}

int setEmail (Email* e, char* newValue){
	int i, j, k, r=0;
	if (newValue == NULL ||  strchr(newValue, '@') == NULL) {
		printf("Erro, email inválido");
		return 1;
	}
	// check username
	for (i=0; newValue[i]!= '@' && r!=1; i++){
		if (newValue[i]<48 || newValue[i]>57 ||newValue[i]<97 || newValue>122){
			printf("Erro, email inválido");
			r=1;
		}
	}
	// check <lstring>
	for (j=i+1; newValue[j]!='.' && r!=1; j++){
		if (newValue[i]<97 || newValue>122 || newValue[i] == NULL){
			printf("Erro, email inválido");
			r=1;
		}
	}
	// check <rstring>
	for(j=j+1, k=0; newValue[j]!=NULL && r!=1; j++, k++){
		if (newValue[i]<97 || newValue>122){
			printf("Erro, email inválido");
			r=1;
		}
	}

	if(1>=k>3) {
		printf("Erro, email inválido");
		return 1;
	}

	(e.value) = malloc(sizeof(char)*j);
	strcpy(e.value, newValue);

	return 0;
}

 */