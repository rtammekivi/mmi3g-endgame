/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CCollationTables.h"

enum { InvalidCode = -1 };

struct CWeightParts {
    unsigned char m_reserved : 2;
    unsigned char m_case : 6;
    unsigned char m_accent;
    unsigned short m_letter;
};

int composeCharacter(int code, int *result, int *pending, int mode) __asm__("FUN_08e801f8");
int compareCharacters(int left, int right) __asm__("FUN_08e802fc");

static inline unsigned toLittleEndian(unsigned value)
{
    __asm__("swap.b %1,%0" : "=r"(value) : "r"(value));
    __asm__("swap.w %1,%0" : "=r"(value) : "r"(value));
    __asm__("swap.b %1,%0" : "=r"(value) : "r"(value));
    return value;
}

static inline int isNull(const void *pointer)
{
    return pointer == 0;
}

int composeCharacter(int code, int *result, int *pending, int mode)
{
    *result = code;
    *pending = InvalidCode;
    if (code == InvalidCode)
        return -1;
    if (code == 0)
        return 1;
    CCollationTables *tables = getCollationTablePool()->getOpenTables(CCollationTablePool::CurrentSlot);
    if (!tables)
        return -1;
    if (tables->getType(CCollationTables::TableCases) <= 1)
        return 1;
    const unsigned char *entry = (const unsigned char *)tables->find(CCollationTables::TableFlags, code);
    if (!entry)
        return -1;
    unsigned flags = *entry;
    if (((flags >> 2 ^ 1) & 1) != 0 || (((unsigned)mode ^ 1) & 1) != 0)
        return 1;
    if (((flags >> 5 ^ 1) & 1) != 0 || (((unsigned)mode >> 1 ^ 1) & 1) != 0)
        return 1;
    const unsigned *codes = (const unsigned *)tables->find(CCollationTables::TableCases, code);
    if (!codes)
        return 1;
    *result = toLittleEndian(codes[0]);
    *pending = toLittleEndian(codes[1]);
    if (*result == InvalidCode)
        return *pending == InvalidCode ? 0 : -1;
    return *pending == InvalidCode ? 1 : 2;
}

int compareCharacters(int left, int right)
{
    CCollationTables *tables = getCollationTablePool()->getOpenTables(CCollationTablePool::CurrentSlot);
    if (!tables)
        return 0;
    const unsigned *leftEntry = (const unsigned *)tables->find(CCollationTables::TableWeights, left);
    const unsigned *rightEntry = (const unsigned *)tables->find(CCollationTables::TableWeights, right);
    if (isNull(leftEntry) | isNull(rightEntry))
        return 0;
    unsigned weights[2];
    unsigned leftWeight = toLittleEndian(*leftEntry);
    weights[0] = leftWeight;
    unsigned rightWeight = toLittleEndian(*rightEntry);
    weights[1] = rightWeight;
    if (((CWeightParts *)&weights[0])->m_letter < ((CWeightParts *)&weights[1])->m_letter)
        return -4;
    if (((CWeightParts *)&weights[0])->m_letter > ((CWeightParts *)&weights[1])->m_letter)
        return 4;
    if (((CWeightParts *)&weights[0])->m_accent < ((CWeightParts *)&weights[1])->m_accent)
        return -3;
    if (((CWeightParts *)&weights[0])->m_accent > ((CWeightParts *)&weights[1])->m_accent)
        return 3;
    if ((leftWeight >> 2 & 63) < (rightWeight >> 2 & 63))
        return -2;
    if ((leftWeight >> 2 & 63) > (rightWeight >> 2 & 63))
        return 2;
    if (left < right)
        return -1;
    return left > right;
}
