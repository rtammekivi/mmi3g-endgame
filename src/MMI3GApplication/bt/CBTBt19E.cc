/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file[] __asm__("s_095244e4");

struct CReqMsg {
    virtual ~CReqMsg();
    int m_4;
    char m_8[16];
    char m_24[4];
    char m_28[4];
};

struct CReqCallbacks {
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};

void fillMsgList(CReqMsg *msg, const int *list) __asm__("FUN_084933f4");
int call0849ac9c(char *sub, const int *a, const int *b, const int *c, CReqMsg *req) __asm__("FUN_0849ac9c");

class CReqDeviceResp {
public:
    void resp08493608(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg) __asm__("FUN_08493608");
    void resp08493530(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg) __asm__("FUN_08493530");
    void resp084937c0(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg) __asm__("FUN_084937c0");
    void resp08493450(int *p0, const int *p1, const int *val, int err, CReqMsg *msg) __asm__("FUN_08493450");
    void resp084936e4(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg) __asm__("FUN_084936e4");

private:
    CReqCallbacks *callbacks() { return (CReqCallbacks *)((char *)this + 20); }
    char m_0[20];
};

typedef void (*Fn08493608)(CReqCallbacks *, const int *, void *);

void CReqDeviceResp::resp08493608(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg)
{
    int L[2];
    if (msg == 0)
        hbAssertFailed(642, file);
    if (err == 0 && *val == 6) {
        fillMsgList(msg, p1);
        L[0] = 200;
        call0849ac9c((char *)this + 0x88, (const int *)msg->m_24, &L[0], p0, msg);
    } else {
        fillMsgList(msg, p1);
        callbacks()->resumeRequest(msg->m_4);
        char *vt = *(char **)callbacks() + 252;
        L[1] = err ? 5 : *val;
        (*(Fn08493608 *)(vt + 52))(callbacks(), &L[1], msg->m_8);
        if (msg)
            delete msg;
    }
}

int call0849b284(char *sub, const int *a, const int *b, const int *c, CReqMsg *req) __asm__("FUN_0849b284");

void CReqDeviceResp::resp084936e4(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg)
{
    int L[2];
    if (msg == 0)
        hbAssertFailed(465, file);
    if (err == 0 && *val == 6) {
        fillMsgList(msg, p1);
        L[0] = 200;
        call0849b284((char *)this + 0x88, (const int *)msg->m_24, &L[0], p0, msg);
    } else {
        fillMsgList(msg, p1);
        callbacks()->resumeRequest(msg->m_4);
        char *vt = *(char **)callbacks() + 252;
        L[1] = err ? 5 : *val;
        (*(Fn08493608 *)(vt + 24))(callbacks(), &L[1], msg->m_8);
        if (msg)
            delete msg;
    }
}

int call0849a0a0(char *sub, const int *a, const int *b, int *c, int *d, CReqMsg *req) __asm__("FUN_0849a0a0");

void CReqDeviceResp::resp08493450(int *p0, const int *p1, const int *val, int err, CReqMsg *msg)
{
    int L[2];
    if (msg == 0)
        hbAssertFailed(1020, file);
    if (err == 0 && *val == 6) {
        fillMsgList(msg, p1);
        L[0] = 200;
        call0849a0a0((char *)this + 0x88, (const int *)msg->m_24, (const int *)msg->m_28, &L[0], p0, msg);
    } else {
        fillMsgList(msg, p1);
        callbacks()->resumeRequest(msg->m_4);
        char *vt = *(char **)callbacks() + 316;
        L[1] = err ? 5 : *val;
        (*(Fn08493608 *)(vt + 48))(callbacks(), &L[1], msg->m_8);
        if (msg)
            delete msg;
    }
}

int call0849a634(char *sub, const int *a, const int *b, CReqMsg *req) __asm__("FUN_0849a634");
int call0849b898(char *sub, const int *a, const int *b, CReqMsg *req) __asm__("FUN_0849b898");

void CReqDeviceResp::resp08493530(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg)
{
    int L[2];
    if (msg == 0)
        hbAssertFailed(843, file);
    if (err == 0 && *val == 6) {
        fillMsgList(msg, p1);
        L[0] = 200;
        call0849a634((char *)this + 0x88, &L[0], p0, msg);
    } else {
        fillMsgList(msg, p1);
        callbacks()->resumeRequest(msg->m_4);
        char *vt = *(char **)callbacks() + 316;
        L[1] = err ? 5 : *val;
        (*(Fn08493608 *)(vt + 20))(callbacks(), &L[1], msg->m_8);
        if (msg)
            delete msg;
    }
}

void CReqDeviceResp::resp084937c0(const int *p0, const int *p1, const int *val, int err, CReqMsg *msg)
{
    int L[2];
    if (msg == 0)
        hbAssertFailed(264, file);
    if (err == 0 && *val == 6) {
        fillMsgList(msg, p1);
        L[0] = 200;
        call0849b898((char *)this + 0x88, &L[0], p0, msg);
    } else {
        fillMsgList(msg, p1);
        callbacks()->resumeRequest(msg->m_4);
        char *vt = *(char **)callbacks() + 188;
        L[1] = err ? 5 : *val;
        (*(Fn08493608 *)(vt + 56))(callbacks(), &L[1], msg->m_8);
        if (msg)
            delete msg;
    }
}
