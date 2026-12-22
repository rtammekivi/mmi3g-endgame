/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */

#include "xacTrace.h"

void *memset(void *destination, int value, unsigned size);

typedef struct {
    int m_a;
    int m_b;
    int m_c;
} SXacTriple;

typedef struct {
    void *m_place;
    SXacTriple m_key;
    int m_context;
} SXacLookup;

void *xacPlaceIndex(void) __asm__("FUN_08234938");
void *xacFindPlace(void *index) __asm__("FUN_082343d4");
int xacIsPlaceReady(void *place) __asm__("FUN_0823422c");
void xacReadPlace(void *index, SXacTriple *key, void *place) __asm__("FUN_082344d4");
extern const SXacTriple g_defaultTriple __asm__("d_094329ec");
void xacInitLookup(SXacLookup *lookup, int a, int b, int c, int context) __asm__("FUN_082720ac");
void xacInitDefaultLookup(SXacLookup *lookup, int c, int context) __asm__("FUN_0827213c");

void xacInitLookup(SXacLookup *lookup, int a, int b, int c, int context)
{
    void *index;
    void *place;

    lookup->m_place = 0;
    memset(&lookup->m_key, 0, sizeof(lookup->m_key));
    lookup->m_context = context;
    index = xacPlaceIndex();
    place = xacFindPlace(index);
    if (place && xacIsPlaceReady(place)) {
        lookup->m_key.m_a = a;
        lookup->m_key.m_b = b;
        lookup->m_key.m_c = c;
        xacReadPlace(index, &lookup->m_key, place);
        lookup->m_place = place;
    }
}

void xacInitDefaultLookup(SXacLookup *lookup, int c, int context)
{
    void *index;
    void *place;

    lookup->m_place = 0;
    memset(&lookup->m_key, 0, sizeof(lookup->m_key));
    lookup->m_context = context;
    index = xacPlaceIndex();
    place = xacFindPlace(index);
    if (place && xacIsPlaceReady(place)) {
        lookup->m_key = g_defaultTriple;
        lookup->m_key.m_c = c;
        xacReadPlace(index, &lookup->m_key, place);
        lookup->m_place = place;
    }
}

typedef struct {
    short m_isOpen;
    int m_source;
} SXacReader;

extern const char s_vtreeSource[] __asm__("s_09431f70");
extern char g_vtreeLock[] __asm__("d_09c9a2f0");
extern char g_vtreeBuffer[] __asm__("d_09c9a2f8");
int xacEnterLock(char *lock) __asm__("FUN_08e88e3c");
int xacWaitLock(char *lock, int timeout) __asm__("FUN_08e88eec");
int xacLeaveLock(char *lock) __asm__("FUN_08e88ea8");
int xacReadTree(int source, int node, int key, short level, int value, SXacReader *reader, char *buffer,
                int size) __asm__("FUN_0827040c");
int xacOpenTree(int source, int node, int key, int level, int value, SXacReader *reader) __asm__("FUN_08270464");

int xacOpenTree(int source, int node, int key, int level, int value, SXacReader *reader)
{
    int result;

    if (!reader)
        xacAssertFailed(0, s_vtreeSource, 1481);
    if (node < 0 || !reader)
        return -1;
    reader->m_source = source;
    reader->m_isOpen = 1;
    xacEnterLock(g_vtreeLock);
    xacWaitLock(g_vtreeLock, -1);
    result = xacReadTree(source, node, key, level, value, reader, g_vtreeBuffer, 200);
    xacLeaveLock(g_vtreeLock);
    return result;
}
