/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIdEC1Ev=0x08124b04 _ZN7CHBListIdED1Ev=0x08124b30 _ZN7CHBListIdE6insertEiiPKd=0x08124f24 _ZN7CHBListI16CGMapObjectStateEC1Ev=0x08d32668 _ZN7CHBListI16CGMapObjectStateED1Ev=0x08123080 _ZN7CHBListI16CGMapObjectStateE6insertEiiPKS0_=0x08124450 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjED1Ev=0x0804d504 _ZN7CHBListIjE6insertEiiPKj=0x0806bdc8 */
#pragma interface
#include "CGMapViewCommands.h"
#include "CHBList.h"

extern CMapViewerRequest setUpRequest __asm__("d_09d0deec");
extern const CMapViewerParameter setUpRoleName __asm__("d_09d0dedc");
extern const CMapViewerResult setUpResult __asm__("d_09d0ded4");
extern CMapViewerRequest setPoiVisibilityRequest __asm__("d_09d0dd04");
extern const CMapViewerParameter setPoiVisibilityRoleName __asm__("d_09d0dcf4");
extern const CMapViewerParameter setPoiVisibilityType __asm__("d_09d0dce4");
extern const CMapViewerParameter setPoiVisibilityState __asm__("d_09d0dcd4");
extern const CMapViewerResult setPoiVisibilityResult __asm__("d_09d0dccc");
extern CMapViewerRequest setVisibleTmcMessagesRequest __asm__("d_09d0da10");
extern const CMapViewerParameter setVisibleTmcMessagesRoleName __asm__("d_09d0da00");
extern const CMapViewerParameter setVisibleTmcMessagesId1 __asm__("d_09d0d9f0");
extern const CMapViewerParameter setVisibleTmcMessagesId2 __asm__("d_09d0d9e0");
extern const CMapViewerParameter setVisibleTmcMessagesId3 __asm__("d_09d0d9d0");
extern const CMapViewerResult setVisibleTmcMessagesResult __asm__("d_09d0d9c8");

struct CGMapObjectState {
    CGMapObjectState() : m_isVisible(0), m_type(0) {}

    int m_isVisible;
    int m_type;
};

template <> CHBList<double>::CHBList();
template <> CHBList<double>::~CHBList();
template <> void CHBList<double>::insert(int index, int n, const double *values);
template <> CHBList<CGMapObjectState>::CHBList();
template <> CHBList<CGMapObjectState>::~CHBList();
template <> void CHBList<CGMapObjectState>::insert(int index, int n, const CGMapObjectState *values);
template <> CHBList<unsigned>::CHBList(int capacity);
template <> CHBList<unsigned>::~CHBList();
template <> void CHBList<unsigned>::insert(int index, int n, const unsigned *values);

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

int handleSetUp() __asm__("FUN_08d48158");

int handleSetUp()
{
    CHBString roleName;
    setUpRequest.argument(setUpRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CHBList<double> scales;
        append(scales, 1000.0);
        append(scales, 10000.0);
        append(scales, 20000.0);
        append(scales, 40000.0);
        append(scales, 100000.0);
        view->setScales(scales);
        setUpRequest.setResult(setUpResult, CHBString(textOk));
    } else {
        setUpRequest.setResult(setUpResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetPoiVisibility() __asm__("FUN_08d48578");

int handleSetPoiVisibility()
{
    CHBString roleName;
    setPoiVisibilityRequest.argument(setPoiVisibilityRoleName, roleName);
    int type;
    setPoiVisibilityRequest.argument(setPoiVisibilityType, type);
    int state;
    setPoiVisibilityRequest.argument(setPoiVisibilityState, state);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CHBList<CGMapObjectState> states;
        CGMapObjectState objectState;
        append(states, objectState);
        objectState.m_isVisible = state != 0;
        objectState.m_type = type;
        append(states, objectState);
        view->showObjectStates(states);
        setPoiVisibilityRequest.setResult(setPoiVisibilityResult, CHBString(textOk));
    } else {
        setPoiVisibilityRequest.setResult(setPoiVisibilityResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetVisibleTmcMessages() __asm__("FUN_08d47320");

int handleSetVisibleTmcMessages()
{
    CHBString roleName;
    setVisibleTmcMessagesRequest.argument(setVisibleTmcMessagesRoleName, roleName);
    int id1 = 0;
    int id2 = 0;
    int id3 = 0;
    setVisibleTmcMessagesRequest.argument(setVisibleTmcMessagesId1, id1);
    setVisibleTmcMessagesRequest.argument(setVisibleTmcMessagesId2, id2);
    setVisibleTmcMessagesRequest.argument(setVisibleTmcMessagesId3, id3);
    CHBList<unsigned> messages(3);
    if (id1)
        append(messages, (unsigned)id1);
    if (id2)
        append(messages, (unsigned)id2);
    if (id3)
        append(messages, (unsigned)id3);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setVisibleTmcMessages(messages);
        setVisibleTmcMessagesRequest.setResult(setVisibleTmcMessagesResult, CHBString(textOk));
    } else {
        setVisibleTmcMessagesRequest.setResult(setVisibleTmcMessagesResult, CHBString(textWrongRoleName));
    }
    return 0;
}
