#ifndef CNAVDEVICEINTERSECTIONZOOMCTRL_H
#define CNAVDEVICEINTERSECTIONZOOMCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavIntersectionZoomClient {
public:
    CSNCNavIntersectionZoomClient();
    virtual ~CSNCNavIntersectionZoomClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

struct CZoomPosition {
    CZoomPosition();
    CZoomPosition &operator=(const CZoomPosition &other) __asm__("FUN_081db978");

    unsigned short m_session;
    int m_distance;
    unsigned short m_scale;
    int m_heading;
    unsigned char m_state;
    unsigned char m_type;
};

struct CZoomSize {
    int m_width;
    int m_height;
};

struct CZoomImage {
    CZoomImage(const CZoomImage &other);

    CMostPayload m_image;
    CZoomPosition m_position;
    CMostHandle m_handle;
    unsigned short m_session;
    int m_scale;
    CZoomSize m_size;
    CMostPayload m_palette;
};

struct CZoomFormat {
    CZoomFormat &operator=(const CZoomFormat &other) __asm__("FUN_081dba30");

    int m_0[4];
};

struct CSNCNavIntersectionZoomMessage;

class CSNCNavIntersectionZoomProxy : public CHBRequestProxy {
public:
    CSNCNavIntersectionZoomMessage *createMessage(int id) __asm__("FUN_081dbc5c");
    void registerUpdate(unsigned id, CSNCNavIntersectionZoomClient *client) __asm__("FUN_081dbc30");
    void requestZoom(const CMostHandle &handle, unsigned short session, unsigned char width, unsigned char height, int scale, const CZoomFormat &format) __asm__("FUN_081dbcfc");
    void requestImage(const CMostHandle &handle, unsigned short session, unsigned char width, unsigned char height, int scale, const CZoomFormat &format) __asm__("FUN_081dbd7c");
    void unregister(CSNCNavIntersectionZoomClient *client) __asm__("FUN_081dbc44");
    void release() __asm__("FUN_081dbbe8");

    int m_20[39];
    CMostHandle m_handle;
    unsigned short m_session;
    int m_192[3];
    int m_image;
};

CSNCNavIntersectionZoomProxy *getCSNCNavIntersectionZoomProxy(const char *name) __asm__("FUN_081dbbbc");

class CNavDeviceIntersectionZoomCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavIntersectionZoomClient {
public:
    CNavDeviceIntersectionZoomCtrl(int instance);
    virtual ~CNavDeviceIntersectionZoomCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081c3374");
    void onConnected() __asm__("FUN_081c3124");
    void onDisconnected() __asm__("FUN_081c30a0");
    void requestZoomStart(const CMostHandle &handle) __asm__("FUN_081c3148");
    void requestZoomStop(const CMostHandle &handle) __asm__("FUN_081c3184");
    void requestZoomImage(const CMostHandle &handle) __asm__("FUN_081c327c");
    void updateZoomState() __asm__("FUN_081c3040");
    void updateZoomInfo() __asm__("FUN_081c34f8");
    void handleZoomStart() __asm__("FUN_081c3590");
    void handleZoomStop() __asm__("FUN_081c3628");
    void handleZoomImage() __asm__("FUN_081c369c");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavIntersectionZoomProxy *m_proxy;
};

#endif
