#include "../../include/models/passageiros.h"


typedef struct passenger {
	char document_number[10]; // 9 digits + '\0'
	const char* first_name;
	const char* last_name;
	Datetime* dob;
	const char* nationality;
	Gender gender;
	const char* email;
	const char* phone; // or static array
	const char* address;
	const char* photo; // path
} Passenger;


Passenger* create_passenger (char document_number[],
						    const char* first_name,
						    const char* last_name,
						    Datetime* dob,
						    const char* nationality,
						    Gender gender,
						    const char* email,
						    const char* phone,
						    const char* address,
						    const char* photo) {

	Passenger* passenger = initialize_passenger();

	set_passenger_doc_number(passenger, document_number);
	set_passenger_first_name(passenger, first_name);
	set_passenger_last_name(passenger, last_name);
	set_passenger_dob(passenger, dob);
	set_passenger_nationality(passenger, nationality),
	set_passenger_gender(passenger, gender);
	set_passenger_email(passenger, email);
	set_passenger_phone(passenger, phone);
	set_passenger_address(passenger, address);
	set_passenger_photo(passenger, photo);

	return passenger;

}

Passenger* initialize_passenger(){
	Passenger* passenger = malloc(sizeof(struct passenger));

	passenger->document_number[0] = '\0';
	passenger->first_name = NULL;
	passenger->last_name = NULL;
	passenger->dob = NULL;
	passenger->nationality = NULL;
	passenger->email = NULL;
	passenger->phone = NULL;
	passenger->address = NULL;
	passenger->photo = NULL;

	return passenger;
}

/* GETTERS */

char* get_passenger_doc_number (Passenger* passenger){
	return passenger->document_number;
}

const char* get_passenger_first_name (Passenger* passenger){
	return passenger->first_name;
}

const char* get_passenger_last_name (Passenger* passenger){
	return passenger->last_name;
}

Datetime* get_passenger_dob (Passenger* passenger){
	return passenger->dob;
}

const char* get_passenger_nationality (Passenger* passenger){
	return passenger->nationality;
}

Gender get_passenger_gender (Passenger* passenger){
	return passenger->gender;
}

const char* get_passenger_email(Passenger* passenger){
	return passenger->email;
}

const char* get_passenger_phone (Passenger* passenger){
	return passenger->phone;
}

const char* get_passenger_address (Passenger* passenger){
	return passenger->address;
}

const char* get_passenger_photo (Passenger* passenger){
	return passenger->photo;
}

/* SETTERS */

void set_passenger_doc_number (Passenger* passenger, char new_value[]){

	strcpy(passenger->document_number, new_value);
}

void set_passenger_first_name (Passenger* passenger, const char* new_value){

	free((void*)passenger->first_name);
	passenger->first_name = strdup(new_value);
}

void set_passenger_last_name (Passenger* passenger, const char* new_value){

	free((void*)passenger->last_name);
	passenger->last_name = strdup(new_value);
}

void set_passenger_dob (Passenger* passenger, Datetime* new_value){
	passenger->dob = new_value;
}

void set_passenger_nationality (Passenger* passenger, const char* new_value){

	free((void*)passenger->nationality);
	passenger->nationality = strdup(new_value);
}

void set_passenger_gender (Passenger* passenger, Gender new_value){

	passenger->gender = new_value;
}

void set_passenger_email (Passenger* passenger, const char* new_value){

	free((void*)passenger->email);
	passenger->email = strdup(new_value);
}

void set_passenger_phone (Passenger* passenger, const char* new_value){

	free((void*)passenger->phone);
	passenger->phone = strdup(new_value);
}

void set_passenger_address (Passenger* passenger, const char* new_value){

	free((void*)passenger->address);
	passenger->address = strdup(new_value);
}

void set_passenger_photo (Passenger* passenger, const char* new_value){

	free((void*)passenger->photo);
	passenger->photo = strdup(new_value);
}

/* DESTROY */
void destroy_passenger(Passenger* passenger){

	free((void*)passenger->first_name);
	free((void*)passenger->last_name);
	free((void*)passenger->nationality);
	free((void*)passenger->email);
	free((void*)passenger->phone);
	free((void*)passenger->address);
	free((void*)passenger->photo);
	if (passenger->dob)
        destroy_datetime(passenger->dob);

	free(passenger);
}

/* HELPERS */

Gender string_to_gender(char* gender){
    if (strcmp(gender, "F")) return F;
    else if (strcmp(gender, "M")) return M;
    else return O;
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
