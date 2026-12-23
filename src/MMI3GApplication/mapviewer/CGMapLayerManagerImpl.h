#ifndef CGMAPLAYERMANAGERIMPL_H
#define CGMAPLAYERMANAGERIMPL_H

#pragma interface

#include "CGMapLayerWindow.h"
#include "gf.h"

class CHBMessage;
class CHBString;
class CHBProxy;

class CSGMapWindow {
public:
    CSGMapWindow(int id, int display, unsigned flags, const CSGMapExtent &position, const CSGMapExtent &size);
    void setPriority(int priority) __asm__("FUN_080d2c84");

private:
    int m_id;
    int m_display;
    unsigned m_flags;
    int m_priority;
    CSGMapExtent m_position;
    CSGMapExtent m_size;
};

class CGMapWindowManagerStub {
public:
    CGMapWindowManagerStub();
    virtual ~CGMapWindowManagerStub();
    virtual void dispatch(CHBMessage *message);
    virtual int getInterfaceVersion();
    virtual void requestNewWindow(const int &displayable, const int &isTransparent, const CSGMapExtent &fixedSize) = 0;
    virtual void requestDeleteWindow(const CSGMapWindowId &id) = 0;
    virtual void requestSetViewport(const CSGMapWindowId &id, const CGMapLayerArea &area) = 0;
    virtual void requestUpdate(const CSGMapWindowId &id) = 0;
    virtual void requestCommitUpdate(const CSGMapWindowId &id) = 0;
    virtual void requestSetVisible(const CSGMapWindowId &id, const int &isVisible) = 0;
    virtual void requestConnect();
    virtual void requestDisconnect();
    virtual void responseNewWindow(const CSGMapWindowId &id);
    virtual void responseUpdate(const CSGMapWindowId &id, const CSGMapWindow &window);
    virtual void responseSetVisible(const CSGMapWindowId &id);
    virtual void responseConnect();
    virtual void responseDisconnect();
    virtual void onConnect();
    virtual void onDisconnect();
    virtual void requestSaveScreenshot(const CHBString &directory) = 0;
    int createToken() __asm__("FUN_0806fb00");

private:
    int m_4[26];
};

class CHBObject {
public:
    CHBObject();
    ~CHBObject();
    virtual void destroy();

private:
    int m_4[4];
};

class CGMapLayerWindowMap {
public:
    CGMapLayerWindowMap(int capacity);
    ~CGMapLayerWindowMap();
    struct Entry {
        int m_id;
        CGMapLayerWindow *m_window;
    };

    int count() const { return m_count; }
    const Entry &entry(int index) const __asm__("FUN_08d5bbf8");
    CGMapLayerWindow *const &at(int index) const __asm__("FUN_08d5bcec");
    int find(const int &id) const __asm__("FUN_08d5c244");
    int insert(const int &id, CGMapLayerWindow *const &window) __asm__("FUN_08d5cbe4");
    void remove(int first, int last) __asm__("FUN_08d5ccf4");

private:
    int m_count;
    int m_4[6];
};

class CGMapLayerManagerImpl : public CGMapWindowManagerStub, public CHBObject {
public:
    CGMapLayerManagerImpl(CHBProxy *proxy, int isLayerManagerUsed);
    virtual ~CGMapLayerManagerImpl();
    virtual void requestNewWindow(const int &displayable, const int &isTransparent, const CSGMapExtent &fixedSize) __asm__("FUN_08d5cc20");
    virtual void requestDeleteWindow(const CSGMapWindowId &id) __asm__("FUN_08d5cd6c");
    virtual void requestSetViewport(const CSGMapWindowId &id, const CGMapLayerArea &area) __asm__("FUN_08d5c74c");
    virtual void requestUpdate(const CSGMapWindowId &id) __asm__("FUN_08d5c588");
    virtual void requestCommitUpdate(const CSGMapWindowId &id) __asm__("FUN_08d5c45c");
    virtual void requestSetVisible(const CSGMapWindowId &id, const int &isVisible) __asm__("FUN_08d5c330");
    virtual void requestSaveScreenshot(const CHBString &directory) __asm__("FUN_08d5b4d0");

private:
    CGMapLayerWindow *getWindow(const CSGMapWindowId &id) __asm__("FUN_08d5c288");
    void initialize() __asm__("FUN_08d5b7ac");
    void connect() __asm__("FUN_08d5b644");
    void disconnect() __asm__("FUN_08d5b610");
    void registerDisplayable(CGMapLayerWindow *window) __asm__("FUN_08d5ba2c");
    void unregisterDisplayable(CGMapLayerWindow *window) __asm__("FUN_08d5b044");
    void changeSize(CGMapLayerWindow *window) __asm__("FUN_08d5b850");
    void clear(CGMapLayerWindow *window) __asm__("FUN_08d5b108");
    void showDisplayables() __asm__("FUN_08d5bc30");

    CGMapLayerWindowMap m_windows;
    int m_nextWindow;
    int m_isLayerManagerUsed;
    gf_dev_t m_gfDevice;
    int m_display;
    int m_isUnregisteredWhenHidden;
    int m_isClearedWhenHidden;
    CSGMapExtent m_displaySize;
};

#endif
