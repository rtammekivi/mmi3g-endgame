/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
#define CHBSTRING_UNSIGNED_AT
#include "CSmsPdu.h"

unsigned char *CSmsPdu::findElement(int id, int occurrence)
{
    int count;
    unsigned position = 0;
    count = 0;
    while (position + 1 < m_headerLength) {
        unsigned char *element = m_header + position;
        if (element[0] == id) {
            count++;
            if (count == occurrence)
                return element;
        }
        position += element[1] + 2;
    }
    return 0;
}
