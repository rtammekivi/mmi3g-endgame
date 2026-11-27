/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char str_jointStereo[] __asm__("s_0838fb08");
extern const char str_stereo[] __asm__("s_0838fb18");
extern const char str_dualChannel[] __asm__("s_0838fb20");
extern const char str_mono[] __asm__("s_0838fb34");
extern const char str_unknown[] __asm__("s_0838fb3c");

const char *a2dp_channelModeStr(unsigned char mode) __asm__("FUN_08204f88");

const char *a2dp_channelModeStr(unsigned char mode)
{
    if (mode & 1)
        return str_jointStereo;
    if (mode & 2)
        return str_stereo;
    if (mode & 4)
        return str_dualChannel;
    if (mode & 8)
        return str_mono;
    return str_unknown;
}
