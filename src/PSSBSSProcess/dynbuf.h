#include "btos.h"

struct dynbuf {
    char *data;
    unsigned len;
    unsigned cap;
};
