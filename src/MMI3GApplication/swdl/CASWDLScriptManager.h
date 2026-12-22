#ifndef CASWDLSCRIPTMANAGER_H
#define CASWDLSCRIPTMANAGER_H

#pragma interface

#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"
#include "CSwdlTimerHandler.h"

struct CSwdlScript {
    CSwdlScript();
    ~CSwdlScript();

    CHBString m_path;
    CHBString m_name;
    unsigned m_crc;
    unsigned m_maxTime;
};

template <> CHBList<CSwdlScript>::CHBList();
template <> CHBList<CSwdlScript>::~CHBList();
template <> const CSwdlScript &CHBList<CSwdlScript>::operator[](int i) const;
template <> void CHBList<CSwdlScript>::append(const CSwdlScript &value);
template <> void CHBList<CSwdlScript>::clear();
template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::~CHBList();
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> void CHBList<CHBString>::append(const CHBString &value);

class CASWDLScriptManager : public CSwdlTimerHandler {
public:
    CASWDLScriptManager();
    virtual ~CASWDLScriptManager();
    virtual void onTimer(int timer) __asm__("FUN_08639ac8");
    void setDevices(int all, const CHBList<CHBString> &metaInfo) __asm__("FUN_0863a1b0");
    int startNext() __asm__("FUN_08639918");
    int isRunning() __asm__("FUN_08639a08");

private:
    int isFinished() __asm__("FUN_08638da0");
    void removeFiles() __asm__("FUN_08638e4c");
    int checkCRC(unsigned crc, const char *data, unsigned size) __asm__("FUN_08638ed4");
    int readScript(CSwdlScript &script, int pre, const CHBString &device) __asm__("FUN_08639038");
    int startScript(const CSwdlScript &script) __asm__("FUN_086393d0");
    void queueScripts(int all, const CHBList<CHBString> &metaInfo, const CHBString &suffix,
                      CHBList<CSwdlScript> &scripts, int pre) __asm__("FUN_08639f40");
    const CHBList<CSwdlScript> &scripts() const { return m_pre ? m_preScripts : m_postScripts; }

    CHBList<CSwdlScript> m_preScripts;
    CHBList<CSwdlScript> m_postScripts;
    int m_pre;
    int m_all;
    int m_index;
    CHBString m_file;
    CSwdlTimer m_timer;
};

#endif
