#ifndef CGMMERIPIMPL_H
#define CGMMERIPIMPL_H

#pragma interface

#include "CGMmeGlobalEventWorker.h"
#include "CGMmeRipIf.h"

class CGMmeDevCtrl;

class CGMmeRipImpl {
public:
    CGMmeRipImpl(CGMmeDevCtrl *devCtrl, CMmeApi *api);
    virtual ~CGMmeRipImpl();
    void initialize() __asm__("FUN_083d8154");
    void deinitialize() __asm__("FUN_083db32c");
    void resume() __asm__("FUN_083db78c");
    void setConnected(int isConnected) __asm__("FUN_083deb14");
    void onEvent(const CMmeEventMessage &message) __asm__("FUN_083dea68");
    void onCopyStatus(const CMediaCopyStatusMessage &message) __asm__("FUN_083d831c");
    void setMetadata(const unsigned long long &fileId, const CRipMetadataList &metadata) __asm__("FUN_083d99e0");
    void addRequest(CGMmeRipRequest *request) __asm__("FUN_083dd82c");

private:
    char m_4[660];
};

#endif
