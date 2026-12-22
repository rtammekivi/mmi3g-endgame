#ifndef CVIDEOMANAGER_H
#define CVIDEOMANAGER_H

#pragma interface
#include "CVideoChannel.h"

extern const CHBTraceInfo traceVideoManagerRequest __asm__("d_09cdbef0");

enum { VIDEO_ANY = 0xff, VIDEO_REQUEST_FAILED = 1 };

class CSGVideoManagementStubAccess {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void responseVideoFocus(const unsigned char &source, const unsigned char &sink, const int &focus, const int &result);
    virtual void vf80();
    virtual void responseActivity(const unsigned char &source, const unsigned char &sink, const int &activity, const int &lock, const int &standard, const int &result);
    virtual void responseSetFeature(const unsigned char &source, const unsigned char &sink, const int &result);
};

class CVideoManager {
public:
    void loadPersistencyFeature(const int &feature) __asm__("FUN_08429f54");
    void findConnections(const unsigned char &source, const unsigned char &sink, CVideoConnectionList &connections) __asm__("FUN_0842af60");
    void requestSetDeInterlacing(const unsigned char &source, const unsigned char &sink, const int &mode) __asm__("FUN_0842b448");
    void requestSetVideoStandard(const unsigned char &source, const unsigned char &sink, const int &standard) __asm__("FUN_0842b5ac");
    void requestSetFeature(const unsigned char &source, const unsigned char &sink, const int &feature, const signed char &value) __asm__("FUN_0842b6f8");
    void requestChangeFeature(const unsigned char &source, const unsigned char &sink, const int &feature, const short &step) __asm__("FUN_0842b838");
    void requestActivityDetection(const unsigned char &source, const unsigned char &sink) __asm__("FUN_0842ba14");

    void requestVideoFocus(const unsigned char &source, const unsigned char &sink, const int &focus) __asm__("FUN_0842c2f0");

private:
    int prepareDevice(CVideoConnection *connection, const unsigned char &source, const unsigned char &sink);
    int hasActiveChannel() __asm__("FUN_0842987a");
    int isDecoderAvailable(int quiet) __asm__("FUN_08429c48");
    void printState() __asm__("FUN_0842a274");
    void notifyFocus() __asm__("FUN_0842a64c");
    CVideoConnection *findConnection(const unsigned char &source, const unsigned char &sink) __asm__("FUN_08429dcc");
    CVideoChannel *findChannel(const unsigned char &sink) __asm__("FUN_08429ee4");

    int m_0[4];
    CSGVideoManagementStubAccess *m_stub;
    int m_14[2];
    CVideoChannelList m_channels;
    int m_2c[6];
    CVideoConnectionList m_connections;
    CVideoControlInterface m_control;
};

#endif
