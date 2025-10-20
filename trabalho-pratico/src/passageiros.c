#include "../include/passageiros.h"

typedef enum gender {
	M,
	F,
	O
} Gender;

typedef struct email {
	char* email;
} Email;

typedef struct passengers {
	int documentNumber[9];
	char* firstName;
	char* lastName;
	Date dob;
	char* nationality;
	Gender gender;
	Email email;
	int phone;
	char* address;
	//photo;
} Passengers;
