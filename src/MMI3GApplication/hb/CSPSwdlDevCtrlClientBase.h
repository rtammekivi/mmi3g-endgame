#pragma interface

#include "CHBClientBase.h"
#include "CSPSwdlDevCtrlProxy.h"

class CHBClient_086c3d20 {
public:
    CHBClient_086c3d20();
    virtual ~CHBClient_086c3d20();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSwdlDevCtrlClientBase : public CHBClient_086c3d20, public CHBListener_093d4d2c {
public:
    CSPSwdlDevCtrlClientBase(void *context);
    virtual ~CSPSwdlDevCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_086c0d0c");
    virtual void onState(const int &state, const int &validity) __asm__("FUN_086c093c");
    virtual void onMode(const int &mode, const int &validity) __asm__("FUN_086c0950");
    virtual void onSource(const int &source, const int &validity) __asm__("FUN_086c0964");
    virtual void onProgress(const int &progress, const int &validity) __asm__("FUN_086c0978");
    virtual void onDevices(const CSwdlNumberList &devices, const int &validity) __asm__("FUN_086c098c");
    virtual void onModules(const CSwdlNumberList &modules, const int &validity) __asm__("FUN_086c09a0");
    virtual void onStep(const int &step, const int &validity) __asm__("FUN_086c09b4");
    virtual void onError(const int &error, const int &validity) __asm__("FUN_086c09c8");
    virtual void onMedia(const int &media, const int &validity) __asm__("FUN_086c09dc");
    virtual void onResult(const int &result, const int &validity) __asm__("FUN_086c09f0");
    virtual void onPhase(const int &phase, const int &validity) __asm__("FUN_086c0a04");
    virtual void onRequest5Failed(unsigned type) __asm__("FUN_086c0a18");
    virtual void onRequest6Failed(unsigned type) __asm__("FUN_086c0a2c");
    virtual void onRequest7Failed(unsigned type) __asm__("FUN_086c0a40");
    virtual void onRequest4Failed(unsigned type) __asm__("FUN_086c0a54");
    virtual void onResponse0(const CSwdlNumberList &names) __asm__("FUN_086c0a68");
    virtual void onRequest0Failed(unsigned type) __asm__("FUN_086c0a7c");
    virtual void onResponse1(const CSwdlNumberList &types, const CSPByteVector &flags, unsigned char number) __asm__("FUN_086c0a90");
    virtual void onRequest1Failed(unsigned type) __asm__("FUN_086c0aa4");
    virtual void onResponse2(int blockSize, unsigned char number, unsigned char isLame) __asm__("FUN_086c0ab8");
    virtual void onRequest2Failed(unsigned type) __asm__("FUN_086c0acc");
    virtual void onResponse3(const CSPVersionVector &moduleVersions, unsigned char number, unsigned char isLame) __asm__("FUN_086c0ae0");
    virtual void onRequest3Failed(unsigned type) __asm__("FUN_086c0af4");
    virtual void onResponse4(const CSwdlNumberList &moduleNames, unsigned char number, unsigned char isLame) __asm__("FUN_086c0b08");
    virtual void onRequest8Failed(unsigned type) __asm__("FUN_086c0b1c");
    virtual void onResponse5(int code) __asm__("FUN_086c0b30");
    virtual void onRequest9Failed(unsigned type) __asm__("FUN_086c0b44");
    virtual void onResponse6(unsigned short kind) __asm__("FUN_086c0b58");
    virtual void onRequest10Failed(unsigned type) __asm__("FUN_086c0b6c");
    virtual void onResponse7(const CHBString &name) __asm__("FUN_086c0b80");
    virtual void onRequest11Failed(unsigned type) __asm__("FUN_086c0b94");
    virtual void onResponse8(int code) __asm__("FUN_086c0ba8");
    virtual void onRequest15Failed(unsigned type) __asm__("FUN_086c0bbc");
    virtual void onResponse9(unsigned short action) __asm__("FUN_086c0bd0");
    virtual void onRequest12Failed(unsigned type) __asm__("FUN_086c0be4");
    virtual void onRequest13Failed(unsigned type) __asm__("FUN_086c0bf8");
    virtual void onRequest14Failed(unsigned type) __asm__("FUN_086c0c0c");
    virtual void onRequest16Failed(unsigned type) __asm__("FUN_086c0c20");
    virtual void onRequest17Failed(unsigned type) __asm__("FUN_086c0c34");
    virtual void onRequest18Failed(unsigned type) __asm__("FUN_086c0c48");
    virtual void onResponse10(const CHBString &path) __asm__("FUN_086c0c5c");
    virtual void onRequest19Failed(unsigned type) __asm__("FUN_086c0c70");
    virtual void onResponse11(const int &position, const int &size, const CSwdlNumberList &types, const CSPVersionVector &moduleSizes, const CSPVersionVector &moduleChecksums) __asm__("FUN_086c0c84");
    virtual void onRequest20Failed(unsigned type) __asm__("FUN_086c0c98");
    virtual void onRequest21Failed(unsigned type) __asm__("FUN_086c0cac");
    virtual void onUnhandled(unsigned id) __asm__("FUN_086c0cc0");
    virtual void notify1() __asm__("FUN_086c0ce0");
    virtual void notify2() __asm__("FUN_086c0cfc");

    void request(int id, bool start) __asm__("FUN_086c08f4");

private:
    CSPSwdlDevCtrlProxy *m_broker;
    int m_24;
};
