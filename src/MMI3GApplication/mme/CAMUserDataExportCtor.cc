/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN29CSGPersistencyAdminClientBaseC2EPv=0x0902fbd8 _ZN29CSGPersistencyAdminClientBaseD2Ev=0x0902fc44 _ZN13CUdeTimerBaseC2Ev=0x0808581c _ZN13CUdeTimerBaseD2Ev=0x080857fc _ZN12UserDataFileC1Ei=0x087f2d80 _ZN12UserDataFileD1Ev=0x087f2d08 _ZN17CInterfaceVersionC1Ess=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZN15CAMProfileEntryC1ERKhRK17CInterfaceVersionRKtRK9CHBString=0x087ebba4 _ZN15CAMProfileEntryD1Ev=0x087ebbe4 _ZN8CHBTimerC1EP13CUdeTimerBase=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV17CAMUserDataExport=0x09633944 _ZN17CAMUserDataExportC1ERK9CHBStringRKtP8CAMOwner=0x087ec558 _ZN17CAMUserDataExportD1Ev=0x087ec430 _ZN17CAMUserDataExportD0Ev=0x087ec2e8 _ZThn28_N17CAMUserDataExportD1Ev=0x087ec418 _ZThn16_N17CAMUserDataExportD1Ev=0x087ec424 _ZThn28_N17CAMUserDataExportD0Ev=0x087ec2d0 _ZThn16_N17CAMUserDataExportD0Ev=0x087ec2dc */
#pragma interface
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGPersistencyAdminClientBase.h"

void *operator new(unsigned size) throw();

class CSGEvent;

class CUdeTimerBase {
public:
    CUdeTimerBase();
    virtual ~CUdeTimerBase();
    virtual void processEvent(const CSGEvent &event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CUdeTimerBase *listener);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class UserDataFile {
public:
    UserDataFile(int n);
    ~UserDataFile();
    char m_data[0x148];
};

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);
    ~CInterfaceVersion();
    short major;
    short minor;
    short patch;
};

class CAMProfileEntry {
public:
    CAMProfileEntry(const unsigned char &profile, const CInterfaceVersion &version, const unsigned short &ids,
                    const CHBString &key);
    ~CAMProfileEntry();
    char m_data[16];
};

class CAMOwner;

extern const char strPersistencySysCtrl[] __asm__("s_09633fdc");
extern const char strAudioManagementDevCtrl[] __asm__("s_09633ff0");
extern const char msgUdeCtor[] __asm__("s_09634008");
extern const char keyVolPlay[] __asm__("s_0963403c");
extern const char keyVolNav[] __asm__("s_09634050");
extern const char keyVolAps[] __asm__("s_09634060");
extern const char msgUdeDtor[] __asm__("s_09633fb4");

class CAMUserDataExport : public CSGPersistencyAdminClientBase, public CUdeTimerBase {
public:
    CAMUserDataExport(const CHBString &name, const unsigned short &profile, CAMOwner *owner);
    virtual ~CAMUserDataExport();
    virtual void processEvent(const CSGEvent &event) __asm__("FUN_087ec1a8");

private:
    CAMOwner *m_owner;
    unsigned short m_profile;
    CHBString m_name;
    UserDataFile m_file;
    int m_180;
    int m_184;
    CHBString m_devCtrl;
    short m_version;
    CAMProfileEntry *m_entries[3];
    CHBTimer *m_importTimer;
    CHBTimer *m_exportTimer;
    int m_timeout;
};

CAMUserDataExport::CAMUserDataExport(const CHBString &name, const unsigned short &profile, CAMOwner *owner)
    : CSGPersistencyAdminClientBase((void *)strPersistencySysCtrl), m_owner(owner), m_profile(profile), m_name(name),
      m_file(4), m_180(1), m_184(1), m_devCtrl(strAudioManagementDevCtrl), m_version(0x1004), m_importTimer(0),
      m_exportTimer(0), m_timeout(10000)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    if (trace.isEnabled(64))
        trace.debug(msgUdeCtor, name.c_str(), profile);
    m_entries[0] = new CAMProfileEntry(1, CInterfaceVersion(1, 0), 14, CHBString(keyVolPlay));
    m_entries[1] = new CAMProfileEntry(7, CInterfaceVersion(1, 0), 1, CHBString(keyVolNav));
    m_entries[2] = new CAMProfileEntry(8, CInterfaceVersion(1, 0), 1, CHBString(keyVolAps));
    m_importTimer = new CHBTimer(this);
    m_exportTimer = new CHBTimer(this);
}

CAMUserDataExport::~CAMUserDataExport()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    trace.info(msgUdeDtor);
    for (int i = 0; i < 3; i++) {
        if (m_entries[i]) {
            delete m_entries[i];
            m_entries[i] = 0;
        }
    }
    if (m_importTimer) {
        m_importTimer->stop();
        delete m_importTimer;
        m_importTimer = 0;
    }
    if (m_exportTimer) {
        m_exportTimer->stop();
        delete m_exportTimer;
        m_exportTimer = 0;
    }
}
