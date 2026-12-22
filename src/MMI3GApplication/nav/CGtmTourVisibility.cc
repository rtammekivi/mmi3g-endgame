/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CTourRequestC1Ev=0x08213d3c _ZN14CGuidedTourRefC1EP13CGtmDirectory=0x08230fa0 _ZN14CGuidedTourRefD1Ev=0x08230ffc memset=0x0804b7cc */
#pragma interface
#include "CNavTrace.h"

extern "C" void *memset(void *data, int value, unsigned int size);

extern const CNavTraceChannel fileErrorTrace __asm__("d_09bde0c4");
extern const char s_request[] __asm__("s_09424c38");
extern const char s_requestName[] __asm__("s_09424c5c");
extern const char s_empty[] __asm__("s_09424c6c");
extern const char s_tourNotFound[] __asm__("s_09424c70");
extern const char s_unknownMode[] __asm__("s_09424ca4");
extern const char s_sendResult[] __asm__("s_09424ce4");
extern const char s_answerName[] __asm__("s_09424d10");
extern const char s_requestFailed[] __asm__("s_09424d18");

extern int visibleTour __asm__("d_09a32a68");

struct CVisibilityRequest {
    int m_values[4];
    int m_mode;
};

struct CVisibilityReply {
    int m_values[4];
};

class CTourRequest {
public:
    CTourRequest();
    void set(const CVisibilityRequest *request) __asm__("FUN_08213e2c");
    void trace(const CNavTraceChannel &channel, const char *name, const char *text) __asm__("FUN_0821420c");
    int getType() __asm__("FUN_081fcf8c");
    int getId() __asm__("FUN_082050f4");
    void copyTo(CVisibilityReply *reply) __asm__("FUN_082141f8");

private:
    int m_values[7];
};

class CGtmDirectory {
private:
    int m_values[2070];
};

class CGuidedTourRef {
public:
    CGuidedTourRef(CGtmDirectory *directory);
    ~CGuidedTourRef();
    void select(int id, int mode) __asm__("FUN_08231170");
    int getIdentifier() __asm__("FUN_0822fc1a");

private:
    int m_values[790];
};

class CGtmTourSource {
public:
    void clear() __asm__("FUN_082338f4");
    void open(const CGuidedTourRef *tour) __asm__("FUN_08233b9c");
};

class CGtmManager {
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
    virtual void update();
    int setVisibility(const CVisibilityRequest *request, CVisibilityReply *reply) __asm__("FUN_08230114");

private:
    int m_values[271];
    CGtmDirectory m_directory;
    int m_values2[8658];
    CGtmTourSource m_source;
};

int CGtmManager::setVisibility(const CVisibilityRequest *request, CVisibilityReply *reply)
{
    int isChanged = 0;
    CTourRequest message;
    navTrace(guidedTourTrace, s_request);
    update();
    message.set(request);
    message.trace(guidedTourTrace, s_requestName, s_empty);
    if (message.getType() == 8) {
        int id = message.getId();
        if (request->m_mode == 1) {
            CGuidedTourRef tour(&m_directory);
            tour.select(id, 0);
            visibleTour = tour.getIdentifier();
            if (visibleTour) {
                isChanged = 1;
                m_source.clear();
                m_source.open(&tour);
            } else {
                navTrace(fileErrorTrace, s_tourNotFound, id);
            }
        } else if (request->m_mode == 2) {
            if (visibleTour == id) {
                visibleTour = 0;
                isChanged = 1;
            } else {
                navTrace(fileErrorTrace, s_tourNotFound, id);
            }
        } else {
            navTrace(fileErrorTrace, s_unknownMode, id);
        }
    }
    memset(reply, 0, sizeof(*reply));
    if (isChanged) {
        message.set(request);
        message.copyTo(reply);
        navTrace(guidedTourTrace, s_sendResult);
        message.trace(guidedTourTrace, s_answerName, s_empty);
    } else {
        navTrace(fileErrorTrace, s_requestFailed);
    }
    return isChanged;
}
