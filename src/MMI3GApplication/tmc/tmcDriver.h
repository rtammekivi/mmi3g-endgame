#ifndef TMCDRIVER_H
#define TMCDRIVER_H

#pragma interface

struct STmcDriverData {
    char *m_base;
    unsigned m_offset;
    unsigned m_size;
    int m_fresh;
};

class CTmcDriver {
public:
    enum { Configured, DataSize, Receiving, Available };

    virtual const char *name();
    virtual int capabilities();
    virtual int init(int restarted);
    virtual int work(int events);
    virtual int select(int command, void *parameter);
    virtual int control(int command, void *parameter);
    virtual int powerDown(int wait);
};

extern CTmcDriver *tmcDrivers[8] __asm__("d_09c906f4");
extern char tmcDriverActive[8] __asm__("d_09c90714");
extern int tmcDriverCount __asm__("d_09c9071c");
extern volatile signed char tmcDriverState __asm__("d_09a32be4");

unsigned tmcGetDriverCount() __asm__("FUN_082609bc");
CTmcDriver *tmcGetDriver(unsigned driver) __asm__("FUN_082609d4");
const char *tmcDriverName(unsigned driver) __asm__("FUN_082603d4");
int tmcDriverIsActive(unsigned driver) __asm__("FUN_08260a00");
int tmcDriverIsAvailable(unsigned driver) __asm__("FUN_08260a3c");
int tmcDriverIsReceiving(unsigned driver) __asm__("FUN_08260aac");
int tmcDriverIsUsable(unsigned driver) __asm__("FUN_08260b64");
int tmcDriverCapabilities(int level) __asm__("FUN_08260280");
void tmcInstallDriver(const char *name, CTmcDriver *driver) __asm__("FUN_08260410");
void tmcInstallDrivers() __asm__("FUN_082604fc");
int tmcInitDrivers(int restarted) __asm__("FUN_08260568");
int tmcDriverDataSize() __asm__("FUN_0826067c");
int tmcInitDriverData(char *base, unsigned offset, unsigned size, int restarted, int fresh, unsigned *used) __asm__("FUN_08260730");
int tmcDriversWork(int events) __asm__("FUN_082607f0");
void tmcDriversPowerDown() __asm__("FUN_0826086c");

#endif
