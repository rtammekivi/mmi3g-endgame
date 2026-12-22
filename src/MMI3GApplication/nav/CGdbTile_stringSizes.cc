/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN15CGHeapReferenceD2Ev=0x08cc48ec strlen=0x0804cc08 strcpy=0x08048cd0 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbTile.h"
#include "CGdbDatabase.h"

extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *to, const char *from);

class CGdbReader {
public:
    void open(const char *data, int position) __asm__("FUN_080b625e");
    int read() __asm__("FUN_080b611c");
    void readSafe(char *data, int size, int maximumSize) __asm__("FUN_080b62a8");

    int readByte()
    {
        int value = *m_data++;
        m_position--;
        return value;
    }

    void skip(int size)
    {
        m_data += size;
        m_position -= size;
    }

private:
    const unsigned char *m_data;
    int m_position;
};

extern const CGTraceInfo sizesInfo __asm__("d_0981d858");
extern const char okCondition[] __asm__("s_0981d600");
extern const char stringFailedText[] __asm__("s_0981d5ec");
extern const char clusterCondition[] __asm__("s_0981d558");
extern const char clusterFailedText[] __asm__("s_0981d604");
extern const char expandFailedText[] __asm__("s_0981d620");

void CGdbTile::stringSizes(int *count, int *const size)
{
    const CGTraceInfo *const info = &sizesInfo;
    CGTraceScope scope(info);
    *count = 0;
    *size = 0;
    const char *strings = m_content.strings();
    if (!strings)
        return;
    CGdbReader reader;
    reader.open(strings, 0);
    int number = reader.read();
    if (number > 10000 && isExpanded())
        return;
    *count = number;
    CGdbDatabase *database = m_database;
    if (database->tileKind() < 15) {
        char text[256];
        for (int i = 0; i < number; i++) {
            int ok = string(FirstString + i, text, 80);
            if (!ok)
                CGCHECK(2, info, 537, okCondition, (stringFailedText));
            if (ok)
                *size += strlen(text) + 1;
        }
    } else {
        char text[256];
        CGHeapReference cluster = database->cluster(get_id(), 0);
        char expanded[256];
        if (!cluster.isUsed() && !isExpanded())
            CGCHECK(2, info, 549, clusterCondition, (clusterFailedText));
        text[0] = 0;
        for (int i = 0; i < number; i++) {
            if (!(i & 255)) {
                if (reader.readByte() == 255)
                    reader.read();
            }
            if (!(i & 15)) {
                if (reader.readByte() == 255)
                    reader.read();
            }
            unsigned head = reader.readByte();
            int prefix = (unsigned char)(head >> 5);
            int length = head & 31;
            if (length == 31) {
                if (kind() == 2)
                    length = reader.readByte();
                else
                    length = reader.read();
            }
            char *rest = text + prefix;
            reader.readSafe(rest, length, 256 - prefix);
            if (prefix + length > 255)
                length = 255 - prefix;
            rest[length] = 0;
            strcpy(expanded, text);
            int ok = expandStrings(expanded, 256, cluster);
            if (!ok)
                CGCHECK(2, &sizesInfo, 590, okCondition, (expandFailedText));
            if (ok)
                *size += strlen(expanded) + 1;
        }
    }
}
