#include "../../include/models/datas.h"

typedef struct datetime{
	char* value;
	DateTimeTypes type;
}Datetime;

Datetime* initialize_datetime(){
	Datetime* datetime = malloc(sizeof(struct datetime));
	datetime->value = NULL;
	datetime->type = -1;
	return datetime;
}

Datetime* create_datetime(char* value, DateTimeTypes type){
    Datetime* new_datetime = initialize_datetime();

	set_datetime_value(new_datetime, value);
	set_datetime_type(new_datetime, type);

	return new_datetime;
}

/* SETTERS */

void set_datetime_value(Datetime* datetime, char* n_value){
	free(datetime->value);
	datetime->value = strdup(n_value);
}

void set_datetime_type(Datetime* datetime, DateTimeTypes n_type){
    datetime->type = n_type;
}

/* GETTERS */

char* get_datetime_value(Datetime* datetime){
    return datetime->value;
}

DateTimeTypes get_datetime_type(Datetime* datetime){
    return datetime->type;
}

/* DESTROY */
void destroy_datetime(Datetime* datetime){
    free(datetime->value);
    free(datetime);
}
