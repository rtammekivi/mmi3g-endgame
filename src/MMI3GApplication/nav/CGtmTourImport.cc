/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGuidedTourRefC1EP13CGtmDirectory=0x08230fa0 _ZN14CGuidedTourRefD1Ev=0x08230ffc strncpy=0x0804b1ac */
#pragma interface
#include "CNavTrace.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const CNavTraceChannel fileErrorTrace __asm__("d_09bde0c4");
extern const char s_importRequest[] __asm__("s_094249ec");
extern const char s_importFailed[] __asm__("s_09424a10");
extern const char s_importPath[] __asm__("s_09424a40");
extern const char s_sentResult[] __asm__("s_09424a84");

class CNavRing;
CNavRing *getNavRing() __asm__("FUN_081fc9ec");
int writeRing(CNavRing *ring, const void *data, unsigned int size, int mode) __asm__("FUN_08ea1938");

struct CImportResultMessage {
    int m_request;
    int m_type;
    int m_value;
    int m_id;
    char m_path[1052];
};

class CGtmDirectory {
private:
    int m_values[2070];
};

class CGuidedTourRef {
public:
    CGuidedTourRef(CGtmDirectory *directory);
    ~CGuidedTourRef();
    bool find() __asm__("FUN_08231018");
    int getIdentifier() __asm__("FUN_0822fc1a");
    const char *getPath() __asm__("FUN_0822fc6a");

private:
    int m_values[790];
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
    int importTour(int request) __asm__("FUN_0822fda0");

private:
    int m_values[271];
    CGtmDirectory m_directory;
    int m_values2[4657];
    int m_hasImported;
};

int CGtmManager::importTour(int request)
{
    register int result __asm__("r10") = 1;
    navTrace(guidedTourTrace, s_importRequest, request);
    update();
    CImportResultMessage message;
    message.m_id = 0;
    message.m_path[0] = 0;
    CGuidedTourRef tour(&m_directory);
    if (!tour.find()) {
        navTrace(fileErrorTrace, s_importFailed);
        result = 0;
    } else {
        message.m_id = tour.getIdentifier();
        strncpy(message.m_path, tour.getPath(), 256);
        navTrace(guidedTourTrace, s_importPath, message.m_path);
        m_hasImported = result;
        result = 0;
        CNavRing *ring = getNavRing();
        message.m_request = request;
        message.m_type = 0xe93;
        register int zero __asm__("r1") = 0;
        __asm__("" : "+r"(zero));
        message.m_value = zero;
        if (ring && writeRing(ring, &message, sizeof(message), 0) == 0)
            result = 1;
        navTrace(guidedTourTrace, s_sentResult, message.m_id, message.m_path);
    }
    return result;
}
