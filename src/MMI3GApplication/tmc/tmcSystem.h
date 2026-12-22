#ifndef TMCSYSTEM_H
#define TMCSYSTEM_H

struct STmcConfig {
    char m_0;
    char m_checksDestination;
    short m_2;
    int m_4;
    int m_locationTableOverlay;
    int m_12[2];
    int m_queueSize;
};

extern const STmcConfig *const tmcConfig __asm__("d_09874968");

int navTime() __asm__("FUN_08e882c4");
int navProcessId() __asm__("FUN_08e87ff0");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int navSharedMemory(int id, char **base, unsigned *size) __asm__("FUN_08e82a30");
unsigned tmcAlign(unsigned size) __asm__("FUN_0826198c");
int tmcDbmCheckCounter() __asm__("FUN_08ea45cc");
void tmcWaitEvent(int milliseconds) __asm__("FUN_08261278");
unsigned tmcReadWord(const char *data, unsigned size, unsigned offset) __asm__("FUN_08261928");
int tmcWriteWord(char *data, unsigned size, unsigned offset, unsigned value) __asm__("FUN_0826195a");

#endif
