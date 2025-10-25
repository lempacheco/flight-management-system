#include "../../include/models/passageiros.h"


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

/* DESTROY */
void destroyPassenger(Passenger* passenger){

	free(passenger->firstName);
	free(passenger->lastName);
	free(passenger->nationality);
	free(passenger->email);
	free(passenger->phone);
	free(passenger->address);
	free(passenger->photo);

	free(passenger);
}

/* MAIN TESTES */

/* int main(){

    Passenger* p = createPassenger(
        "777888999",
        "ANA",
        "ALMEIDA",
        "244-08",
        "PORTUGUESA",
        F,
        "ana@gmail.com",
        "888999000",
        "rua Alfredo",
        "aaaaa"
    );

    printf(
        "DN: %s\n"
        "First Name: %s\n"
        "Last Name: %s\n"
        "DOB: %s\n"
        "Nat: %s\n"
        "Genero: %d\n"
        "Email: %s\n"
        "Phone: %s\n"
        "Address: %s\n"
        "Photo: %s\n",
        getPassengerDocNumber(p),
        getPassengerFirstName(p),
        getPassengerLastName(p),
        getPassengerDob(p),
        getPassengerNationality(p),
        getPassengerGender(p),
		getPassengerEmail(p),
        getPassengerPhone(p),
        getPassengerAddress(p),
        getPassengerPhoto(p)
    );

    destroyPassenger(p);
    return 0;
}
 */
