#ifndef CGALLOCLOGDEVCTRL_H
#define CGALLOCLOGDEVCTRL_H

#include "CGGenLogDevCtrl.h"

#pragma interface

extern const CHBTraceInfo allocateCtrlInfo __asm__("d_09d7d958");
extern const char allocateCtrlFile[] __asm__("d_0997ff28");

class CAllocateMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_09039bd0");
    int send() __asm__("FUN_0903ee40");

    CByteAttribute m_source;
    CByteAttribute m_delay;
    CPayloadAttribute m_channels;
};

class CExtAllocateMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_09039c80");
    int setNet(unsigned net) __asm__("FUN_09039cd8");
    int setInstance(unsigned instance) __asm__("FUN_09039d30");
    int send() __asm__("FUN_0904016c");

    CByteAttribute m_source;
    CByteAttribute m_delay;
    CIntAttribute m_net;
    CByteAttribute m_instance;
    CPayloadAttribute m_channels;
};

class CDeallocateMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_09039c28");
    int send() __asm__("FUN_0903f124");

    CByteAttribute m_source;
};

class CExtDeallocateMethod : public CLogDevMethod {
public:
    int setSource(unsigned source) __asm__("FUN_09039d88");
    int setNet(unsigned net) __asm__("FUN_09039de0");
    int setInstance(unsigned instance) __asm__("FUN_09039e38");
    int send() __asm__("FUN_09040504");

    CByteAttribute m_source;
    CIntAttribute m_net;
    CByteAttribute m_instance;
};

CAllocateMethod *allocateMethod(CLogDevAddress *device) __asm__("FUN_09040eb0");
CExtAllocateMethod *extAllocateMethod(CLogDevAddress *device) __asm__("FUN_09040f00");
CDeallocateMethod *deallocateMethod(CLogDevAddress *device) __asm__("FUN_09040ec4");
CExtDeallocateMethod *extDeallocateMethod(CLogDevAddress *device) __asm__("FUN_09040f14");

class CGAllocLogDevCtrl : public CGGenLogDevCtrl {
public:
    CGAllocLogDevCtrl(int address, CLogDevDiagnostics *diagnostics);
    virtual ~CGAllocLogDevCtrl();
    virtual int allocateErrorRetries(const unsigned char &code, const CMostPayload &data);
    virtual int deallocateErrorRetries(const unsigned char &code, const CMostPayload &data);
    virtual int allocateTimeoutRetries();
    virtual int deallocateTimeoutRetries();

    int allocate(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_0903a25c");
    int allocateExternal(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance) __asm__("FUN_0903a410");
    int deallocate(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_0903a5a0");
    int deallocateExternal(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance) __asm__("FUN_0903a8fc");
    void handleEvent(const CLogDevEvent &event) __asm__("FUN_0903ba84");

private:
    int raiseAllocate(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_0903a164");
    int raiseExtAllocate(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance) __asm__("FUN_0903a2e4");
    int raiseDeallocate(CSourceAllocateClient *client, unsigned source, int net) __asm__("FUN_0903a4a8");
    int raiseExtDeallocate(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance) __asm__("FUN_0903a628");
    void processAllocateResult(const CLogDevEvent &event) __asm__("FUN_0903b858");
    void processDeallocateResult(const CLogDevEvent &event) __asm__("FUN_0903ab48");
    void processExtAllocateResult(const CLogDevEvent &event) __asm__("FUN_0903b628");
    void processExtDeallocateResult(const CLogDevEvent &event) __asm__("FUN_09039fd8");
    void processAllocateTimeout(const CLogDevEvent &event) __asm__("FUN_0903b4c4");
    void processDeallocateTimeout(const CLogDevEvent &event) __asm__("FUN_0903add8");
    void processExtAllocateTimeout(const CLogDevEvent &event) __asm__("FUN_0903b358");
    void processExtDeallocateTimeout(const CLogDevEvent &event) __asm__("FUN_0903acc4");
    void processAllocateError(const CLogDevEvent &event) __asm__("FUN_0903b148");
    void processDeallocateError(const CLogDevEvent &event) __asm__("FUN_0903a994");
    void processExtAllocateError(const CLogDevEvent &event) __asm__("FUN_0903af40");
    void processExtDeallocateError(const CLogDevEvent &event) __asm__("FUN_0903a754");

    CAllocateMethod *m_allocate;
    CExtAllocateMethod *m_extAllocate;
    CDeallocateMethod *m_deallocate;
    CExtDeallocateMethod *m_extDeallocate;
};

#endif
