#include "scp.h"

int sIntegrity_Text(void *a, unsigned int index, const char **out) __asm__("FUN_0002c9c4");

int sIntegrity_Text(void *a, unsigned int index, const char **out)
{
    int ret = 0;

    if (a == NULL) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else {
        switch (index) {
        case 0:
            *out = "INTEGRITY_CHECK_INVALID";
            break;
        case 1:
            *out = "INTEGRITY_CHECK_OK";
            break;
        case 2:
            *out = "INTEGRITY_CHECK_WARNING";
            break;
        case 3:
            *out = "INTEGRITY_CHECK_ERROR";
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
