/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGHeapLockC1EP11CGHeapMutex=0x080b8bb8 _ZN10CGHeapLockD1Ev=0x080b8b88 _ZN12CGHeapObject7object5EPS_=0x080b7390 memcpy=0x08049910 memmove=0x0804929c strlen=0x0804cc08 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbTile.h"
#include "gdbCheck.h"

extern const CGTraceInfo idInfo __asm__("d_0981d834");
extern const CGTraceInfo releaseInfo __asm__("d_0981d840");
extern const char lockedCondition[] __asm__("s_0981d474");
extern const char releaseText[] __asm__("s_0981d48c");
extern const char validCondition[] __asm__("s_0981d3c4");
extern const char idText[] __asm__("s_0981d3cc");

class CGdbReader {
public:
    void open(const char *data, int position) __asm__("FUN_080b625e");
    int read() __asm__("FUN_080b611c");

private:
    const char *m_data;
    int m_position;
};

extern "C" unsigned strlen(const char *text);
extern "C" void *memmove(void *target, const void *source, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
const char *expandedText(CGHeapSource *table, char character, CGdbDatabase *database, int *length) __asm__("FUN_08cb0264");

int CGdbTile::get_id() const
{
    GDB_CHECK(this, &idInfo, 86, validCondition, (idText));
    if (this)
        return m_id;
    return -1;
}

int CGdbTile::kind() const
{
    if (reinterpret_cast<const char *>(this)[15] == 10)
        return 2;
    if (m_isReplaced)
        return 1;
    return 0;
}

int CGdbTile::layerNumber() const
{
    int id = m_id;
    int number = (unsigned short)id;
    int layer = 0;
    if (id < 0)
        layer = (id & 0x40000000) ? number >> 8 : number >> 12;
    else if (id & 0x8000)
        layer = 1;
    return layer;
}

int CGdbTile::addUserLock()
{
    CGHeapLock lock(&gdbHeapMutex);
    int userLocks = ++m_userLocks;
    setLoaded();
    return userLocks;
}

int CGdbTile::releaseUserLock()
{
    CGTraceScope scope(&releaseInfo);
    if (m_userLocks <= 0)
        CGCHECK(2, &releaseInfo, 178, lockedCondition, (releaseText, get_id()));
    CGHeapLock lock(&gdbHeapMutex);
    if (m_userLocks > 0) {
        m_userLocks--;
        unlock();
    }
    int userLocks = m_userLocks;
    return userLocks;
}

int CGdbTile::stringSize()
{
    const SGdbTileHeader *header = &m_content.m_header;
    const char *strings = reinterpret_cast<const char *>(header) + header->m_sectionOffset + header->m_stringOffset;
    if (!strings)
        return 0;
    CGdbReader reader;
    reader.open(strings, 0);
    int size = reader.read();
    if (size > 10000 && reinterpret_cast<const char *>(this)[15] == 10)
        return 0;
    return size;
}

int CGdbTile::expandStrings(char *text, int size, CGHeapReference &reference)
{
    CGHydraScope scope;
    int isInvalid = !text | (size <= 0);
    if (isInvalid)
        return 0;
    if (!reference.isUsed())
        return 1;
    if (!reinterpret_cast<const CGdbTile *>(reference.get())->m_userLocks)
        return 1;
    int length = strlen(text);
    for (int i = length - 1; i >= 0; i--) {
        int expandedLength;
        const char *expanded = expandedText(reference.get(), text[i], m_database, &expandedLength);
        if (expanded) {
            if (length + expandedLength >= size) {
                *text = 0;
                return 1;
            }
            memmove(text + i + expandedLength, text + i + 1, length - i);
            memcpy(text + i, expanded, expandedLength);
            length += expandedLength - 1;
            i += expandedLength;
        }
    }
    return 1;
}

void CGdbTile::setNext(CGdbTile *next)
{
    if (next) {
        if (m_next.object())
            m_next.object()->moveTo(next->m_next);
    } else {
        m_next.release();
    }
    CGHeapObject::object5(next);
}
