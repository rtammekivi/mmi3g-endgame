/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_Unpack7bit(const unsigned char *src, unsigned int srcLen, unsigned int skip, unsigned char *dst,
                      unsigned int dstLen) __asm__("FUN_0815a468");

int SmsPdu_Unpack7bit(const unsigned char *src, unsigned int srcLen, unsigned int skip, unsigned char *dst,
                      unsigned int dstLen)
{
    unsigned int acc = 0;
    unsigned int i = 0;
    int ret = 0;
    unsigned int shift = 0;
    unsigned int count = 0;
    unsigned int out = 0;
    unsigned int c;

    for (i = 0; i < srcLen; i++) {
        acc |= src[i] << shift;
        c = acc & 0x7f;
        if (count++ >= skip) {
            if (out < dstLen) {
                if (c == 0)
                    c = 0x80;
                dst[out++] = c;
            } else {
                ret = -2;
                break;
            }
        }
        shift++;
        acc >>= 7;
        if (shift > 6) {
            c = acc & 0x7f;
            if (count++ >= skip) {
                if (out < dstLen) {
                    if (c == 0)
                        c = 0x80;
                    dst[out++] = c;
                } else {
                    ret = -2;
                    break;
                }
            }
            acc >>= 7;
            shift = 0;
        }
    }
    return ret;
}
