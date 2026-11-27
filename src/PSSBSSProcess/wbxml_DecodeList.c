/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

int wbxml_DecodeList(void *g, unsigned char kind)
{
    unsigned char i = 0;
    unsigned char n = wbxml_PopByte();
    struct wbxml_in *head = wbxml_g.cur->in;
    struct wbxml_in *p;

    for (p = head; p != 0; p = *(struct wbxml_in **)p) {
        if (i++ >= n) {
            wbxml_g.cur->in = p;
            if (wbxml_DecodeTable(g, kind) == 0) {
                wbxml_PushByte(i - 1);
                wbxml_g.cur->in = head;
                return 0;
            }
        }
    }
    wbxml_g.cur->in = head;
    return 1;
}
