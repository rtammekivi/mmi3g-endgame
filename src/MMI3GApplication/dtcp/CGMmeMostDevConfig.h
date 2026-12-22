#ifndef CGMMEMOSTDEVCONFIG_H
#define CGMMEMOSTDEVCONFIG_H

#pragma interface

#include "../most/CGSpeechIOImpl.h"

class CGMmeMostDevConfig {
public:
    CGMmeMostDevConfig();
    virtual ~CGMmeMostDevConfig();
    unsigned char instanceId() const __asm__("FUN_08fe5d14");
    const CSpeechSourceMap &resourceInfoMap() const __asm__("FUN_08fe5d28");
    const char *ipcChannelToDsp() const __asm__("FUN_08fe5d3a");
    const char *ipcChannelFromDsp() const __asm__("FUN_08fe5d4c");
    int dtcpRequired() const __asm__("FUN_08fe5d5e");
    int syncDataSinkCount() const __asm__("FUN_08fe5d80");

private:
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    CSpeechSourceMap m_resourceInfoMap;
    CHBString m_ipcChannelToDsp;
    CHBString m_ipcChannelFromDsp;
    int m_dtcpRequired;
    int m_syncDataSinkCount;
};

#endif
