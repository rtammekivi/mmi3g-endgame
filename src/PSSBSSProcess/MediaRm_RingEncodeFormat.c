/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

extern const char s_0839990c[] __asm__("s_0839990c");
extern const char s_08399914[] __asm__("s_08399914");

int MediaRm_RingEncodeFormat(unsigned int f0, unsigned int channels, const unsigned int f8, const char *type, unsigned int *id) __asm__("FUN_0822f5a8");

int MediaRm_RingEncodeFormat(unsigned int f0, unsigned int channels, const unsigned int f8, const char *type, unsigned int *id)
{
    int ret = 0;

    if (f0 > 1)
        ret = -1;
    else if (channels > 15)
        ret = -1;
    else if (f8 - 1 > 15)
        ret = -1;
    else if (type == 0)
        ret = -1;
    else if (*type == 0)
        ret = -1;
    else if (id == 0)
        ret = -1;
    else if (*id != 0)
        ret = -1;
    else {
        if (StarRec_PAL_strncmp(type, s_0839990c, 6) != 0) {
            if (StarRec_PAL_strncmp(type, s_08399914, 5) == 0)
                *id ^= 1;
            else
                ret = -1;
        }
        if (ret == 0)
            *id = ((*id << 4 ^ (f8 - 1)) << 4 ^ channels) << 4 ^ f0;
    }
    return ret;
}
