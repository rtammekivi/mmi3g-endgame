/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct Phonetizer {
    char f0[824];
    char message[260];
};

extern const char s_0817a638[], s_0817a6fc[], s_0817a710[], s_0817a724[], s_0817a738[], s_0817a750[],
    s_0817a764[], s_0817a778[], s_0817a7a0[], s_0817a7b8[], s_0817a7cc[], s_0817a7d8[],
    s_0817a7ec[], s_0817a804[], s_0817a820[], s_0817a830[], s_0817a840[], s_0817a864[],
    s_0817a878[], s_0817a8c4[], s_0817a904[], s_0817a918[], s_0817a92c[];

int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strncpy(char *dst, const char *src, int size);
char *StarRec_PAL_strncat(char *dst, const char *src, int size);
void Phonetizer_SetError(struct Phonetizer *phonetizer, unsigned short err, const char *caller) __asm__("FUN_0810a234");

void Phonetizer_SetError(struct Phonetizer *phonetizer, unsigned short err, const char *caller)
{
    const char *text = s_0817a638;

    if ((err & 0x7f00) == 0x5300) {
        switch (err) {
        case 0xd310:
            text = s_0817a6fc;
            break;
        case 0x53d0:
            text = s_0817a710;
            break;
        case 0x53b1:
            text = s_0817a724;
            break;
        case 0x53b0:
            text = s_0817a738;
            break;
        case 0x53b2:
            text = s_0817a750;
            break;
        case 0x53d2:
            text = s_0817a764;
            break;
        case 0x53d1:
            text = s_0817a778;
            break;
        case 0xd305:
            text = s_0817a7a0;
            break;
        case 0xd3c2:
            text = s_0817a7b8;
            break;
        case 0xd3c0:
            text = s_0817a7cc;
            break;
        case 0xd3c1:
            text = s_0817a7d8;
            break;
        case 0xd38d:
            text = s_0817a7ec;
            break;
        case 0xd3db:
            text = s_0817a804;
            break;
        case 0xd3da:
            text = s_0817a820;
            break;
        case 0xd3dd:
            text = s_0817a830;
            break;
        case 0xd3de:
            text = s_0817a840;
            break;
        default:
            text = s_0817a864;
            break;
        }
    } else if ((err & 0x7f00) == 0x5100) {
        if (err == 0x518a)
            text = s_0817a878;
        else if (err == 0x518c)
            text = s_0817a8c4;
        else
            text = s_0817a904;
    } else if ((err & 0x7f00) == 0x5000) {
        text = s_0817a918;
    }
    StarRec_PAL_strncpy(phonetizer->message, text, 257 - StarRec_PAL_strlen(phonetizer->message));
    StarRec_PAL_strncat(phonetizer->message, s_0817a92c, 257 - StarRec_PAL_strlen(phonetizer->message));
    StarRec_PAL_strncat(phonetizer->message, caller, 257 - StarRec_PAL_strlen(phonetizer->message));
    phonetizer->message[256] = 0;
}
