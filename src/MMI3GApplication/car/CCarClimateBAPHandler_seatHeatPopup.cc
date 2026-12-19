/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14SSeatHeatPopupC1Ev=0x09144802 _ZN14SSeatHeatPopupD1Ev=0x0914483e */
#include "CHBTrace.h"

extern const CHBTraceInfo tracePopup __asm__("d_09cfdb14");
extern const char sPopupCurrent[] __asm__("s_09669754");
extern const char sPopupActivateBoth[] __asm__("s_096697c8");
extern const char sPopupCancelBoth[] __asm__("s_09669814");
extern const char sPopupActivateVL[] __asm__("s_09669860");
extern const char sPopupDeactivateVL[] __asm__("s_0966988c");
extern const char sPopupActivateVR[] __asm__("s_096698bc");
extern const char sPopupDeactivateVR[] __asm__("s_096698e8");
extern const char sPopupActivateHL[] __asm__("s_09669918");
extern const char sPopupDeactivateHL[] __asm__("s_09669944");
extern const char sPopupActivateHR[] __asm__("s_09669974");
extern const char sPopupDeactivateHR[] __asm__("s_096699a4");

extern int popupPrev[4] __asm__("d_09a3bac0");
extern unsigned char popupActive __asm__("d_09a3bad0");

int propByte(const void *element) __asm__("FUN_0809d03c");

class SSeatHeatPopup {
public:
    SSeatHeatPopup();
    ~SSeatHeatPopup();
    int vl;
    int vr;
    int hl;
    int hr;
};

class DSICarClimateListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void setPopup(const SSeatHeatPopup &p);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void cancelPopup(const int &vl, const int &vr, const int &hl, const int &hr);
};

class CCarClimateModel;

char *acMasterRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processPopup(int pos) __asm__("FUN_0884a4c0");
    int mapMode(unsigned char mode) __asm__("FUN_0884a3d8");

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
};

static inline void tracePrev(CHBTrace &trace, const char *fmt)
{
    trace.info(fmt, popupPrev[0], popupPrev[1], popupPrev[2], popupPrev[3]);
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isPopupPos(int pos)
{
    return (unsigned int)(pos - 60) <= 3 || pos == 67;
}

static inline int isBoth(unsigned char v)
{
    return v == 17 || v == 34;
}

void CCarClimateBAPHandler::processPopup(int pos)
{
    CHBTrace trace(&tracePopup);
    char *rec = acMasterRecord(m_model);
    SSeatHeatPopup st;
    if (isPopupPos(pos) || isEitherPos(pos, 68, -1)) {
        if (trace.isEnabled(64)) {
            int vl = (unsigned char)propByte(rec + 0x778);
            int vr = (unsigned char)propByte(rec + 0x790);
            int hl = (unsigned char)propByte(rec + 0x7a8);
            int hr = (unsigned char)propByte(rec + 0x7c0);
            int popups = (unsigned char)propByte(rec + 0x838);
            int request = propByte(rec + 0x820);
            int response = propByte(rec + 0x808);
            trace.debug(sPopupCurrent, vl, vr, hl, hr, popups, request, response);
        }
        if ((unsigned char)propByte(rec + 0x838) == 0) {
            popupActive = 0;
            return;
        }
        if (((unsigned char)propByte(rec + 0x838) == 17 || (unsigned char)propByte(rec + 0x838) == 34) && propByte(rec + 0x820) == 1) {
            popupActive |= propByte(rec + 0x838);
            st.vl = popupActive & 1 ? mapMode(propByte(rec + 0x778)) : 0;
            st.vr = popupActive >> 4 & 1 ? mapMode(propByte(rec + 0x790)) : 0;
            st.hl = popupActive >> 1 & 1 ? mapMode(propByte(rec + 0x7a8)) : 0;
            st.hr = popupActive >> 5 & 1 ? mapMode(propByte(rec + 0x7c0)) : 0;
            m_listener->setPopup(st);
            popupPrev[0] = popupActive & 1 ? mapMode(propByte(rec + 0x778)) : 0;
            popupPrev[1] = popupActive >> 4 & 1 ? mapMode(propByte(rec + 0x790)) : 0;
            popupPrev[2] = popupActive >> 1 & 1 ? mapMode(propByte(rec + 0x7a8)) : 0;
            popupPrev[3] = popupActive >> 5 & 1 ? mapMode(propByte(rec + 0x7c0)) : 0;
            tracePrev(trace, sPopupActivateBoth);
            return;
        }
        if (((unsigned char)propByte(rec + 0x838) == 17 || (unsigned char)propByte(rec + 0x838) == 34) && propByte(rec + 0x820) == 0) {
            m_listener->cancelPopup(popupPrev[0], popupPrev[1], popupPrev[2], popupPrev[3]);
            popupActive &= ~propByte(rec + 0x838);
            st.vl = 0;
            st.vr = 0;
            st.hl = 0;
            st.hr = 0;
            m_listener->setPopup(st);
            tracePrev(trace, sPopupCancelBoth);
            return;
        }
        if ((unsigned char)propByte(rec + 0x838) & 1 && propByte(rec + 0x820) == 1) {
            st.vl = mapMode(propByte(rec + 0x778));
            st.vr = popupActive >> 4 & 1 ? mapMode(propByte(rec + 0x790)) : 0;
            st.hl = 0;
            st.hr = 0;
            m_listener->setPopup(st);
            popupActive |= 1;
            popupPrev[0] = mapMode(propByte(rec + 0x778));
            trace.info(sPopupActivateVL, popupPrev[0]);
        } else if ((unsigned char)propByte(rec + 0x838) & 1 && propByte(rec + 0x820) == 0) {
            m_listener->cancelPopup(popupPrev[0], 0, 0, 0);
            st.vl = 0;
            st.vr = mapMode(propByte(rec + 0x790));
            st.hl = 0;
            st.hr = 0;
            m_listener->setPopup(st);
            popupActive &= ~1;
            trace.info(sPopupDeactivateVL, popupPrev[0]);
        }
        if ((unsigned char)propByte(rec + 0x838) >> 4 & 1 && propByte(rec + 0x820) == 1) {
            st.vl = popupActive & 1 ? mapMode(propByte(rec + 0x778)) : 0;
            st.vr = mapMode(propByte(rec + 0x790));
            st.hl = 0;
            st.hr = 0;
            m_listener->setPopup(st);
            popupPrev[1] = mapMode(propByte(rec + 0x790));
            popupActive |= 16;
            trace.info(sPopupActivateVR, popupPrev[1]);
        } else if ((unsigned char)propByte(rec + 0x838) >> 4 & 1 && propByte(rec + 0x820) == 0) {
            m_listener->cancelPopup(0, popupPrev[1], 0, 0);
            st.vl = mapMode(propByte(rec + 0x778));
            st.vr = 0;
            st.hl = 0;
            st.hr = 0;
            m_listener->setPopup(st);
            popupActive &= ~16;
            trace.info(sPopupDeactivateVR, popupPrev[1]);
        }
        if ((unsigned char)propByte(rec + 0x838) >> 1 & 1 && propByte(rec + 0x820) == 1) {
            st.vl = 0;
            st.vr = 0;
            st.hl = mapMode(propByte(rec + 0x7a8));
            st.hr = popupActive >> 5 & 1 ? mapMode(propByte(rec + 0x7a8)) : 0;
            m_listener->setPopup(st);
            popupPrev[2] = mapMode(propByte(rec + 0x7a8));
            popupActive |= 2;
            trace.info(sPopupActivateHL, popupPrev[2]);
        } else if ((unsigned char)propByte(rec + 0x838) >> 1 & 1 && propByte(rec + 0x820) == 0) {
            m_listener->cancelPopup(0, 0, popupPrev[2], 0);
            st.vl = 0;
            st.vr = 0;
            st.hl = 0;
            st.hr = mapMode(propByte(rec + 0x7a8));
            m_listener->setPopup(st);
            popupActive &= ~2;
            trace.info(sPopupDeactivateHL, popupPrev[2]);
        }
        if ((unsigned char)propByte(rec + 0x838) >> 5 & 1 && propByte(rec + 0x820) == 1) {
            st.vl = 0;
            st.vr = 0;
            st.hl = popupActive >> 1 & 1 ? mapMode(propByte(rec + 0x7a8)) : 0;
            st.hr = mapMode(propByte(rec + 0x7c0));
            m_listener->setPopup(st);
            popupPrev[3] = mapMode(propByte(rec + 0x7c0));
            popupActive |= 32;
            trace.info(sPopupActivateHR, popupPrev[3]);
        } else if ((unsigned char)propByte(rec + 0x838) >> 5 & 1 && propByte(rec + 0x820) == 0) {
            m_listener->cancelPopup(0, 0, 0, popupPrev[3]);
            st.vl = 0;
            st.vr = 0;
            st.hl = mapMode(propByte(rec + 0x7a8));
            st.hr = 0;
            m_listener->setPopup(st);
            popupActive &= ~32;
            trace.info(sPopupDeactivateHR, popupPrev[3]);
        }
    }
}
