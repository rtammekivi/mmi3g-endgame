#include "scp.h"

int StarRec_UCS2strlen(const unsigned short *text)
{
    int len = 0;
    int ret = 0;

    if (text != NULL) {
        while (*text++ != 0) {
            len++;
        }
        ret = len;
    }
    return ret;
}
