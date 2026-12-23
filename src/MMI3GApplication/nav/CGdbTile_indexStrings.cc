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

extern const CGTraceInfo indexInfo __asm__("d_0981d864");
extern const char sizeCondition[] __asm__("s_0981d698");
extern const char sizeText[] __asm__("s_0981d668");
extern const char falseCondition[] __asm__("s_0981d6c8");
extern const char positionText[] __asm__("s_0981d6b0");
extern const char okCondition[] __asm__("s_0981d600");
extern const char brokenText[] __asm__("s_0981d6cc");
extern const char clusterCondition[] __asm__("s_0981d558");
extern const char clusterText[] __asm__("s_0981d570");
extern const char expandFailedText[] __asm__("s_0981d6dc");
extern const char arrayCondition[] __asm__("s_0981d718");
extern const char arrayText[] __asm__("s_0981d6f8");

inline int isMissing(const char *text, int size)
{
    return !text | size <= 0;
}

void CGdbTile::indexStrings(char **index, int, char *text, int size)
{
    CGTraceScope scope(&indexInfo);
    if (isMissing(text, size) || !index)
        return;
    const char *strings = m_content.strings();
    if (!strings)
        return;
    char name[256];
    CGdbReader reader;
    reader.open(strings, 0);
    int count = reader.read();
    if (count > 10000 && isExpanded())
        return;
    if (count > size) {
        CGCHECK(2, &indexInfo, 624, sizeCondition, (sizeText));
        if (count > size)
            count = size;
    }
    CGdbDatabase *database = m_database;
    if (database->tileKind() < 15) {
        char *position = text;
        for (int i = 0; i < count; i++) {
            index[i] = reinterpret_cast<char *>(position - text);
            if (string(FirstString + i, name, 80)) {
                char *end = position + strlen(name);
                if (end < text + size) {
                    strcpy(position, name);
                    position = end + 1;
                } else {
                    CGCHECK(2, &indexInfo, 648, falseCondition, (positionText));
                }
            } else {
                CGCHECK(2, &indexInfo, 654, okCondition, (brokenText));
                if (position < text + size)
                    *position++ = 0;
            }
        }
    } else {
        char buffer[256];
        char expanded[256];
        CGHeapReference cluster = database->cluster(get_id(), 0);
        if (!cluster.isUsed() && !isExpanded())
            CGCHECK(2, &indexInfo, 667, clusterCondition, (clusterText));
        buffer[0] = 0;
        char *position = text;
        for (int i = 0; i < count; i++) {
            index[i] = reinterpret_cast<char *>(position - text);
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
            char *rest = buffer + prefix;
            reader.readSafe(rest, length, 256 - prefix);
            if (prefix + length > 255)
                length = 255 - prefix;
            rest[length] = 0;
            strcpy(expanded, buffer);
            int ok = expandStrings(expanded, 256, cluster);
            if (!ok)
                CGCHECK(2, &indexInfo, 712, okCondition, (expandFailedText));
            if (ok) {
                int expandedSize = strlen(expanded) + 1;
                char *end = position + expandedSize;
                if (end <= text + size) {
                    strcpy(position, expanded);
                    position = end;
                } else {
                    CGCHECK(2, &indexInfo, 723, arrayCondition, (arrayText));
                }
            }
        }
    }
}
