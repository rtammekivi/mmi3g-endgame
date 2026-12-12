#include "flexgps.h"

extern const char s_AnzNutz[] __asm__("s_08083828");
extern const char s_Timestamp[] __asm__("s_080837b8");
extern const char s_Datenzeiger[] __asm__("s_08083840");

struct FlexGPS_Telegramm {
    unsigned int len;
    unsigned short type;
    unsigned short subType;
    unsigned int checksum;
    unsigned long ts;
    char data[1];
};

int FlexGPS_Telegramm_Show(struct FlexGPS_Telegramm *t, int fd)
{
    int ret;

    if (t == NULL) {
        DbgLvlOut(fd, DbgLvlInfo + 3, "FlexGPS_Telegramm_Show $ERR NULL-Ptr call\n");
        return -1;
    }
    ret = DbgLvlOut(fd, DbgLvlInfo + 1, "FlexGPS Telegram %p\n", t);
    if (ret != 0) {
        if (t->len <= 209)
            FlexGPS_HexDump((int)t, (unsigned short)(t->len + 16), (int)t, "GSt", fd);
        else
            DbgLvlOut(fd, DbgLvlInfo + 1, "   $ERR AnzahlNutzdaten zu gro\337 -> kein HexDump\n");
    }
    DbgLvlOut(fd, DbgLvlInfo + 1, s_AnzNutz, t->len);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Typ              0x%X\n", t->type);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   SubTyp           0x%X\n", t->subType);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Checksumme       %u\n", t->checksum);
    DbgLvlOut(fd, DbgLvlInfo + 1, s_Timestamp, t->ts);
    DbgLvlOut(fd, DbgLvlInfo + 1, s_Datenzeiger, t->data);
    if (ret != 0 && t->len <= 159)
        FlexGPS_HexDump((int)t->data, (unsigned short)t->len, (int)t->data, "GPT", fd);
    DbgLvlOut(fd, DbgLvlInfo + 1, "-----\n\n");
    return 0;
}
