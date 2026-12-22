/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815e964[], s_0815ea7c[], s_0815ea90[], s_0815eaa8[], s_0815eac0[], s_0815eadc[], s_0815eaf0[],
    s_0815eb10[], s_0815eb30[], s_0815eb4c[], s_0815eb68[], s_0815eb80[], s_0815ea78[];

void DsrF_ReportState(int handle)
{
    unsigned int state = DSR_handles[handle]->state;
    char *message = StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815e964);
    const char *name = s_0815ea78;

    switch (state) {
    case 1:
        name = s_0815ea7c;
        break;
    case 2:
        name = s_0815ea90;
        break;
    case 3:
        name = s_0815eaa8;
        break;
    case 4:
        name = s_0815eac0;
        break;
    case 5:
        name = s_0815eadc;
        break;
    case 10:
        name = s_0815eaf0;
        break;
    case 11:
        name = s_0815eb10;
        break;
    case 12:
        name = s_0815eb30;
        break;
    case 13:
        name = s_0815eb4c;
        break;
    case 14:
        name = s_0815eb68;
        break;
    case 15:
        name = s_0815eb80;
        break;
    default:
        int2dezstr(state, message + StarRec_PAL_strlen(message));
        break;
    }
    StarRec_PAL_strcat(message, name);
}
