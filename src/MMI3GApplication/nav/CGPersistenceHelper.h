#ifndef CGPERSISTENCEHELPER_H
#define CGPERSISTENCEHELPER_H

#pragma interface
#include "CGMap2DCtrl.h"
#include "CHBString.h"

class CNavPersistenceStorage;
class CPNavPersistenceCtrl;

class CPNavPersistedData {
public:
    virtual CHBString description() = 0;
    virtual int verify(void *stream) = 0;
    virtual int read(void *stream) = 0;
    virtual int write(void *stream) = 0;
};

enum CNavPersistenceEvent {
    EVENT_NODATAAVAILABLE,
    EVENT_DATA_READ,
    EVENT_READ_ERROR,
    EVENT_DATA_WRITTEN,
    EVENT_WRITE_ERROR
};

class CPNavPersistenceListener {
public:
    virtual void onPersistenceEvent(CPNavPersistenceCtrl *controller, CNavPersistenceEvent event) = 0;
};

class CPNavPersistenceCtrl {
public:
    CPNavPersistenceCtrl(const CHBString &name, CNavPersistenceStorage *storage, int isAutomatic);
    virtual void onPersistenceEvent(int event);
    virtual ~CPNavPersistenceCtrl();
    virtual void setVersion(unsigned version);
    virtual void registerData(CPNavPersistedData *data);
    virtual void registerClient(CPNavPersistenceListener *client);
    virtual void registrationCompleted();

private:
    int m_4[16];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CGMapPersistenceNotifier {
public:
    CGMapPersistenceNotifier();
    virtual ~CGMapPersistenceNotifier();
    void notify(int id) __asm__("FUN_0811e570");

private:
    int m_4[3];
};

class CGMapHotspot {
public:
    CGMapHotspot();
    CGMapHotspot &operator=(const CGMapHotspot &other) __asm__("FUN_08d66b98");

private:
    int m_0[7];
};

class CGMapFeatureVisibilities {
public:
    CGMapFeatureVisibilities();
    ~CGMapFeatureVisibilities();

private:
    int m_0[5];
};

class CGMapPersistence {
public:
    enum Notification { NOTIFY_READ = 1, NOTIFY_WRITTEN, NOTIFY_FAILED };

    virtual void registerWindows(int count) = 0;
    virtual void setWindow(int index, const CGMapWindowInfo &info, const CGMapCameraState &camera) = 0;
    virtual void setVisibilities(const CGMapFeatureVisibilities &visibilities) = 0;
    virtual void setHotspot(const CGMapHotspot &hotspot) = 0;
    virtual void getWindow(int index, CGMapWindowInfo &info, CGMapCameraState &camera) = 0;
    virtual void getVisibilities(CGMapFeatureVisibilities &visibilities) = 0;
    virtual void getHotspot(CGMapHotspot &hotspot) = 0;
    virtual void flush() = 0;
    virtual void setInstance(int instance) = 0;
};

class CPNavPersistedWindow : public CPNavPersistedData {
public:
    CPNavPersistedWindow();
    virtual CHBString description();
    virtual int verify(void *stream);
    virtual int read(void *stream);
    virtual int write(void *stream);

    CGMapWindowInfo m_info;
    CGMapCameraState m_camera;
};

class CPNavPersistedVisibilities : public CPNavPersistedData {
public:
    CPNavPersistedVisibilities();
    ~CPNavPersistedVisibilities();
    virtual CHBString description();
    virtual int verify(void *stream);
    virtual int read(void *stream);
    virtual int write(void *stream);

    CGMapFeatureVisibilities m_visibilities;
};

class CPNavPersistedHotspot : public CPNavPersistedData {
public:
    CPNavPersistedHotspot();
    virtual CHBString description();
    virtual int verify(void *stream);
    virtual int read(void *stream);
    virtual int write(void *stream);

    CGMapHotspot m_hotspot;
};

template <> CHBList<CPNavPersistedWindow *>::CHBList();
template <> CHBList<CPNavPersistedWindow *>::~CHBList();
template <> CPNavPersistedWindow *&CHBList<CPNavPersistedWindow *>::operator[](int index);
template <> void CHBList<CPNavPersistedWindow *>::append(CPNavPersistedWindow *const &value);

class CGPersistenceHelper : public CHBObject,
                            public CGMapPersistenceNotifier,
                            public CGMapPersistence,
                            public CPNavPersistenceListener {
public:
    CGPersistenceHelper(CNavPersistenceStorage *storage);
    virtual ~CGPersistenceHelper();
    virtual void onPersistenceEvent(CPNavPersistenceCtrl *controller, CNavPersistenceEvent event) __asm__("FUN_08da93e4");
    virtual void registerWindows(int count) __asm__("FUN_08da996c");
    virtual void setInstance(int instance);
    virtual void setWindow(int index, const CGMapWindowInfo &info, const CGMapCameraState &camera) __asm__("FUN_08da98ec");
    virtual void setVisibilities(const CGMapFeatureVisibilities &visibilities);
    virtual void setHotspot(const CGMapHotspot &hotspot);
    virtual void getWindow(int index, CGMapWindowInfo &info, CGMapCameraState &camera) __asm__("FUN_08da986c");
    virtual void getVisibilities(CGMapFeatureVisibilities &visibilities);
    virtual void getHotspot(CGMapHotspot &hotspot) __asm__("FUN_08da94b4");
    virtual void flush();

private:
    CPNavPersistenceCtrl *m_controller;
    CHBList<CPNavPersistedWindow *> m_windows;
    CPNavPersistedVisibilities m_visibilities;
    CPNavPersistedHotspot m_hotspot;
    unsigned m_version;
};

#endif
