#include "../../include/validations/validacoes.h"


int validateCode (char code[]){
	if (code == NULL) {
		return 1;
	}

	int i, r=0;

	for (i=0; r!=1 && code[i]!='\0'; i++){
		if(code[i]>90 || code[i]<65) {
			r=1;
		}
	}

	return r;
}

int validateIcao (char icao[]){
	if (icao[0] == '\0') {
		return 1;
	}

	int i, r=0;

	for (i=0; r!=1 && icao[i]!='\0'; i++){
		if(icao[i]>90 || icao[i]<65) {
			r=1;
		}
	}

	return r;
}

int validateEmail (char* email){
	if(email == NULL || strchr(email, '@') == NULL) return 1;

	int r=0;
	// check username

	int i, j, k;
	for (i=0; r!=1 && email[i]!='@' && email[i]!='\0'; i++){
	if (!((email[i]>= 'a' && email[i]<= 'z') || (email[i]>='0' && email[i]<='9') || email[i] == '.')) r=1;
	}

	// check <lstring>
    j = i + 1;
    if (email[j] == '.' || email[j] == '\0') return 1;
    for (; email[j] != '.' && email[j] != '\0'; j++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 1;
    }

	// check <rstring>
	j++;
	k = 0;
    for (; email[j] != '\0'; j++, k++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 1;
    }

    if (k < 2 || k > 3) r = 1;

	return r;
}

/* int validateLatitude (float latitude){
	if (!(latitude<=90 && latitude>=-90)) return 1;
}

int validateLongitude (float longitude){
	if (!(longitude<=180 && longitude>=-180)) return 1;
} */
