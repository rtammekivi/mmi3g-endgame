/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int GdmDb_HexDigit(unsigned char value, char *out) __asm__("FUN_080e4dc4");

int GdmDb_ReadVersion(struct GdmDb *db, void *bs) __asm__("FUN_080e4fc4");

extern char s_081665d4[], s_081665e4[];

int GdmDb_ReadVersion(struct GdmDb *db, void *bs)
{
    int size = -1;
    int err = 0;
    int i;
    int k;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x56455220, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 7;
    for (i = 0; i < 5; i++) {
        if (StarRec_BStrReadChar(bs, &db->version[i]) != 0)
            return 18;
    }
    db->version[i] = 0;
    if (StarRec_BStrReadChar(bs, &db->f162) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f163) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f164) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f165) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f166) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f167) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f168) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f172) != 0)
        return 18;
    if (StarRec_BStrReadChar(bs, &db->f173) != 0)
        return 18;
    for (i = 0; i < 6; i++) {
        if (StarRec_BStrReadChar(bs, &db->f174[i]) != 0)
            return 18;
    }
    if (size <= 35) {
        db->guid[0] = 0;
        StarRec_PAL_strncpy(db->guidname, s_081665d4, 32);
    } else {
        k = 0;
        for (i = 0; i < 16; i++) {
            if (StarRec_BStrReadChar(bs, (char *)&db->guid[i]) != 0)
                return 18;
            if (err == 0 && k <= 30) {
                err = GdmDb_HexDigit((db->guid[i] & 0xf0) >> 4, &db->guidname[k++]);
                if (err == 0) {
                    err = GdmDb_HexDigit(db->guid[i] & 0xf, &db->guidname[k++]);
                }
            }
        }
        db->guidname[k] = 0;
        if (err != 0)
            StarRec_PAL_strncpy(db->guidname, s_081665e4, 32);
    }
    return 0;
}
