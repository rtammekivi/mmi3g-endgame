/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "obcli.h"

void obcli_l2Event(struct obcli *c, unsigned char *ev) __asm__("FUN_08225ee8");
void obcli_l2Conf(struct obcli *c, unsigned char *ev) __asm__("FUN_082260b0");
void obcli_l2Close(struct obcli *c, unsigned char *ev) __asm__("FUN_08226244");
void obcli_l2Open(struct obcli *c, unsigned char *ev) __asm__("FUN_082262a0");
void obcli_l2Init(void) __asm__("FUN_082263a0");
void obcli_report(struct obcli *c, unsigned char id, int st, void *data, int len) __asm__("FUN_082263d4");

void obcli_l2Init(void)
{
    obcli_tab.open = obcli_l2Open;
    obcli_tab.event = obcli_l2Event;
    obcli_tab.conf = obcli_l2Conf;
    obcli_tab.close = obcli_l2Close;
}

void obcli_report(struct obcli *c, unsigned char id, int st, void *data, int len)
{
    unsigned char m[16];
}
