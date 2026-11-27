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

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int fclose(void *fp) __asm__("FUN_0804767c");
int GPhoneSrv_OperDbClose(struct GPhoneSrvOperDb *db) __asm__("FUN_081622f8");

int GPhoneSrv_OperDbClose(struct GPhoneSrvOperDb *db)
{
    StarRec_PAL_memset(db, 0, sizeof(*db));
    StarRec_PAL_memset(&gphonesrv_operdb_hdr, 0, sizeof(gphonesrv_operdb_hdr));
    if (db->fp != 0)
        fclose(db->fp);
    return 0;
}
