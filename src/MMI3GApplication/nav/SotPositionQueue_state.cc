/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotPositionQueue.h"

struct SotSharedHeader {
    enum { Valid = 0x55aa00ff, Size = 0xca220 };

    int m_magic;
    int m_checksum;
};

int getSharedRegion(int id, SotSharedHeader **region, unsigned int *size) __asm__("FUN_08e82a30");
int calcChecksum(int start, const void *data, unsigned int size) __asm__("FUN_08e83524");

int SotPositionQueue::startState(SotNavigation *navigation)
{
    SotSharedHeader *region;
    unsigned int size;
    m_navigation = navigation;
    getSharedRegion(13, &region, &size);
    SotSharedHeader *header = region;
    if (!header || size < SotSharedHeader::Size)
        return 6;
    if (header->m_magic != SotSharedHeader::Valid)
        return 7;
    int checksum = header->m_checksum;
    header->m_checksum = 0;
    int actual = calcChecksum(0, header, SotSharedHeader::Size);
    header->m_checksum = checksum;
    if (checksum != actual)
        return 7;
    return 0;
}

int SotPositionQueue::finishState()
{
    SotSharedHeader *region;
    unsigned int size;
    getSharedRegion(13, &region, &size);
    SotSharedHeader *header = region;
    if (!header || size < SotSharedHeader::Size)
        return 6;
    header->m_magic = SotSharedHeader::Valid;
    header->m_checksum = 0;
    header->m_checksum = calcChecksum(0, header, SotSharedHeader::Size);
    return 0;
}
