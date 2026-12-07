
typedef struct {
    char * digits;
    size_t size;
    signed char sign;
} number_t;

void numCtor(number_t *num, signed char *digits_str);
