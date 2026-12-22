#ifndef CASWDLTESTMD_H
#define CASWDLTESTMD_H

#pragma interface

#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSGMediaDetectorClientBase.h"
#include "CSGOnOffClientBase.h"
#include "CSPSwdlDevCtrlClientBase.h"
#include "CSwdlDataTarget.h"
#include "CSwdlTimer.h"

struct CSwdlMedium {
    CHBString m_type;
    CHBString m_mountPath;
    CHBString m_device;
};

template <> CHBString &CHBList<CHBString>::operator[](int i);
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> void CHBList<CHBString>::append(const CHBString &value);
template <> void CHBList<CHBString>::clear();
template <> CHBList<CHBString> &CHBList<CHBString>::operator=(const CHBList<CHBString> &other);
template <> CSwdlMedium &CHBList<CSwdlMedium>::operator[](int i);
#ifdef CHBLIST_CTOR_OUT_OF_LINE
template <> CHBList<CHBString>::CHBList();
template <> CHBList<CSwdlMedium>::CHBList();
#endif
template <> CHBList<CHBString>::~CHBList();
template <> CHBList<CSwdlMedium>::~CHBList();

extern const CSwdlString testScriptFile __asm__("d_09ce3120");
extern const CSwdlString testInfoFile __asm__("d_09ce34e0");

class CASWDLTestMD : public CSPSwdlDevCtrlClientBase,
                     public CSGMediaDetectorClientBase,
                     public CSGOnOffClientBase,
                     public CSwdlTimerHandler {
public:
    CASWDLTestMD();
    virtual ~CASWDLTestMD();
    virtual void updateMedia(const CHBList<CSwdlMedium> &media, const int &state) __asm__("FUN_086377f0");
    virtual void onTimer(int timer) __asm__("FUN_08638014");

    void resume(const CHBList<CHBString> &info, int target, int scriptPending) __asm__("FUN_086387dc");
    void start(int renameLog, const CHBString &path) __asm__("FUN_08638ab4");

private:
    void setPhase(const int &phase, int restart) __asm__("FUN_08609f48");
    void requestRestart() __asm__("FUN_08634edc");
    void splitName(const CSwdlString &fullName, CSwdlString &name, unsigned char &hardware) __asm__("FUN_08634f78");
    void log(CAWriteFFSDataTarget &file, const CSwdlString &text) __asm__("FUN_08635098");
    int isBoloModeExpected() const __asm__("FUN_08635108");
    void readCounter() __asm__("FUN_086354b8");
    void readPhase() __asm__("FUN_0863557c");
    void writePhase() __asm__("FUN_086356d0");
    CHBString mountPath(const CSwdlString &medium) __asm__("FUN_086359a4");
    int checkMedium(const CSwdlString &medium) __asm__("FUN_08635c68");
    CSwdlString logPath(const CHBList<CHBString> &info) __asm__("FUN_08635dc0");
    CSwdlString logFile() __asm__("FUN_08635eec");
    void reboot() __asm__("FUN_086360f4");
    void logHeader(const CSwdlString &text) __asm__("FUN_086363a4");
    void logWrongMode() __asm__("FUN_086364a4");
    void logRebootFailed() __asm__("FUN_086365c8");
    int writeInfoFile() __asm__("FUN_086367dc");
    int checkDevice(const CSwdlString &fullName, int phase2) __asm__("FUN_08637018");
    void logList(CAWriteFFSDataTarget &file, const CSwdlString &prefix, const CSwdlStringVector &names)
        __asm__("FUN_0863725c");
    void logMissingMedia(const CSwdlStringVector &media) __asm__("FUN_08637338");
    void logMissingClients(const CSwdlStringVector &clients) __asm__("FUN_086373dc");
    void logConfiguration() __asm__("FUN_08637480");
    void readInfoFile() __asm__("FUN_08637584");
    int readMetaInfo(const CHBString &path) __asm__("FUN_08637624");
    CSwdlStringVector missingMedia() __asm__("FUN_086378a8");
    void logLameClients(const CSwdlStringVector &clients) __asm__("FUN_08637958");
    CSwdlStringVector missingDevices() __asm__("FUN_08637b4c");
    void check() __asm__("FUN_08637c38");

    void readIgnoredLameClients(const CHBString &path) __asm__("FUN_086380b4");
    void readCheckDevices(const CHBString &path) __asm__("FUN_086381fc");
    void readIgnoredLameClients() __asm__("FUN_086383ec");
    void readCheckDevices() __asm__("FUN_086384fc");
    void readCheckMedia(const CHBString &path) __asm__("FUN_08638694");
    void readCheckMedia() __asm__("FUN_086389a4");

    int m_state;
    CSwdlTimer m_timer;
    int m_78;
    CHBList<CHBString> m_info;
    int m_restarting;
    CSwdlStringVector m_checkMedia;
    CSwdlStringVector m_checkDevices;
    CSwdlStringVector m_checkPhase2Devices;
    CSwdlStringVector m_ignoredLameClients;
    CHBList<CHBString> m_metaInfo;
    CHBString m_logPartition;
    unsigned char m_phase;
    CHBList<CSwdlMedium> m_media;
    int m_counter;
};

#endif
