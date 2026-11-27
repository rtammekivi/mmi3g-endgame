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
extern const char s_rb[] __asm__("d_08351e4f+57");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *fopen(const char *path, const char *mode) __asm__("FUN_080491b8");
int GPhoneSrv_OperDbOpen(struct GPhoneSrvOperDb *db, const char *path) __asm__("FUN_0816229c");

int GPhoneSrv_OperDbOpen(struct GPhoneSrvOperDb *db, const char *path)
{
    int ret = 0;

    StarRec_PAL_memset(db, 0, sizeof(*db));
    StarRec_PAL_memset(&gphonesrv_operdb_hdr, 0, sizeof(gphonesrv_operdb_hdr));
    if (path != 0) {
        db->fp = fopen(path, s_rb);
        if (db->fp == 0)
            ret = 1;
    }
    return ret;
}
