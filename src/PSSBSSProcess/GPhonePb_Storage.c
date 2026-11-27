/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern char s_pb_none[] __asm__("d_0835a79c+164");
extern char s_pb_sm[] __asm__("d_0835a79c+168");
extern char s_pb_me[] __asm__("d_0835a79c+172");
extern char s_pb_ld[] __asm__("d_0835a79c+176");
extern char s_pb_dc[] __asm__("d_0835a79c+180");
extern char s_pb_mc[] __asm__("d_0835a79c+184");
extern char s_pb_rc[] __asm__("d_0835a79c+188");
extern char s_pb_on[] __asm__("d_0835a79c+192");
extern char s_pb_fd[] __asm__("d_0835a79c+196");
extern char s_pb_en[] __asm__("d_0835a79c+200");
extern char s_pb_ta[] __asm__("d_0835a79c+204");
extern char s_pb_ap[] __asm__("d_0835a79c+208");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

char *GPhonePb_StorageName(unsigned int storage) __asm__("FUN_081a3cdc");
int GPhonePb_StorageId(const char *name, int *storage) __asm__("FUN_081a3d78");

char *GPhonePb_StorageName(unsigned int storage)
{
    char *s = s_pb_none;
    switch (storage) {
    case 0:
        s = s_pb_sm;
        break;
    case 1:
        s = s_pb_me;
        break;
    case 2:
        s = s_pb_ld;
        break;
    case 3:
        s = s_pb_dc;
        break;
    case 4:
        s = s_pb_mc;
        break;
    case 5:
        s = s_pb_rc;
        break;
    case 7:
        s = s_pb_on;
        break;
    case 8:
        s = s_pb_fd;
        break;
    case 9:
        s = s_pb_en;
        break;
    case 10:
        s = s_pb_ta;
        break;
    case 11:
        s = s_pb_ap;
        break;
    }
    return s;
}

int GPhonePb_StorageId(const char *name, int *storage)
{
    int ret = 0;
    if (StarRec_PAL_strcmp(s_pb_sm, name) == 0)
        *storage = 0;
    else if (StarRec_PAL_strcmp(s_pb_me, name) == 0)
        *storage = 1;
    else if (StarRec_PAL_strcmp(s_pb_ld, name) == 0)
        *storage = 2;
    else if (StarRec_PAL_strcmp(s_pb_dc, name) == 0)
        *storage = 3;
    else if (StarRec_PAL_strcmp(s_pb_mc, name) == 0)
        *storage = 4;
    else if (StarRec_PAL_strcmp(s_pb_rc, name) == 0)
        *storage = 5;
    else if (StarRec_PAL_strcmp(s_pb_on, name) == 0)
        *storage = 7;
    else if (StarRec_PAL_strcmp(s_pb_fd, name) == 0)
        *storage = 8;
    else if (StarRec_PAL_strcmp(s_pb_en, name) == 0)
        *storage = 9;
    else if (StarRec_PAL_strcmp(s_pb_ta, name) == 0)
        *storage = 10;
    else if (StarRec_PAL_strcmp(s_pb_ap, name) == 0)
        *storage = 11;
    else {
        *storage = 12;
        ret = -1;
    }
    return ret;
}
