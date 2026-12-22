#ifndef CPERSISTENCYSYSCTRLCLIENTDATAMAPPER_H
#define CPERSISTENCYSYSCTRLCLIENTDATAMAPPER_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CPersistencyVersion {
public:
    int majorVersion() const { return m_major; }
    int minorVersion() const { return m_minor; }
private:
    unsigned short m_major;
    unsigned short m_minor;
};

class CHBByteStream {
public:
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
};

class CHBMessage {
public:
    const unsigned &updateId() const { return m_updateId; }

private:
    int m_0[7];
    unsigned m_updateId;
};

class CPersistencyProxyListener {
public:
    virtual ~CPersistencyProxyListener();

private:
    int m_4[3];
};

class CPersistencyProxy {
public:
    static CPersistencyProxy *getProxy(const char *roleName) __asm__("FUN_0852954c");
    static void releaseProxy(const char *roleName) __asm__("FUN_085295a8");
    void addListener(const CHBString &name) __asm__("FUN_08529688");
    void removeListener(const CHBString &name) __asm__("FUN_085296cc");
    int requestStoreGeneralData(CPersistencyProxyListener *listener, const CHBString &name, int setId,
                                const CPersistencyVersion &version, const CHBByteStream &data, const int &access,
                                const int &mode) __asm__("FUN_08529710");
    int requestStoreProfileData(CPersistencyProxyListener *listener, const CHBString &name, int setId,
                                const CPersistencyVersion &version, const CHBByteStream &data, const int &access,
                                const int &mode) __asm__("FUN_085297b0");
};

class CPersistencySysCtrlClientDataMapper : public CPersistencyProxyListener {
public:
    virtual ~CPersistencySysCtrlClientDataMapper();
    virtual void updated();
    virtual void requestProfileData(const unsigned char &setId, const CPersistencyVersion &version,
                                    const CHBByteStream &data);
    virtual void requestGeneralData(const unsigned char &setId, const CPersistencyVersion &version,
                                    const CHBByteStream &data);

    void registerClient(const CHBString &name) __asm__("FUN_08523990");
    int storeGeneralData(int setId, const CPersistencyVersion &version, const CHBByteStream &data, const int &access,
                         const int &mode) __asm__("FUN_08523a8c");
    int storeProfileData(int setId, const CPersistencyVersion &version, const CHBByteStream &data, const int &access,
                         const int &mode) __asm__("FUN_08523b5c");
    void traceUpdate(const CHBMessage *msg) __asm__("FUN_08523c2c");

private:
    CHBString m_name;
    CPersistencyProxy *m_proxy;
};

#endif
