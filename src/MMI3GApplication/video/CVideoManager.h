#ifndef CVIDEOMANAGER_H
#define CVIDEOMANAGER_H

#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoManagerRequest __asm__("d_09cdbef0");

enum {
    VIDEO_ANY = 0xff,
    VIDEO_REQUEST_FAILED = 1,
    FEATURE_VIDEO_STANDARD = 4,
    FEATURE_DEINTERLACING = 10
};

const char *featureName(const int &feature) __asm__("FUN_08426b00");

class CVideoConnection {
public:
    int isFeatureValid(const int &feature) __asm__("FUN_08433420");
    int setProperty(const int &feature) __asm__("FUN_084337d0");
    void applyProperty(const int &feature) __asm__("FUN_08434618");
    void setDeInterlacing(const int &mode) __asm__("FUN_084334f0");
    void setVideoStandard(const int &standard) __asm__("FUN_08434a54");
    void setFeature(const int &feature, const signed char &value) __asm__("FUN_08434bbc");
    void changeFeature(const int &feature, const short &step) __asm__("FUN_08434d18");

    const unsigned char &source() const { return m_source; }
    const unsigned char &sink() const { return m_sink; }

    int m_0;
    unsigned char m_source;
    unsigned char m_sink;
};

class CVideoConnectionList {
public:
    CVideoConnectionList();
    ~CVideoConnectionList();
    int count() const { return m_count; }
    CVideoConnection *&operator[](int i) __asm__("FUN_0805f3e4");
    void append(CVideoConnection *const &connection) __asm__("FUN_0805f580");
    void add(CVideoConnection *connection) { append(connection); }
    void resize(int n, CVideoConnection *const &fill = 0) __asm__("FUN_080774b0");

private:
    int m_count;
    int m_capacity;
    CVideoConnection **m_data;
    CVideoConnection *m_default;
};

class CVideoSink {
public:
    CVideoConnection *connection() __asm__("FUN_08429838");
    int applyFeature(CVideoConnection *connection, const int &feature, int force) __asm__("FUN_08436094");
    int testActivity(CVideoConnection *connection, int &activity, int &lock, int &standard) __asm__("FUN_084362f4");

private:
    int m_0[17];
};

class CVideoSinkList {
public:
    int count() const { return m_count; }
    CVideoSink &operator[](int i) __asm__("FUN_08429eac");

private:
    int m_count;
    int m_capacity;
    CVideoSink *m_data;
    CVideoSink *m_default;
};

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
    virtual void vf7c();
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

private:
    CVideoConnection *findActivityConnection(const unsigned char &source, const unsigned char &sink) __asm__("FUN_08429dcc");
    CVideoSink *findSink(const unsigned char &sink) __asm__("FUN_08429ee4");

    int m_0[4];
    CSGVideoManagementStubAccess *m_stub;
    int m_14[2];
    CVideoSinkList m_sinks;
    int m_2c[6];
    CVideoConnectionList m_connections;
};

#endif
