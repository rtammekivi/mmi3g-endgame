#ifndef TMCSOURCEDRIVER_H
#define TMCSOURCEDRIVER_H

struct TmcLocationKey {
    unsigned m_rotation : 4;
    unsigned m_shift : 4;
    unsigned m_mask : 8;
};

struct TmcReceiver {
    int m_data[2];
    int m_state;
};

unsigned short decryptLocation(unsigned location, const TmcLocationKey *key) __asm__("FUN_0825f360");
int decryptGroup(unsigned keyNumber, signed char *group) __asm__("FUN_0825f3d4");
int receiverMode(unsigned kind) __asm__("FUN_0825f82c");
int serviceOfKind(unsigned kind) __asm__("FUN_0825f890");
int stationOfKind(unsigned kind) __asm__("FUN_0825f8cc");
int priorityOfKind(unsigned kind) __asm__("FUN_0825f920");

#endif
