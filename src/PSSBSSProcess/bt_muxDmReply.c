/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");

void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888");

void bt_muxDmReply(unsigned char m, unsigned char *p)
{
    if (p[1] != 31)
        bt_chSendFrame(31, m, p[0] >> 2);
}
