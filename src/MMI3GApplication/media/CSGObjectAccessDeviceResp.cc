/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file[] __asm__("s_095244e4");

struct CSGObjectAccessDeviceMsg {
    virtual ~CSGObjectAccessDeviceMsg();
    int m_4;
};

struct CSGObjectAccessDeviceCallbacks {
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};


class CSGObjectAccessDevice {
public:
    void resp0848f574(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848f574");
    void resp0848f670(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848f670");
    void resp0848f870(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848f870");
    void resp0848f964(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848f964");
    void resp0848fa60(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848fa60");
    void resp0848fb4c(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848fb4c");
    void resp0848fc40(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848fc40");
    void resp0848fe5c(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848fe5c");
    void resp0848ff64(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0848ff64");
    void resp08490060(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490060");
    void resp08490154(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490154");
    void resp08490248(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490248");
    void resp0849044c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849044c");
    void resp08490658(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490658");
    void resp08490754(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490754");
    void resp08490848(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490848");
    void resp08490934(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490934");
    void resp08490a30(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490a30");
    void resp08490b34(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490b34");
    void resp08490c28(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490c28");
    void resp08490d24(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490d24");
    void resp08490e10(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490e10");
    void resp08490f0c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08490f0c");
    void resp0849112c(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849112c");
    void resp08491238(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491238");
    void resp08491430(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491430");
    void resp08491524(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491524");
    void resp08491634(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491634");
    void resp08491728(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491728");
    void resp0849191c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849191c");
    void resp08491a20(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491a20");
    void resp08491b24(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491b24");
    void resp08491d38(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491d38");
    void resp08491e48(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491e48");
    void resp08491f54(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08491f54");
    void resp0849205c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849205c");
    void resp08492160(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08492160");
    void resp0849225c(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849225c");
    void resp08492350(const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_08492350");
    void resp0849254c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849254c");
    void resp0849265c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg) __asm__("FUN_0849265c");

private:
    CSGObjectAccessDeviceCallbacks *callbacks() { return (CSGObjectAccessDeviceCallbacks *)((char *)this + 20); }
    char m_0[20];
};

typedef void (*Fn0848f574)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0848f574(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(240, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 188;
    int code = err ? 5 : *val;
    (*(Fn0848f574 *)(vt + 52))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0848f670)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0848f670(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(297, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 188;
    int code = err ? 5 : *val;
    (*(Fn0848f670 *)(vt + 60))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0848f870)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0848f870(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(345, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848f870 *)(vt + 4))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0848f964)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0848f964(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(369, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848f964 *)(vt + 8))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0848fa60)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0848fa60(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(393, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848fa60 *)(vt + 12))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0848fb4c)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0848fb4c(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(417, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848fb4c *)(vt + 16))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0848fc40)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0848fc40(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(441, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848fc40 *)(vt + 20))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0848fe5c)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0848fe5c(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(522, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848fe5c *)(vt + 32))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0848ff64)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0848ff64(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(546, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0848ff64 *)(vt + 36))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490060)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490060(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(570, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn08490060 *)(vt + 40))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490154)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490154(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(594, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn08490154 *)(vt + 44))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490248)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490248(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(618, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn08490248 *)(vt + 48))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0849044c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0849044c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(699, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 252;
    int code = err ? 5 : *val;
    (*(Fn0849044c *)(vt + 60))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490658)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490658(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(747, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490658 *)(vt + 4))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490754)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490754(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(771, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490754 *)(vt + 8))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490848)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490848(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(795, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490848 *)(vt + 12))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490934)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490934(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(819, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490934 *)(vt + 16))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490a30)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490a30(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(876, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490a30 *)(vt + 24))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490b34)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490b34(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(900, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490b34 *)(vt + 28))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490c28)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490c28(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(924, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490c28 *)(vt + 32))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08490d24)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490d24(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(948, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490d24 *)(vt + 36))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490e10)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08490e10(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(972, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490e10 *)(vt + 40))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08490f0c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08490f0c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(996, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08490f0c *)(vt + 44))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0849112c)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0849112c(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1077, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn0849112c *)(vt + 56))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08491238)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08491238(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1101, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 316;
    int code = err ? 5 : *val;
    (*(Fn08491238 *)(vt + 60))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08491430)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08491430(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1149, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491430 *)(vt + 4))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08491524)(CSGObjectAccessDeviceCallbacks *, int, const int *);

void CSGObjectAccessDevice::resp08491524(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1175, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491524 *)(vt + 8))(callbacks(), p0, &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08491634)(CSGObjectAccessDeviceCallbacks *, int, const int *);

void CSGObjectAccessDevice::resp08491634(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1200, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491634 *)(vt + 12))(callbacks(), p0, &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08491728)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08491728(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1227, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491728 *)(vt + 16))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0849191c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0849191c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1275, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn0849191c *)(vt + 24))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08491a20)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08491a20(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1299, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491a20 *)(vt + 28))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08491b24)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08491b24(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1323, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491b24 *)(vt + 32))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08491d38)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp08491d38(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1396, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491d38 *)(vt + 36))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08491e48)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08491e48(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1420, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491e48 *)(vt + 40))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08491f54)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08491f54(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1444, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08491f54 *)(vt + 44))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0849205c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0849205c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1468, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn0849205c *)(vt + 48))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn08492160)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08492160(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1492, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08492160 *)(vt + 52))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0849225c)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp0849225c(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1516, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn0849225c *)(vt + 56))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn08492350)(CSGObjectAccessDeviceCallbacks *, const int *);

void CSGObjectAccessDevice::resp08492350(const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1541, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 380;
    int code = err ? 5 : *val;
    (*(Fn08492350 *)(vt + 60))(callbacks(), &code);
    if (msg)
        delete msg;
}

typedef void (*Fn0849254c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0849254c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1589, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 444;
    int code = err ? 5 : *val;
    (*(Fn0849254c *)(vt + 4))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

typedef void (*Fn0849265c)(CSGObjectAccessDeviceCallbacks *, const int *, int);

void CSGObjectAccessDevice::resp0849265c(int p0, const int *val, int err, CSGObjectAccessDeviceMsg *msg)
{
    if (msg == 0)
        hbAssertFailed(1612, file);
    callbacks()->resumeRequest(msg->m_4);
    char *vt = *(char **)callbacks() + 444;
    int code = err ? 5 : *val;
    (*(Fn0849265c *)(vt + 8))(callbacks(), &code, p0);
    if (msg)
        delete msg;
}

