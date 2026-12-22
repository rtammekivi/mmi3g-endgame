/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcSourceDriver.h"

extern const TmcLocationKey locationKeys[] __asm__("d_0942eaa0");
extern TmcReceiver *activeReceiver __asm__("d_09874968");
extern TmcReceiver radioReceiver __asm__("d_09874a28");
extern short radioService __asm__("d_09c906f0");
extern short activeService __asm__("d_09c906f2");

int activeStation() __asm__("FUN_082680e0");
int radioStation(int service) __asm__("FUN_0827e02c");

unsigned short decryptLocation(unsigned location, const TmcLocationKey *key)
{
    if (key->m_mask)
        location ^= key->m_mask << key->m_shift;
    if (key->m_rotation)
        location = (location << key->m_rotation) | (unsigned short)(location >> (16 - key->m_rotation));
    return location;
}

int decryptGroup(unsigned keyNumber, signed char *group)
{
    if (keyNumber > 255)
        return -1;
    if (keyNumber) {
        switch (group[0] & 31) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (group[1] >= 0)
                return 0;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            return 0;
        }
        unsigned short location = decryptLocation(((unsigned char)group[3] << 8) | (unsigned char)group[4], &locationKeys[keyNumber]);
        group[3] = location >> 8;
        group[4] = location;
    }
    return 0;
}

int receiverMode(unsigned kind)
{
    switch (kind) {
    case 0:
        if (activeReceiver->m_state == 1)
            return 1;
    case 1:
        if (radioReceiver.m_state)
            return 2;
        return 4;
    case 2:
        if (radioReceiver.m_state && activeReceiver->m_state == 1)
            return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    }
    return 6;
}

int serviceOfKind(unsigned kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 4:
        return activeService;
    case 2:
    case 3:
        return radioService;
    }
    return -1;
}

int stationOfKind(unsigned kind)
{
    switch (kind) {
    case 0:
    case 1:
        return activeStation();
    case 2:
    case 3:
        if (radioReceiver.m_state)
            return radioStation(radioService);
    }
    return 0;
}

int priorityOfKind(unsigned kind)
{
    switch (kind) {
    case 0:
    case 2:
        return 2;
    case 1:
    case 3:
        return 1;
    }
    return 0;
}
