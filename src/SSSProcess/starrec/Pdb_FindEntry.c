/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct PdbEntry {
    unsigned short type;
    unsigned short count;
};

int Pdb_FindEntry(const char *buf, unsigned short type, const char **outData, unsigned short *outCount)
    __asm__("FUN_080a4d40");

int Pdb_FindEntry(const char *buf, unsigned short type, const char **outData, unsigned short *outCount)
{
    unsigned short n;
    unsigned short i = 0;
    const struct PdbEntry *entry;
    int width;

    if (buf == 0)
        return 2;
    n = (unsigned short)buf[7];
    entry = (const struct PdbEntry *)(buf + 8);
    *outData = (const char *)(entry + n);
    *outCount = entry->count;
    while (i < n && entry->type != type) {
        switch (entry->type) {
        case 1:
            width = 2;
            break;
        case 2:
            width = 4;
            break;
        case 3:
            width = 2;
            break;
        case 4:
            width = 4;
            break;
        case 5:
            width = 4;
            break;
        default:
            return 2;
        }
        i++;
        *outData += *outCount * width;
        entry++;
        *outCount = entry->count;
    }
    if (i >= n) {
        *outData = 0;
        *outCount = 0;
    }
    return 0;
}
