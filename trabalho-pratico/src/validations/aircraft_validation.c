#include "../../include/validations/aircraft_validation.h"

#include <string.h>
#include "../../include/validations/datetime_validation.h"
#include "../../include/validations/utils_validation.h"

int validate_aircraft_id(char* id){
    int len = strlen(id), i, r=1;

    if (len != 8) return 0;

    for (i=0; r && i<len; i++){
        if (i==2 && id[i] != '-') r=0;
        else if (i!=2 && ((id[i] < 'A' || id[i] > 'Z') && (id[i] < '0' || id[i] > '9'))) r=0;
    }

    return r;
}

int validate_aircraft(char **attributes, int size_attributes, int* today) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_datetime(attributes[3], today));
}
