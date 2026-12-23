/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosPathC1Ev=0x08ee9cfc _ZN14CISPosJunctionC1Ev=0x08eea030 _ZN14CISPosJunctionC1ERKS_=0x08ee9f10 _ZN14CISPosJunctionD1Ev=0x08eea500 _ZN14CISPosJunctionD0Ev=0x08eea54c _ZTV14CISPosJunction=0x09917d40 _ZN13IPathJunctionD2Ev=0x08ee9880 memcpy=0x08049910 memmove=0x0804929c */
#include "CISPosPath.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memmove(void *target, const void *source, unsigned size);

extern int junctionAmount __asm__("d_09a5c018");
extern int maximumJunctionAmount __asm__("d_09a5c01c");
extern int createdJunctionAmount __asm__("d_09a5c020");
extern const char s_header[] __asm__("s_09917ef8");
extern const char s_path[] __asm__("s_09917f0c");

int format(char *buffer, int size, const char *text, ...) __asm__("FUN_08e85840");
int readJunction(int vid, int isForward, SXacJunction *junction) __asm__("FUN_08270110");

void *CISPosJunction::operator new(unsigned, void *memory) throw()
{
    junctionAmount++;
    createdJunctionAmount++;
    if (junctionAmount > maximumJunctionAmount)
        maximumJunctionAmount = junctionAmount;
    return memory;
}

CISPosJunction::CISPosJunction(const CISPosJunction &other) : m_amount(other.m_amount)
{
    for (int i = 0; i < m_amount; i++)
        memcpy(&m_paths[i], &other.m_paths[i], sizeof(CISPosPath));
}

CISPosJunction::CISPosJunction() : m_amount(0)
{
}

CISPosJunction::~CISPosJunction()
{
}

int CISPosJunction::load(int vid, int isReverse)
{
    SXacJunction junction;
    if (readJunction(vid, isReverse == 0, &junction))
        return 0;
    memcpy(m_paths[0].getLink(), &junction.m_link, sizeof(SXacLink));
    m_paths[0].updateTwid();
    const short &amount = junction.m_roads.m_amount;
    m_amount = amount + 1;
    for (int i = 0; i < amount; i++) {
        SXacLink *link = m_paths[i + 1].getLink();
        memcpy(&link->m_start, &junction.m_link.m_road.m_end, sizeof(CISPosGeo));
        memcpy(&link->m_road, &junction.m_roads.m_roads[i], sizeof(SXacRoad));
        m_paths[i + 1].updateTwid();
    }
    return 1;
}

void CISPosJunction::remove(int index)
{
    if (index >= 0 && index < getAmount()) {
        int amount = getAmount() - index - 1;
        if (amount > 0)
            memmove(&m_paths[index], &m_paths[index + 1], amount * sizeof(CISPosPath));
        m_amount--;
    }
}

void CISPosJunction::filter(int (*accept)(IPath *path, void *context), void *context)
{
    int i = 1;
    while (i < getAmount()) {
        if (!accept(getPath(i), context))
            remove(i);
        else
            i++;
    }
}

char *CISPosJunction::trace(char *buffer, int size)
{
    char text[200];
    int length = format(buffer, size, s_header, getAmount());
    for (int i = 0; i < getAmount(); i++) {
        getPath(i)->trace(text, sizeof(text));
        length += format(buffer + length, size - length, s_path, i, text);
    }
    return buffer;
}
