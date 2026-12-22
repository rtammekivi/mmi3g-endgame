#ifndef LIPOIAH_H
#define LIPOIAH_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLiPoiAh __asm__("d_09ce1450");
extern const CHBTraceInfo traceLiPoiAhResponse __asm__("d_09ce1444");

enum LiPoiMode { LIPOI_MODE_LI, LIPOI_MODE_POI };

class CSGNavListener;

class CSGNavLiPoiProxy {
public:
    int requestLI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_08175e98");
    int requestLI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_08175f48");
    int requestLI_RequestValueList(CSGNavListener *listener, const int &start, int count, int flags) __asm__("FUN_08175f90");
    int requestLI_SelectListItem(CSGNavListener *listener, int index) __asm__("FUN_08176014");
    int requestLI_SelectInput(CSGNavListener *listener) __asm__("FUN_08176068");
    int requestLI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion) __asm__("FUN_081760b0");
    int requestLI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_0817612c");
    int requestPOI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_0817637c");
    int requestPOI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_081763e4");
    int requestPOI_RequestValueList(CSGNavListener *listener, const int &start, int count, int flags) __asm__("FUN_08176868");
    int requestPOI_SelectInput(CSGNavListener *listener, int flags) __asm__("FUN_081769c4");
    int requestPOI_SelectListItem(CSGNavListener *listener, int index, int flags) __asm__("FUN_08176a18");
    int requestPOI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion, int flags) __asm__("FUN_08176a84");
    int requestPOI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_08176b5c");
};

class CSPHNavPresCtrl {
public:
    CSGNavListener *listener() { return (CSGNavListener *)m_listener; }

    char m_pad0[1900];
    char m_listener[4];
};

class LiPoiAh {
public:
    void requestAddCharacter(const LiPoiMode &mode, const CHBString &character) __asm__("FUN_0859e5d8");
    void requestDeleteAllCharacters(const LiPoiMode &mode) __asm__("FUN_0859e6d8");
    void requestSelectInput(const LiPoiMode &mode) __asm__("FUN_0859ec24");
    void requestSelectListItem(const LiPoiMode &mode, const int &index) __asm__("FUN_0859ecb8");
    void requestSetInput(const LiPoiMode &mode, const CHBString &input, const int &criterion) __asm__("FUN_0859ed54");
    void requestUndoCharacter(const LiPoiMode &mode) __asm__("FUN_0859ee00");
    void requestRequestValueList(const LiPoiMode &mode, const int &start, const int &count) __asm__("FUN_0859ee90");

private:
    int m_0;
    CSGNavLiPoiProxy *m_proxy;
    int m_8;
    CSPHNavPresCtrl *m_ctrl;
};

#endif
