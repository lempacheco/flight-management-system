#ifndef EMAIL_H
#define EMAIL_H

#include <string.h>

typedef struct email {
	const char* value;
} Email;


char* getUsername (Email e, char* r);
char* getDomain (Email e, char* r);

#endif
