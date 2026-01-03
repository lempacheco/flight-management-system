#include "../../include/validations/datetime_validation.h"
#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
#define DIGIT(c)    ((c) - '0')

int validate_datetime(const char *s, int* today) {
    int y, m, d, h, min;

    /* ---- YEAR ONLY: aaaa ---- */
    if (s[4] == '\0') {
        if (!(IS_DIGIT(s[0]) && IS_DIGIT(s[1]) &&
              IS_DIGIT(s[2]) && IS_DIGIT(s[3])))
            return 0;

        y = DIGIT(s[0])*1000 + DIGIT(s[1])*100 +
            DIGIT(s[2])*10   + DIGIT(s[3]);

        return y <= today[0];
    }

    /* ---- DATE / DATETIME: aaaa-mm-dd ---- */
    if (!(IS_DIGIT(s[0]) && IS_DIGIT(s[1]) &&
          IS_DIGIT(s[2]) && IS_DIGIT(s[3]) &&
          s[4] == '-' &&
          IS_DIGIT(s[5]) && IS_DIGIT(s[6]) &&
          s[7] == '-' &&
          IS_DIGIT(s[8]) && IS_DIGIT(s[9])))
        return 0;

    y = DIGIT(s[0])*1000 + DIGIT(s[1])*100 +
        DIGIT(s[2])*10   + DIGIT(s[3]);
    m = DIGIT(s[5])*10 + DIGIT(s[6]);
    d = DIGIT(s[8])*10 + DIGIT(s[9]);

    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > 31) return 0;

    /* ---- DATE ONLY ---- */
    if (s[10] == '\0') {
        if (y > today[0]) return 0;
        if (y == today[0] && m > today[1]) return 0;
        if (y == today[0] && m == today[1] && d > today[2]) return 0;
        return 1;
    }

    /* ---- DATETIME: aaaa-mm-dd hh:mm ---- */
    if (!(s[10] == ' ' &&
          IS_DIGIT(s[11]) && IS_DIGIT(s[12]) &&
          s[13] == ':' &&
          IS_DIGIT(s[14]) && IS_DIGIT(s[15]) &&
          s[16] == '\0'))
        return 0;

    h   = DIGIT(s[11])*10 + DIGIT(s[12]);
    min = DIGIT(s[14])*10 + DIGIT(s[15]);

    if (h < 0 || h > 23) return 0;
    if (min < 0 || min > 59) return 0;

    if (y > today[0]) return 0;
    if (y == today[0] && m > today[1]) return 0;
    if (y == today[0] && m == today[1] && d > today[2]) return 0;

    return 1;
}
