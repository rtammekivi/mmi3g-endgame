/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac _ZN13CNavSemaphoreD1Ev=0x081fd0bc _ZN8CGrmPoolI24CGrmMostMsgRouteSectionsLi8EE6SEntryC1Ev=0x08202ce0 _ZN8CGrmPoolI24CGrmMostMsgRouteSectionsLi8EEC1Ev=0x08202d20 _ZN8CGrmPoolI23CGrmDestinationListSlotLi4EE6SEntryC1Ev=0x08202f54 _ZN8CGrmPoolI23CGrmDestinationListSlotLi4EEC1Ev=0x08202f74 _ZN8CGrmPoolI14CGrmReorderJobLi8EE6SEntryC1Ev=0x0820353c _ZN14CGrmReorderJobD1Ev=0x08202c64 _ZN8CGrmPoolI14CGrmReorderJobLi8EEC1Ev=0x0820355c _ZN8CGrmPoolI14CGrmReorderJobLi8EED1Ev=0x08202c84 _ZN8CGrmPoolI14CGrmReorderJobLi8EE15releaseFinishedEv=0x08203068 _ZN8CGrmPoolI26CVicinityDescriptionBufferLi2EE6SEntryC1Ev=0x08203394 _ZN26CVicinityDescriptionBufferD1Ev=0x082033b8 _ZN8CGrmPoolI26CVicinityDescriptionBufferLi2EEC1Ev=0x082033d0 _ZN8CGrmPoolI26CVicinityDescriptionBufferLi2EED1Ev=0x08203460 _ZN8CGrmPoolI14CGrmMostMsgMRDLi6EE6SEntryC1Ev=0x082035e8 _ZN14CGrmMostMsgMRDD1Ev=0x08204968 _ZN8CGrmPoolI14CGrmMostMsgMRDLi6EEC1Ev=0x0820360c _ZN8CGrmPoolI14CGrmMostMsgMRDLi6EED1Ev=0x08202e14 _ZN8CGrmPoolI14CGrmMostMsgMRDLi6EE15releaseFinishedEv=0x0820313c _ZN8CGrmPoolI14CGrmMostMsgHRILi6EE6SEntryC1Ev=0x0820369c _ZN14CGrmMostMsgHRID1Ev=0x08204bfc _ZN8CGrmPoolI14CGrmMostMsgHRILi6EEC1Ev=0x082036c0 _ZN8CGrmPoolI14CGrmMostMsgHRILi6EED1Ev=0x08202e74 _ZN8CGrmPoolI14CGrmMostMsgHRILi6EE15releaseFinishedEv=0x082031ac _ZN8CGrmPoolI30CGrmMostMsgVicinityDescriptionLi2EE6SEntryC1Ev=0x082038c4 _ZN30CGrmMostMsgVicinityDescriptionD1Ev=0x0820d6a4 _ZN8CGrmPoolI30CGrmMostMsgVicinityDescriptionLi2EEC1Ev=0x082038e8 _ZN8CGrmPoolI30CGrmMostMsgVicinityDescriptionLi2EED1Ev=0x08202ff8 _ZN8CGrmPoolI30CGrmMostMsgVicinityDescriptionLi2EE15releaseFinishedEv=0x082030cc _ZN8CGrmPoolI18CGrmMostMsgReorderLi1EED1Ev=0x08203830 _ZN8CGrmPoolI18CGrmMostMsgReorderLi1EE15releaseFinishedEv=0x08203230 _ZN18CGrmMostMsgReorderD1Ev=0x08203808 _ZN24CGrmMostMsgRouteSectionsD1Ev=0x08202d04 _ZN8CGrmPoolI24CGrmMostMsgRouteSectionsLi8EED1Ev=0x08202db0 _ZN20CGrmMostMsgRouteInfoD1Ev=0x08202ed4 _ZN8CGrmPoolI20CGrmMostMsgRouteInfoLi1EED1Ev=0x08202ef4 */
#pragma interface
#include "CGrmPool.h"

class CGrmMostMsgRouteSections {
public:
    ~CGrmMostMsgRouteSections();

private:
    char m_data[4264];
};

template CGrmPool<CGrmMostMsgRouteSections, 8>::CGrmPool();
template CGrmPool<CGrmMostMsgRouteSections, 8>::~CGrmPool();

class CGrmDestinationListSlot {
    char m_data[4];
};

template CGrmPool<CGrmDestinationListSlot, 4>::CGrmPool();

class CGrmReorderJob {
public:
    virtual ~CGrmReorderJob();
    int isFinished() const __asm__("FUN_08203058");

private:
    char m_data[24];
};

template CGrmPool<CGrmReorderJob, 8>::CGrmPool();
template CGrmPool<CGrmReorderJob, 8>::~CGrmPool();
template void CGrmPool<CGrmReorderJob, 8>::releaseFinished();

class CVicinityDescriptionBuffer {
public:
    ~CVicinityDescriptionBuffer();

private:
    char m_data[2080];
};

template CGrmPool<CVicinityDescriptionBuffer, 2>::CGrmPool();
template CGrmPool<CVicinityDescriptionBuffer, 2>::~CGrmPool();

class CGrmMostMsgMRD {
public:
    virtual ~CGrmMostMsgMRD();
    int isFinished() const __asm__("FUN_08207602");

private:
    char m_data[4136];
};

template CGrmPool<CGrmMostMsgMRD, 6>::CGrmPool();
template CGrmPool<CGrmMostMsgMRD, 6>::~CGrmPool();
template void CGrmPool<CGrmMostMsgMRD, 6>::releaseFinished();

class CGrmMostMsgHRI {
public:
    virtual ~CGrmMostMsgHRI();
    int isFinished() const __asm__("FUN_08207602");

private:
    char m_data[4140];
};

template CGrmPool<CGrmMostMsgHRI, 6>::CGrmPool();
template CGrmPool<CGrmMostMsgHRI, 6>::~CGrmPool();
template void CGrmPool<CGrmMostMsgHRI, 6>::releaseFinished();

class CGrmMostMsgVicinityDescription {
public:
    virtual ~CGrmMostMsgVicinityDescription();
    int isFinished() const __asm__("FUN_08203058");

private:
    char m_data[4108];
};

template CGrmPool<CGrmMostMsgVicinityDescription, 2>::CGrmPool();
template CGrmPool<CGrmMostMsgVicinityDescription, 2>::~CGrmPool();
template void CGrmPool<CGrmMostMsgVicinityDescription, 2>::releaseFinished();

class CGrmMostMsgReorder {
public:
    virtual ~CGrmMostMsgReorder();
    int isFinished() const __asm__("FUN_0820321c");

private:
    char m_data[4108];
};

template CGrmPool<CGrmMostMsgReorder, 1>::~CGrmPool();
template void CGrmPool<CGrmMostMsgReorder, 1>::releaseFinished();

class CGrmMostMsgRouteInfo {
public:
    virtual ~CGrmMostMsgRouteInfo();

private:
    char m_data[4096];
};

template CGrmPool<CGrmMostMsgRouteInfo, 1>::~CGrmPool();
