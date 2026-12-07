/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file[] __asm__("s_095244e4");

struct CObjAccMsg {
    virtual ~CObjAccMsg();
    int m_4;
};

struct CObjAccCallbacks {
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};

class CObjAccDeviceResp {
public:
    void resp0848fd3c(int p0, int p1, int p2, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_0848fd3c");
    void resp08491008(int p0, int p1, int p2, int p3, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_08491008");
    void resp08490344(int p0, int p1, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_08490344");
    void resp0849181c(int p0, int p1, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_0849181c");
    void resp0848f76c(int p0, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_0848f76c");
    void resp08490550(const int *val, int err, CObjAccMsg *msg) __asm__("FUN_08490550");
    void resp08491334(const int *val, int err, CObjAccMsg *msg) __asm__("FUN_08491334");
    void resp08492444(int p0, int p1, const int *val, int err, CObjAccMsg *msg) __asm__("FUN_08492444");

private:
    CObjAccCallbacks *callbacks() { return (CObjAccCallbacks *)((char *)this + 20); }
    char m_0[20];
};

typedef void (*Fn0848fd3c)(CObjAccCallbacks *, const int *, int, int, int);
typedef void (*Fn08490344)(CObjAccCallbacks *, const int *, int, int);

void CObjAccDeviceResp::resp0848fd3c(int p0, int p1, int p2, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(498, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(Fn0848fd3c *)(*(char **)callbacks() + 252 + 28))(callbacks(), &(code = err ? 5 : *val), p0, p1, p2);
    if (msg)
        delete msg;
}

typedef void (*Fn08491008)(CObjAccCallbacks *, const int *, int, int, int, int);

void CObjAccDeviceResp::resp08491008(int p0, int p1, int p2, int p3, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1053, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(Fn08491008 *)(*(char **)callbacks() + 316 + 52))(callbacks(), &(code = err ? 5 : *val), p0, p1, p3, p2);
    if (msg)
        delete msg;
}

void CObjAccDeviceResp::resp08490344(int p0, int p1, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(675, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn08490344 *)(vt + 56))(callbacks(), &code, p0, p1);
    if (msg)
        delete msg;
}

void CObjAccDeviceResp::resp0849181c(int p0, int p1, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1251, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08490344 *)(vt + 20))(callbacks(), &code, p0, p1);
    if (msg)
        delete msg;
}

typedef void (*FnSlot0A)(CObjAccCallbacks *, const int *, int);
typedef void (*FnSlot0B)(CObjAccCallbacks *, const int *);
typedef void (*FnSlot0C)(CObjAccCallbacks *, const int *, int, int);

void CObjAccDeviceResp::resp0848f76c(int p0, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(321, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(FnSlot0A *)(*(char **)callbacks() + 252))(callbacks(), &(code = err ? 5 : *val), p0);
    if (msg)
        delete msg;
}

void CObjAccDeviceResp::resp08490550(const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(723, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(FnSlot0B *)(*(char **)callbacks() + 316))(callbacks(), &(code = err ? 5 : *val));
    if (msg)
        delete msg;
}

void CObjAccDeviceResp::resp08491334(const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1125, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(FnSlot0B *)(*(char **)callbacks() + 380))(callbacks(), &(code = err ? 5 : *val));
    if (msg)
        delete msg;
}

void CObjAccDeviceResp::resp08492444(int p0, int p1, const int *val, int err, CObjAccMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1565, file);
    callbacks()->resumeRequest(msg->m_4);
    int code;
    (*(FnSlot0C *)(*(char **)callbacks() + 444))(callbacks(), &(code = err ? 5 : *val), p0, p1);
    if (msg)
        delete msg;
}
