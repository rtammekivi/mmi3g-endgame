/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DB {
    char pad00[8];
    void *owner;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char s_empty[] __asm__("s_082e2660");
extern const char s_prefix[] __asm__("s_082e26e0");
extern const char s_unknownCode[] __asm__("s_082e2bf8");
extern const char s_err1[] __asm__("s_082e27c8");
extern const char s_err2[] __asm__("s_082e2780");
extern const char s_err3[] __asm__("s_082e27ac");
extern const char s_err4[] __asm__("s_082e2758");
extern const char s_err5[] __asm__("s_082e2b5c");
extern const char s_err6[] __asm__("s_082e27e8");
extern const char s_err7[] __asm__("s_082e280c");
extern const char s_err8[] __asm__("s_082e2730");
extern const char s_err9[] __asm__("s_082e2b7c");
extern const char s_err10[] __asm__("s_082e2848");
extern const char s_err11[] __asm__("s_082e2870");
extern const char s_err12[] __asm__("s_082e2820");
extern const char s_err13[] __asm__("s_082e28bc");
extern const char s_err14[] __asm__("s_082e2898");
extern const char s_err15[] __asm__("s_082e28e8");
extern const char s_err16[] __asm__("s_082e2908");
extern const char s_err17[] __asm__("s_082e2710");
extern const char s_err18[] __asm__("s_082e2ba8");
extern const char s_err19[] __asm__("s_082e2964");
extern const char s_err20[] __asm__("s_082e2988");
extern const char s_err21[] __asm__("s_082e2948");
extern const char s_err22[] __asm__("s_082e2bd0");
extern const char s_err23[] __asm__("s_082e299c");
extern const char s_err24[] __asm__("s_082e29b4");
extern const char s_err25[] __asm__("s_082e291c");
extern const char s_err26[] __asm__("s_082e2a5c");
extern const char s_err100[] __asm__("s_082e2a0c");
extern const char s_err101[] __asm__("s_082e2a34");
extern const char s_err102[] __asm__("s_082e29d8");
extern const char s_err103[] __asm__("s_082e2ad0");
extern const char s_err104[] __asm__("s_082e2a88");
extern const char s_err105[] __asm__("s_082e2b10");
extern const char s_err200[] __asm__("s_082e2b4c");

void sDB_OutputUniDBError(struct DB *db, int err) __asm__("FUN_080c10cc");

void sDB_OutputUniDBError(struct DB *db, int err)
{
    char buf[128];

    buf[0] = s_empty[0];
    memset(buf + 1, 0, 127);
    if (db == 0)
        return;
    StarRec_PAL_strcpy(buf, s_prefix);
    switch (err) {
    case 1:
        StarRec_PAL_strcat(buf, s_err1);
        break;
    case 2:
        StarRec_PAL_strcat(buf, s_err2);
        break;
    case 3:
        StarRec_PAL_strcat(buf, s_err3);
        break;
    case 4:
        StarRec_PAL_strcat(buf, s_err4);
        break;
    case 5:
        StarRec_PAL_strcat(buf, s_err5);
        break;
    case 6:
        StarRec_PAL_strcat(buf, s_err6);
        break;
    case 7:
        StarRec_PAL_strcat(buf, s_err7);
        break;
    case 8:
        StarRec_PAL_strcat(buf, s_err8);
        break;
    case 9:
        StarRec_PAL_strcat(buf, s_err9);
        break;
    case 10:
        StarRec_PAL_strcat(buf, s_err10);
        break;
    case 11:
        StarRec_PAL_strcat(buf, s_err11);
        break;
    case 12:
        StarRec_PAL_strcat(buf, s_err12);
        break;
    case 13:
        StarRec_PAL_strcat(buf, s_err13);
        break;
    case 14:
        StarRec_PAL_strcat(buf, s_err14);
        break;
    case 15:
        StarRec_PAL_strcat(buf, s_err15);
        break;
    case 16:
        StarRec_PAL_strcat(buf, s_err16);
        break;
    case 17:
        StarRec_PAL_strcat(buf, s_err17);
        break;
    case 18:
        StarRec_PAL_strcat(buf, s_err18);
        break;
    case 19:
        StarRec_PAL_strcat(buf, s_err19);
        break;
    case 20:
        StarRec_PAL_strcat(buf, s_err20);
        break;
    case 21:
        StarRec_PAL_strcat(buf, s_err21);
        break;
    case 22:
        StarRec_PAL_strcat(buf, s_err22);
        break;
    case 23:
        StarRec_PAL_strcat(buf, s_err23);
        break;
    case 24:
        StarRec_PAL_strcat(buf, s_err24);
        break;
    case 25:
        StarRec_PAL_strcat(buf, s_err25);
        break;
    case 26:
        StarRec_PAL_strcat(buf, s_err26);
        break;
    case 100:
        StarRec_PAL_strcat(buf, s_err100);
        break;
    case 101:
        StarRec_PAL_strcat(buf, s_err101);
        break;
    case 102:
        StarRec_PAL_strcat(buf, s_err102);
        break;
    case 103:
        StarRec_PAL_strcat(buf, s_err103);
        break;
    case 104:
        StarRec_PAL_strcat(buf, s_err104);
        break;
    case 105:
        StarRec_PAL_strcat(buf, s_err105);
        break;
    case 200:
        StarRec_PAL_strcat(buf, s_err200);
        break;
    default:
        StarRec_PAL_strcat(buf, s_unknownCode);
        break;
    }
    CDispatcher_SendError2Router(db->owner, buf);
}
