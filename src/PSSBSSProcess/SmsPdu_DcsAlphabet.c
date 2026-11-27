/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int SmsPdu_DcsAlphabet(int dcs, int *alphabet) __asm__("FUN_0815a16e");

int SmsPdu_DcsAlphabet(int dcs, int *alphabet)
{
    int ret = 0;

    if (alphabet == 0) {
        ret = -1;
    } else if (dcs < 0) {
        *alphabet = 0;
        ret = -3;
    } else {
        *alphabet = 0;
        if (dcs == 0) {
            *alphabet = 1;
        } else if ((unsigned int)dcs < 0x80) {
            if (dcs & 0x20) {
                *alphabet = 3;
            } else {
                switch (dcs & 0x0c) {
                case 0:
                    *alphabet = 1;
                    break;
                case 4:
                    *alphabet = 3;
                    break;
                case 8:
                    *alphabet = 2;
                    break;
                default:
                    *alphabet = 0;
                    break;
                }
            }
        } else if ((unsigned int)(dcs - 0x80) < 0x40) {
            *alphabet = 0;
        } else if ((unsigned int)(dcs - 0xc0) < 0x20) {
            *alphabet = 1;
        } else if ((unsigned int)(dcs - 0xe0) < 0x10) {
            *alphabet = 2;
        } else if ((unsigned int)(dcs - 0xf0) < 0x10) {
            if ((dcs & 4) == 0)
                *alphabet = 1;
            else
                *alphabet = 3;
        } else {
            *alphabet = 0;
        }
    }
    return ret;
}
