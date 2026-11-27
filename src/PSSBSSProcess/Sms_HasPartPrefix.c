/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int Sms_HasPartPrefix(const unsigned char *s) __asm__("FUN_0815a998");

int Sms_HasPartPrefix(const unsigned char *s)
{
    int i = 0;
    int state = 0;
    int ret = 0;

    while (s[0] != 0 && i < 10) {
        if (state == 0 && s[i] > '0' && s[i] <= '8')
            state = 1;
        else if (state == 1 && s[i] == '/')
            state = 2;
        else if (state == 2 && s[i] > '0' && s[i] <= '8')
            state = 3;
        else if (state == 3 && s[i] == ' ') {
            ret = 1;
            break;
        } else
            state = 0;
        i++;
    }
    return ret;
}
