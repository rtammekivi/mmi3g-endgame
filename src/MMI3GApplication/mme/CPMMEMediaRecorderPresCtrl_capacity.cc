/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 */
#include "CHBTrace.h"

typedef unsigned long long uint64;

struct SCopyTarget {
    int m_0[4];
    int maxTracks;
    int trackCount;
};

class CPMMEMediaRecorderModel {
public:
    const unsigned &source() const { return m_source; }
    const int &folderSelected() const { return m_folderSelected; }

    char m_0[0xbc];
    int m_folderSelected;
    int m_192[2];
    unsigned m_source;
    int m_selectionPath[14];
    SCopyTarget m_target;
};

class CMediaSourceInfo {
public:
#define SLOTS(n) virtual void slot##n##0(); virtual void slot##n##1(); virtual void slot##n##2(); virtual void slot##n##3(); \
    virtual void slot##n##4(); virtual void slot##n##5(); virtual void slot##n##6(); virtual void slot##n##7(); \
    virtual void slot##n##8(); virtual void slot##n##9();
    SLOTS(0) SLOTS(1)
#undef SLOTS
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual int isAudioCD(const uint64 &source);
};

class CPMMEMediaRecorderDMS {
public:
    void select(int folderSelected, const int *path, const int *selected, const uint64 *folder, const int *type,
                int entry, const unsigned &source, int state) __asm__("FUN_087a8ee8");
};

class CPMMEMediaRecorderPresCtrl {
public:
    void requestCapacity(uint64 &size, const uint64 &tracks) __asm__("FUN_08774e4c");
    void responseCapacity(const int &result, const uint64 &freeSpace, const int &tracks) __asm__("FUN_08774dac");

private:
    CMediaSourceInfo &sources() { return m_sources; }

    char m_0[0x14];
    CPMMEMediaRecorderModel m_model;
    char m_300[0x1e8 - 0x14 - sizeof(CPMMEMediaRecorderModel)];
    CMediaSourceInfo m_sources;
    char m_492[0x33c - 0x1ec];
    CPMMEMediaRecorderDMS m_dms;
    char m_829[0x1a04 - 0x33d];
    int m_entry;
    int m_6664[3];
    int m_addToSelection;
    int m_selected[2];
    uint64 m_folder;
    int m_type[4];
    uint64 m_freeSpace;
    long long m_estimatedSpace;
    char m_6728[0x1a84 - 0x1a48];
    uint64 m_selectedTracks;
};

extern const CHBTraceInfo traceCapacity __asm__("d_09cf7ec4");
extern const char sCalculatedSize[] __asm__("s_095e8c70");
extern const char sAudioCD[] __asm__("s_095e8c98");
extern const char sNewSize[] __asm__("s_095e8cc8");
extern const char sFreeSpace[] __asm__("s_095e8ce8");
extern const char sEstimatedSpace[] __asm__("s_095e8cfc");
extern const char sNoFreeSpace[] __asm__("s_095e8d30");
extern const char sMaxTracks[] __asm__("s_095e8d74");
extern const char sTracksExceeded[] __asm__("s_095e8da4");

enum { CAPACITY_OK, CAPACITY_NO_SPACE, CAPACITY_TOO_MANY_TRACKS };
enum { AUDIO_CD_COMPRESSION = 10 };

void CPMMEMediaRecorderPresCtrl::requestCapacity(uint64 &size, const uint64 &tracks)
{
    CHBTrace trace(&traceCapacity);
    trace.info(sCalculatedSize, size);
    CPMMEMediaRecorderModel &model = m_model;
    if (sources().isAudioCD(model.source()) == 1) {
        trace.info(sAudioCD);
        if (size != 0) {
            size = size / AUDIO_CD_COMPRESSION;
            trace.info(sNewSize, size);
        }
    }
    if (m_addToSelection == 0) {
        m_selectedTracks = tracks;
        m_estimatedSpace = m_freeSpace - size;
        trace.info(sFreeSpace, m_estimatedSpace);
        responseCapacity(CAPACITY_OK, m_estimatedSpace, 0);
    } else {
        uint64 space = size;
        trace.info(sEstimatedSpace, space, m_estimatedSpace);
        uint64 requested = size;
        space = m_estimatedSpace;
        if (requested > space) {
            trace.info(sNoFreeSpace);
            responseCapacity(CAPACITY_NO_SPACE, m_estimatedSpace, 0);
            return;
        }
        const SCopyTarget &target = model.m_target;
        unsigned maxTracks = target.maxTracks;
        unsigned trackCount = target.trackCount;
        trace.info(sMaxTracks, maxTracks, trackCount);
        if (maxTracks != 0 && maxTracks < trackCount + m_selectedTracks + tracks) {
            trace.info(sTracksExceeded, maxTracks, trackCount, m_selectedTracks, tracks);
            responseCapacity(CAPACITY_TOO_MANY_TRACKS, m_estimatedSpace, 0);
            return;
        }
        m_selectedTracks += tracks;
        m_estimatedSpace -= size;
        m_dms.select(model.folderSelected(), model.m_selectionPath, m_selected, &m_folder, m_type, m_entry,
                     unsigned(model.source()), 1);
    }
}
