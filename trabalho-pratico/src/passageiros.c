#include "../include/passageiros.h"
#include "../include/email.h"
#include "../include/date.h"

typedef enum gender {
	M,
	F,
	O
} Gender;

typedef struct passengers {
	int documentNumber[9]; // len = 9
	char* firstName;
	char* lastName;
	Datetime dob;
	char* nationality;
	Gender gender;
	Email email;
	int phone;
	char* address;
	char* photo; // path
} Passengers;
