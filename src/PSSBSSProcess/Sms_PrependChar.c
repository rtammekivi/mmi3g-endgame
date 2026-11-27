/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
void Sms_PrependChar(char c, char *buf, unsigned int size) __asm__("FUN_0815aaf0");

void Sms_PrependChar(char c, char *buf, unsigned int size)
{
    unsigned int i = size - 1;

    if (size > 1) {
        buf[i] = 0;
        while (--i != 0)
            buf[i] = buf[i - 1];
        buf[0] = c;
    }
}
