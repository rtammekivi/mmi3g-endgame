#ifndef CVIDEOCHANNEL_H
#define CVIDEOCHANNEL_H

#pragma interface
#include "CVideoConnection.h"

extern const CHBTraceInfo traceVideoChannel __asm__("d_09cdbfb4");

class CVideoPathSources {
public:
    unsigned char &operator[](int i) __asm__("FUN_08085ef4");

private:
    int m_0[4];
};

class CVideoControlInterface {
public:
    int openDevice(int quiet) __asm__("FUN_08430da8");
    int openSecondDevice(int quiet) __asm__("FUN_08430cd4");
    int switchVideoPath(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, int enable, int request) __asm__("FUN_08432fc8");
    int selectViewport(const unsigned char &source, const unsigned char &sink, unsigned char &selected, int allocate) __asm__("FUN_08432cb4");
    int switchViewport(unsigned char selected, const int &mode, unsigned char viewport, int request) __asm__("FUN_08432eac");
    int releaseViewport(unsigned char source, unsigned char sink) __asm__("FUN_08432d60");
    int showViewport(const unsigned char &sink, int visible, int request) __asm__("FUN_08431b70");
    int enableWatchdog(CVideoConnection *connection) __asm__("FUN_084322d4");
    int disableWatchdog(CVideoConnection *connection) __asm__("FUN_08431884");
    int setFeatureAtVP(CVideoConnection *connection, const int &feature, unsigned char viewport, int commit) __asm__("FUN_08432420");
    int findLastActiveViewport(const unsigned char &sink, unsigned char &viewport) __asm__("FUN_08431aa4");
    int getStatus(CVideoConnection *connection, int &activity, int &lock, int &standard) __asm__("FUN_08431dc0");
    int findViewport(CVideoConnection *connection, const int &feature, unsigned char &viewport) __asm__("FUN_08431ca4");

private:
    int findPath(unsigned char source, unsigned char sink, int &path) __asm__("FUN_08431994");
    int startWatchdog(CVideoConnection *connection, CVideoWatchdog watchdog) __asm__("FUN_084320a4");
    int stopWatchdog(CVideoConnection *connection, unsigned char watchdog) __asm__("FUN_08431350");
    int control(unsigned request, void *data, int size, int flags, int timeout) __asm__("FUN_0808028c");
    int controlResult() __asm__("FUN_08082e10");
    int commitSettings() __asm__("FUN_08430e54");
    int decoderStandard(const int &standard) __asm__("FUN_08431008");

    int m_0[6];
    CVideoPathSources m_sources;
};

class CVideoPendingList {
public:
    int count() const { return m_count; }
    CVideoConnection *&operator[](int i) __asm__("FUN_0807193c");

private:
    int m_count;
    int m_capacity;
    CVideoConnection **m_data;
    CVideoConnection *m_default;
};

class CVideoChannel {
public:
    CVideoChannel(const unsigned char &sink, CVideoControlInterface *control);
    ~CVideoChannel();
    CVideoConnection *connection() __asm__("FUN_08429838");
    int applyFeature(CVideoConnection *connection, const int &feature, int force) __asm__("FUN_08436094");
    int testActivity(CVideoConnection *connection, int &activity, int &lock, int &standard) __asm__("FUN_084362f4");
    int setVideoWatchdog(int enable) __asm__("FUN_0843641c");
    int switchVideoPath(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, int enable, int update) __asm__("FUN_08435b44");
    void print() __asm__("FUN_08436758");
    void releaseFocus(CVideoConnection *connection) __asm__("FUN_08436990");
    void requestFocus(CVideoConnection *connection) __asm__("FUN_08436bb4");

private:
    int applyFeatures(int restore) __asm__("FUN_08435e8c");
    int activate(CVideoConnection *connection) __asm__("FUN_08435fc0");
    void deactivate(int keep) __asm__("FUN_0843657c");
    void queue(CVideoConnection *connection) __asm__("FUN_08436a20");
    void suspendActive() __asm__("FUN_08436af4");

    unsigned char m_sink;
    CVideoConnection *m_active;
    CVideoPendingList m_pending;
    CVideoControlInterface *m_control;
};

class CVideoChannelList {
public:
    int count() const { return m_count; }
    CVideoChannel &operator[](int i) __asm__("FUN_08429eac");
    void append(const CVideoChannel &channel) __asm__("FUN_0842c0fc");

private:
    int m_count;
    int m_capacity;
    CVideoChannel *m_data;
    CVideoChannel *m_default;
};

#endif
