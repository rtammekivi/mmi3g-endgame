/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN7CPMediaC1Ev=0x0918c44c _ZN7CPMediaD1Ev=0x0918c478 */
#include "CHBTrace.h"

class CHBString {
public:
    ~CHBString();
    CHBString &operator=(const CHBString &other);

private:
    void *m_0;
};

extern const CHBTraceInfo virtualDeviceInfo __asm__("d_09cf78b8");
extern const CHBString emptyString __asm__("d_09a6b4c0");
extern const char msgNoCable[] __asm__("d_095e67ac");
extern const char msgUsb[] __asm__("d_095e67e8");
extern const char msgIpod[] __asm__("d_095e6834");
extern const char msgIpodWithUsb[] __asm__("d_095e6870");
extern const char msgAux[] __asm__("d_095e68c4");
extern const char msgIpodOld[] __asm__("d_095e6900");
extern const char msgAuxAv[] __asm__("d_095e6950");
extern const char msgMtpWithUsb[] __asm__("d_095e699c");
extern const char msgZune[] __asm__("d_095e69f0");
extern const char msgCea2017[] __asm__("d_095e6a3c");
extern const char msgBluetooth[] __asm__("d_095e6a88");
extern const char msgIpodVw[] __asm__("d_095e6ad8");
extern const char msgUnknown[] __asm__("d_095e6b24");

class CPMedia {
public:
    CPMedia();
    ~CPMedia();
    void clear()
    {
        m_slotFlags = 0;
        m_slottype = 0;
        m_storage = 0;
        m_mediatype = 7;
        m_controller = 4;
        m_msid = 0;
        m_fid = 0;
        m_flags = 0;
        m_path = emptyString;
        m_name = emptyString;
    }

    long long m_msid;
    long long m_fid;
    int m_type;
    CHBString m_name;
    CHBString m_path;
    int m_flags;
    int m_slotFlags;
    int m_slottype;
    int m_storage;
    int m_mediatype;
    int m_controller;
    int m_52;
};

class CPMediaEntries {
public:
    int count() const { return m_count; }
    CPMedia &operator[](int index) __asm__("FUN_0876e604");
    void remove(int first, int last) __asm__("FUN_0876f8b8");
    void append(const CPMedia &media) __asm__("FUN_0876ffa0");

private:
    int m_count;
};

class CPMediaList {
public:
    void addVirtualDevice(CPMediaEntries &entries) __asm__("FUN_0876ffbc");

private:
    int m_0[127];
    int m_508;
    int m_512;
    int m_516[81];
    int m_840;
};

void CPMediaList::addVirtualDevice(CPMediaEntries &entries)
{
    CHBTrace trace(&virtualDeviceInfo);
    m_840 = 0;
    for (int i = 0; i < entries.count(); i++) {
        CPMedia &media = entries[i];
        if (media.m_msid == 0 && media.m_fid == 0)
            entries.remove(i, i);
    }
    int code = m_508;
    if (m_512 != 0)
        code = 2;
    if (entries.count() > 0) {
        CPMedia media;
        media.clear();
        switch (code) {
        case 0:
        case 255:
            trace.info(msgNoCable, code);
            m_840 = 1;
            break;
        case 4:
            trace.info(msgUsb, code);
            break;
        case 12:
            trace.info(msgIpod);
            break;
        case 1:
            trace.info(msgIpodWithUsb);
            break;
        case 2:
            trace.info(msgAux, code);
            media.m_type = 8;
            entries.append(media);
            break;
        case 3:
            trace.info(msgIpodOld);
            m_840 = 1;
            media.m_type = 14;
            entries.append(media);
            break;
        case 10:
            trace.info(msgAuxAv);
            media.m_type = 14;
            entries.append(media);
            break;
        case 6:
            trace.info(msgMtpWithUsb);
            media.m_type = 14;
            entries.append(media);
            break;
        case 7:
            trace.info(msgZune);
            media.m_type = 14;
            entries.append(media);
            break;
        case 8:
            trace.info(msgCea2017);
            media.m_type = 14;
            entries.append(media);
            break;
        case 9:
            trace.info(msgBluetooth);
            media.m_type = 14;
            entries.append(media);
            break;
        case 11:
            trace.info(msgIpodVw);
            media.m_type = 14;
            entries.append(media);
            break;
        default:
            trace.info(msgUnknown);
            media.m_type = 14;
            entries.append(media);
            break;
        }
    }
}
