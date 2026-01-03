#include "../../include/validations/passenger_validation.h"

int validate_passenger_email (const char* email){
	if(email == NULL || strchr(email, '@') == NULL) return 0;

	int r=1;
	// check username

	int i, j, k;
	for (i=0; r==1 && email[i]!='@' && email[i]!='\0'; i++){
	if (!((email[i]>= 'a' && email[i]<= 'z') || (email[i]>='0' && email[i]<='9') || email[i] == '.')) r=0;
	}

	// check <lstring>
    j = i + 1;
    if (email[j] == '.' || email[j] == '\0') return 0;
    for (; r==1 && email[j] != '.' && email[j] != '\0'; j++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 0;
    }

	// check <rstring>
	j++;
	k = 0;
    for (; r==1 && email[j] != '\0'; j++, k++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 0;
    }

    if (k < 2 || k > 3) r = 0;

	return r;
}

int validate_passenger_document_number(char* document_number){
	int i,r=1;

    if (strlen(document_number)!=9) return 0;

    for(i=0; r==1 && i<9; i++){
        if (!(document_number[i]>='0' && document_number[i]<='9')) r = 0;
    }
	return r;
}

int validate_passenger_gender (const char* gender){
	return (strcmp(gender, "F")==0 ||
			strcmp(gender, "M")==0 ||
			strcmp(gender, "O")==0
		  );
}

/*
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
*/

int validate_passenger(char **attributes, int size_attributes, int* today) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_passenger_document_number(attributes[0]) &&
            validate_datetime(attributes[3], today) &&
            validate_passenger_email(attributes[6]) &&
            validate_passenger_gender(attributes[5])
           );
}
