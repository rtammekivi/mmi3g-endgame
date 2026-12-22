/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CSGMicrophone23handleNotificationErrorEv=0x089c6a68 _ZN13CSGMicrophone22handlePreprocModeErrorEv=0x089c6ac8 _ZN13CSGMicrophone23handlePreprocStateErrorEv=0x089c6b28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CHBTrace.h"

extern const CHBTraceInfo traceCSGMicrophone __asm__("d_09d08c64");

class CSGMicrophoneMode {
public:
    int get() const { return m_value; }

private:
    int m_value;
};

class CSGMicrophoneBase {
public:
    virtual void b0();

private:
    int m_4[4];
};

class CSGMicrophoneStub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void responseSwitchPreprocMode(const int &mode);

    int m_4[26];
    CSGMicrophoneMode m_preprocMode;
};

class CSGMicrophone : public CSGMicrophoneBase, public CSGMicrophoneStub {
public:
    void handleNotificationError();
    void handlePreprocModeError();
    void handlePreprocStateError();
};

void CSGMicrophone::handleNotificationError()
{
    CHBTrace trace(&traceCSGMicrophone);
    CSGMicrophoneStub *stub = this;
    int mode = stub->m_preprocMode.get();
    stub->responseSwitchPreprocMode(0);
    stub->responseSwitchPreprocMode(mode);
}

void CSGMicrophone::handlePreprocModeError()
{
    CHBTrace trace(&traceCSGMicrophone);
    CSGMicrophoneStub *stub = this;
    int mode = stub->m_preprocMode.get();
    stub->responseSwitchPreprocMode(0);
    stub->responseSwitchPreprocMode(mode);
}

void CSGMicrophone::handlePreprocStateError()
{
    CHBTrace trace(&traceCSGMicrophone);
    CSGMicrophoneStub *stub = this;
    int mode = stub->m_preprocMode.get();
    stub->responseSwitchPreprocMode(0);
    stub->responseSwitchPreprocMode(mode);
}
