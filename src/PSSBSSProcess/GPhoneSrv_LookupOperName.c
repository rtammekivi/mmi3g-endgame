/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvOperDb {
    char name[20];
    char mccMnc[20];
    void *fp;
};

struct GPhoneSrvOperDbHdr {
    unsigned int count;
    unsigned int size;
};

extern struct GPhoneSrvOperDbHdr gphonesrv_operdb_hdr __asm__("d_083b7dac");
extern const char s_fmtCode[] __asm__("d_08351e4f+61");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_fseek(void *fp, long off, int whence) __asm__("FUN_080485b0");
unsigned int StarRec_PAL_fread(void *p, unsigned int size, unsigned int n, void *fp) __asm__("FUN_08048188");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");

int GPhoneSrv_LookupOperName(struct GPhoneSrvOperDb *db, const char *code) __asm__("FUN_0816233c");

int GPhoneSrv_LookupOperName(struct GPhoneSrvOperDb *db, const char *code)
{
    unsigned char hdr[6];
    unsigned char *ids;
    char *names = 0;
    int mcc;
    int mnc;
    unsigned int key;
    unsigned int val;
    int lo;
    int hi;
    int mid;
    unsigned int k;
    int i;

    if (StarRec_PAL_strcmp(db->mccMnc, code) == 0)
        return 0;
    if (db->fp == 0) {
        StarRec_PAL_sprintf(db->mccMnc, s_fmtCode, code);
        return 0;
    }
    if (StarRec_PAL_fseek(db->fp, 0, 0) != 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        return 1;
    }
    if (StarRec_PAL_fread(hdr, 6, 1, db->fp) == 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        return 2;
    }
    __asm__ volatile ("");
    gphonesrv_operdb_hdr.count = ((hdr[0] << 8) + hdr[1] << 8) + hdr[2];
    gphonesrv_operdb_hdr.size = ((hdr[3] << 8) + hdr[4] << 8) + hdr[5];
    ids = internStarRec_PAL_malloc(gphonesrv_operdb_hdr.count * 3 - 3);
    if (ids == 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        return 3;
    }
    if (StarRec_PAL_fread(ids, 3, gphonesrv_operdb_hdr.count - 1, db->fp) == 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        internStarRec_PAL_free(ids);
        return 4;
    }
    mcc = code[0] * 100 + code[1] * 10 + code[2] - '0' * 111;
    switch (StarRec_PAL_strlen(code)) {
    case 5:
        mnc = code[3] * 10 + code[4] - '0' * 11;
        break;
    case 6:
        mnc = code[4] * 10 + code[5] - '0' * 11;
        if ((unsigned char)(code[3] - '0') <= 9)
            mnc += code[3] * 100 - '0' * 100;
        break;
    case 7:
        mnc = code[4] * 100 + code[5] * 10 + code[6] - '0' * 111;
        break;
    default:
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        if (ids != 0)
            internStarRec_PAL_free(ids);
        return 5;
    }
    names = internStarRec_PAL_malloc(gphonesrv_operdb_hdr.count * 12 - 12);
    if (names == 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        if (ids != 0)
            internStarRec_PAL_free(ids);
        return 6;
    }
    if (StarRec_PAL_fread(names, 12, gphonesrv_operdb_hdr.count - 1, db->fp) == 0) {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
        if (ids != 0)
            internStarRec_PAL_free(ids);
        internStarRec_PAL_free(names);
        return 6;
    }
    key = (mcc << 10) + mnc;
    hi = gphonesrv_operdb_hdr.count - 1;
    lo = 0;
    mid = hi / 2;
    for (k = 0; k <= gphonesrv_operdb_hdr.count; k++) {
        unsigned char *e = ids + mid * 3;

        val = ((e[0] << 8) + e[1] << 8) + e[2];
        if (key == val)
            break;
        if (val > key) {
            hi = mid;
            mid = (mid + lo) / 2;
        } else {
            lo = mid;
            mid = (mid + hi + 1) / 2;
        }
    }
    if (key == val) {
        for (i = 0; i < 12; i++)
            db->name[i] = names[mid * 12 + i];
        StarRec_PAL_strcpy(db->mccMnc, code);
    } else {
        db->mccMnc[0] = 0;
        db->name[0] = 0;
    }
    if (ids != 0)
        internStarRec_PAL_free(ids);
    if (names != 0)
        internStarRec_PAL_free(names);
    return 0;
}
