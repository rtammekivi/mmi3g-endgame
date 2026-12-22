#ifndef CGMAPVIEWIMPL_H
#define CGMAPVIEWIMPL_H
#pragma interface

#include "CGMapView.h"

struct CMapPerspective {
    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

struct CGMapViewServerState {
    int isConnected() const { return m_isConnected; }

    int m_isConnected;
};

class CGMapViewStub {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void reserved4(); virtual void reserved5(); virtual void reserved6();
    virtual void updateServerState(int state);
    virtual void reserved8(); virtual void reserved9(); virtual void reserved10(); virtual void reserved11();
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14(); virtual void reserved15();
    virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void reserved20(); virtual void reserved21(); virtual void reserved22(); virtual void reserved23();
    virtual void reserved24(); virtual void reserved25(); virtual void reserved26(); virtual void reserved27();
    virtual void reserved28(); virtual void reserved29(); virtual void reserved30(); virtual void reserved31();
    virtual void reserved32(); virtual void reserved33(); virtual void reserved34(); virtual void reserved35();
    virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void reserved41(); virtual void reserved42(); virtual void reserved43();
    virtual void reserved44(); virtual void reserved45(); virtual void reserved46(); virtual void reserved47();
    virtual void reserved48(); virtual void reserved49(); virtual void reserved50(); virtual void reserved51();
    virtual void reserved52(); virtual void reserved53(); virtual void reserved54(); virtual void reserved55();
    virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61(); virtual void reserved62(); virtual void reserved63();
    virtual void reserved64(); virtual void reserved65(); virtual void reserved66(); virtual void reserved67();
    virtual void reserved68(); virtual void reserved69(); virtual void reserved70(); virtual void reserved71();
    virtual void reserved72(); virtual void reserved73(); virtual void reserved74(); virtual void reserved75();
    virtual void reserved76(); virtual void reserved77(); virtual void reserved78(); virtual void reserved79();
    virtual void reserved80(); virtual void reserved81(); virtual void reserved82(); virtual void reserved83();
    virtual void reserved84(); virtual void reserved85(); virtual void reserved86(); virtual void reserved87();
    virtual void reserved88(); virtual void reserved89(); virtual void reserved90(); virtual void reserved91();
    virtual void reserved92(); virtual void reserved93(); virtual void reserved94();
    virtual void sendTransition(const void *transition);
    virtual void sendCamera(const void *transition);
    virtual void reserved97(); virtual void reserved98(); virtual void reserved99();
    virtual void sendTheme(const int &theme);
    virtual void sendMapMode(const int &isSuccessful);

    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
    void stateChanged() __asm__("FUN_08d2916c");
    void sendScale(float scale) __asm__("FUN_08d2a6cc");
    void sendMapAvailable(int isAvailable) __asm__("FUN_08d2a618");
    void sendViewport(const CGMapPosition &position) __asm__("FUN_08d2a52c");

private:
    char m_reserved[116];

protected:
    CGMapViewServerState m_server;
    char m_reservedAttributes[536];
};

class CGMapViewImpl : public CGMapViewStub {
public:
    void requestSetPosition(const CGMapPosition &position) __asm__("FUN_08d3e29c");
    void requestSetMarkerPriority(int id, const int &priority) __asm__("FUN_08d3e56c");
    void requestClearRoutes() __asm__("FUN_08d3e5bc");
    void requestClearFlags() __asm__("FUN_08d3e5fc");
    void requestShowArea(const int &left, const int &top, const int &size, const int &margin) __asm__("FUN_08d3e6a4");
    void requestSetViewport(const CGMapArea &area) __asm__("FUN_08d3e83c");
    void requestShow() __asm__("FUN_08d3eb4c");
    void requestShowAnimated() __asm__("FUN_08d3ebd4");
    void requestCancelDrawing() __asm__("FUN_08d3ec74");
    void requestCamera() __asm__("FUN_08d3ecc0");
    void requestSetTheme(const int &theme) __asm__("FUN_08d3ed94");
    void requestSetMarkerPosition(int position) __asm__("FUN_08d3ef94");
    void requestSetPerspective(const CMapPerspective &perspective) __asm__("FUN_08d3f0b8");
    void requestTransition() __asm__("FUN_08d3f130");
    void requestSetStyle(const int &style) __asm__("FUN_08d3f228");
    void requestSetMarkerVisible(int id, const int &isVisible) __asm__("FUN_08d3f270");
    void requestHidePois(const int &id) __asm__("FUN_08d3f324");
    void requestHighlightMarker(int id, const int &state) __asm__("FUN_08d3f36c");
    int serverState() const __asm__("FUN_08d3f4bc");
    void checkServerState() __asm__("FUN_08d3f574");
    void scaleChanged(float scale) __asm__("FUN_08d3f6bc");
    void mapAvailable(int isAvailable) __asm__("FUN_08d3f7c4");
    void viewportChanged(const CGMapPosition &position) __asm__("FUN_08d3f8d8");
    void requestSetMarkerMode(int mode) __asm__("FUN_08d3fbf4");
    void requestTheme() __asm__("FUN_08d3fd90");
    void mapModeChanged(int handle, int isSuccessful, const int &mode) __asm__("FUN_08d3fdd0");
    void requestInsertMarker(int type) __asm__("FUN_08d3fe80");
    void requestRemoveMarker() __asm__("FUN_08d3fefc");
    void requestSetInterval(const int &interval) __asm__("FUN_08d3ffe4");

private:
    int m_marker;
    char m_reservedView[8];
    CGMapView *m_view;
    char m_reservedController[36];
    int m_viewMode;
    char m_reservedState[64];
    int m_isMapAvailable;
};

#endif
