#include "scp.h"

int sIntegrity_Status(void *a, unsigned int index, const char **out) __asm__("FUN_0002ca2c");

int sIntegrity_Status(void *a, unsigned int index, const char **out)
{
    int ret = 0;

    if (a == NULL) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else {
        switch (index) {
        case 0:
            *out = "INTEGRITY_OK";
            break;
        case 2:
            *out = "INTEGRITY_BUSY";
            break;
        case 4:
            *out = "INTEGRITY_ABORTED";
            break;
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
            *out = "INTEGRITY_ERROR";
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
