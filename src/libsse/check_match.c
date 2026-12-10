typedef struct {
    char pad0[14];
    unsigned short f14;
    char pad16[4];
    unsigned short f20;
    unsigned short f22;
} Cfg;

extern char *StarRec_PAL_strcpy(char *dst, const char *src);

int check_match(Cfg *a, Cfg *b, char *msg)
{
    int ret = 0;

    if (a->f20 != 0 && b->f20 != 0 && b->f20 != a->f20) {
        StarRec_PAL_strcpy(msg, "SpeechSampleRate input/bsd config mismatch");
        ret = 0x307;
    }
    if (a->f22 != 0 && b->f22 != 0 && b->f22 != a->f22) {
        StarRec_PAL_strcpy(msg, "FrameShift input/bsd config mismatch");
        ret = 0x307;
    }
    if (a->f14 != 0 && b->f14 != 0 && b->f14 != a->f14) {
        StarRec_PAL_strcpy(msg, "MicInChannelCount input/bsd config mismatch");
        ret = 0x307;
    }
    return ret;
}
