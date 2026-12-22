#ifndef CPMEDIALISTCTRL_H
#define CPMEDIALISTCTRL_H

#include "CMediaQuery.h"

struct SMedium {
    unsigned long long deviceId;
    unsigned long long msid;
    int type;
    CHBString name;
    CHBString path;
    unsigned flags;
    int m_32;
    int slotType;
    int m_40[4];
};

class CMediumList {
public:
    CMediumList(const CMediumList &list);
    ~CMediumList();
    SMedium &operator[](int i) __asm__("FUN_0876e604");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[16];
};

struct SDevice {
    SDevice();
    ~SDevice();

    unsigned long long id;
    unsigned type;
    int m_12;
    int m_16;
    unsigned flags;
    int slot;
};

class CDeviceList {
public:
    void clear() __asm__("FUN_0876fdc0");
    void append(const SDevice &device) __asm__("FUN_0877161c");

private:
    int m_0[10];
};

struct SPlayerError {
    int id;
    long long data;
};

struct SPlayerModel {
    char m_0[0x158];
    int playEventState;
    char m_348[0x168 - 0x15c];
    int errorState;
    char m_364[0x184 - 0x16c];
    int errorSource;
    SPlayerError error;
    SPlayerError playEvent;
};

struct SPlayerModelEvent {
    int m_0[7];
    unsigned id;
};

class CPMediaListCtrl;

typedef void (CPMediaListCtrl::*MediaQueryHandler)(const int &result, CMediaResultSet *rows);

class CPMediaListQuery {
public:
    int select(MediaQueryHandler handler, int medium, int priority, const CHBString &sql, int a, int b, int c, int d,
               const CHBVariant64 *arguments, int e) __asm__("FUN_08771e3c");

private:
    int m_0[18];
};

class CPMediaListCtrl {
public:
    void onPlayableFiles(const int &result, CMediaResultSet *rows) __asm__("FUN_08770cb4");
    void onDevices(const int &result, CMediaResultSet *rows) __asm__("FUN_08771638");
    void onPlayerModel(const SPlayerModelEvent &event) __asm__("FUN_08772368");

private:
    void publish(const CMediumList &media) __asm__("FUN_08770900");
    void updateDevices(int force) __asm__("FUN_0876ebb4");
    void notify(unsigned id) __asm__("FUN_0918cf44");
    void traceFlags(unsigned flags, unsigned previous, const char *drive) __asm__("FUN_0876d9ac");
    void applyFlags(SMedium &medium, unsigned flags) __asm__("FUN_0876d644");

    char m_0[0x6c];
    CMediumList m_media;
    CDeviceList m_devices;
    int m_enabled;
    char m_220[0x1ac - 0xdc];
    CPMediaListQuery m_query;
    SPlayerModel *m_player;
    char m_504[0x240 - 0x1f8];
    unsigned m_driveFlags;
    char m_580[0x280 - 0x244];
    int m_auxAvailable;
    char m_644[0x34c - 0x284];
    int m_syncRunning;
    char m_848[0x358 - 0x350];
    long long m_lastErrorFid;
    int m_driveIndex;
};

#endif
