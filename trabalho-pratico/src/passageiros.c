#include "../include/passageiros.h"


typedef struct passenger {
	char documentNumber[10]; // 9 digits + '\0'
	char* firstName;
	char* lastName;
	Datetime* dob;
	char* nationality;
	Gender gender;
	char* email;
	char* phone; // or static array
	char* address;
	char* photo; // path
} Passenger;


/* CREATE */

Passenger* createPassenger (char documentNumber[],
						    char* firstName,
						    char* lastName,
						    Datetime* dob,
						    char* nationality,
						    Gender gender,
						    char* email,
						    char* phone,
						    char* address,
						    char* photo) {

	Passenger* passenger = initializePassenger();

	setPassengerDocNumber(passenger, documentNumber);
	setPassengerFirstName(passenger, firstName);
	setPassengerLastName(passenger, lastName);
	setPassengerDob(passenger, dob);
	setPassengerNationality(passenger, nationality),
	setPassengerGender(passenger, gender);
	setPassengerEmail(passenger, email);
	setPassengerPhone(passenger, phone);
	setPassengerAddress(passenger, address);
	setPassengerPhoto(passenger, photo);

	return passenger;

}

Passenger* initializePassenger(){
	Passenger* passenger = malloc(sizeof(struct passenger));

	passenger->documentNumber[0] = '\0';
	passenger->firstName = NULL;
	passenger->lastName = NULL;
	passenger->nationality = NULL;
	passenger->email = NULL;
	passenger->phone = NULL;
	passenger->address = NULL;
	passenger->photo = NULL;

	return passenger;
}

/* GETTERS */

char* getPassengerDocNumber (Passenger* passenger){
	return passenger->documentNumber;
}

const char* getPassengerFirstName (Passenger* passenger){
	return passenger->firstName;
}

const char* getPassengerLastName (Passenger* passenger){
	return passenger->lastName;
}

Datetime* getPassengerDob (Passenger* passenger){
	return passenger->dob;
}

const char* getPassengerNationality (Passenger* passenger){
	return passenger->nationality;
}

Gender getPassengerGender (Passenger* passenger){
	return passenger->gender;
}

const char* getPassengerEmail(Passenger* passenger){
	return passenger->email;
}

const char* getPassengerPhone (Passenger* passenger){
	return passenger->phone;
}

const char* getPassengerAddress (Passenger* passenger){
	return passenger->address;
}

const char* getPassengerPhoto (Passenger* passenger){
	return passenger->photo;
}

/* SETTERS */

void setPassengerDocNumber (Passenger* passenger, char newValue[]){

	strcpy(passenger->documentNumber, newValue);
}

void setPassengerFirstName (Passenger* passenger, const char* newValue){

	free(passenger->firstName);
	passenger->firstName = strdup(newValue);
}

void setPassengerLastName (Passenger* passenger, const char* newValue){

	free(passenger->lastName);
	passenger->lastName = strdup(newValue);
}

void setPassengerDob (Passenger* passenger, Datetime* newValue){
	passenger->dob = newValue;
}

void setPassengerNationality (Passenger* passenger, const char* newValue){

	free(passenger->nationality);
	passenger->nationality = strdup(newValue);
}

void setPassengerGender (Passenger* passenger, Gender newValue){

	passenger->gender = newValue;
}

void setPassengerEmail (Passenger* passenger, const char* newValue){

	free(passenger->email);
	passenger->email = strdup(newValue);
}

void setPassengerPhone (Passenger* passenger, const char* newValue){

	free(passenger->phone); 
	passenger->phone = strdup(newValue);
}

void setPassengerAddress (Passenger* passenger, const char* newValue){

	free(passenger->address);
	passenger->address = strdup(newValue);
}

void setPassengerPhoto (Passenger* passenger, const char* newValue){

	free(passenger->photo);
	passenger->photo = strdup(newValue);
}

/*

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