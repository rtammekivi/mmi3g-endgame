/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueD1Ev=0x0807d524 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

class CVMValue {
public:
    CVMValue();
    ~CVMValue();
    char m_data[24];
};

class UserDataFile {
public:
    void setUserData(const CHBString &key, const CHBString &value) __asm__("FUN_087f2f18");
    bool load(const CHBString &filename) __asm__("FUN_087f3378");
    const CHBString &getUserDataValue(const CHBString &key) const __asm__("FUN_087f3308");
    char m_data[0x148];
};

class CAMTimer {
public:
    void start(int ms, int once) __asm__("FUN_08094afc");
};

struct CAMProfileEntry {
    unsigned char m_profile;
    unsigned char m_1;
    unsigned short m_ids;
};

class CAMSoundStub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void responseCreateExportFile(const unsigned short &profile, const int &result);
    virtual void responseImportFile(const unsigned short &profile, const int &result);
};

struct CAMOwner {
    CAMSoundStub *soundStub() { return (CAMSoundStub *)((char *)this + 0xe0); }
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char udeFile[] __asm__("s_096339f0");
extern const char msgImportUserData[] __asm__("s_09634510");
extern const char strEmpty[] __asm__("s_09634534");
extern const char msgImportRequest[] __asm__("s_09634538");
extern const char msgImportPartial[] __asm__("s_0963458c");
extern const char msgImportFinished[] __asm__("s_096345d0");
extern const char strError[] __asm__("s_09633ddc");
extern const char msgImportVersion[] __asm__("s_09634628");
extern const char msgImportLoadFailed[] __asm__("s_09634690");

extern const char msgExportUserData[] __asm__("s_09633a08");
extern const char fmtVersion[] __asm__("s_09633a2c");
extern const char keyVersion[] __asm__("s_09633a30");
extern const char msgExportRequest[] __asm__("s_09633a38");

class CAMUserDataExport {
public:
    void exportUserData() __asm__("FUN_087ebc10");
    int requestProfile(const CHBString &devCtrl, unsigned char profile, unsigned char entry) __asm__("FUN_087ebb04");
    void importUserData() __asm__("FUN_087ecf30");
    bool readProfileData(int index, CVMValue &data) __asm__("FUN_087ec92c");
    int requestSetProfileData(const CHBString &devCtrl, unsigned char profile, unsigned char entry,
                              const unsigned short *ids, const CVMValue &data, const int &a, const int &b) __asm__("FUN_087ebb4c");

    char m_base[44];
    CAMOwner *m_owner;
    unsigned short m_profile;
    CHBString m_name;
    UserDataFile m_file;
    int m_180;
    int m_184;
    CHBString m_devCtrl;
    short m_version;
    CAMProfileEntry *m_entries[3];
    CAMTimer *m_importTimer;
    CAMTimer *m_exportTimer;
    int m_timeout;
};

void CAMUserDataExport::exportUserData()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    trace.info(msgExportUserData);
    CHBString version(8u);
    version.format(fmtVersion, m_version);
    m_file.setUserData(CHBString(keyVersion), version);
    if (trace.isEnabled(64))
        trace.debug(msgExportRequest, m_devCtrl.c_str(), (unsigned char)m_profile, m_entries[0]->m_profile);
    requestProfile(m_devCtrl, (unsigned char)m_profile, m_entries[0]->m_profile);
    m_exportTimer->start(m_timeout, 1);
}

void CAMUserDataExport::importUserData()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    trace.info(msgImportUserData);
    if (m_file.load(m_name) == true) {
        CHBString version(strEmpty);
        version.format(fmtVersion, m_version);
        if (m_file.getUserDataValue(CHBString(keyVersion)) == version) {
            CVMValue data;
            for (int i = 0; i != 3; i++) {
                if (readProfileData(i, data) == true) {
                    if (trace.isEnabled(64))
                        trace.debug(msgImportRequest, m_devCtrl.c_str(), (unsigned char)m_profile, m_entries[i]->m_profile);
                    requestSetProfileData(m_devCtrl, (unsigned char)m_profile, m_entries[i]->m_profile,
                                          &m_entries[i]->m_ids, data, 1, 4);
                    m_importTimer->start(m_timeout, 1);
                    return;
                }
                trace.warning(msgImportPartial);
                m_184 = 0;
            }
            trace.info(msgImportFinished, strError);
            if (!m_owner)
                hbAssertFailed(159, udeFile);
            else
                m_owner->soundStub()->responseImportFile(m_profile, m_184);
        } else {
            trace.warning(msgImportVersion, m_file.getUserDataValue(CHBString(keyVersion)).c_str(), version.c_str());
            if (!m_owner)
                hbAssertFailed(172, udeFile);
            else
                m_owner->soundStub()->responseImportFile(m_profile, 0);
        }
    } else {
        trace.error(msgImportLoadFailed);
        if (!m_owner)
            hbAssertFailed(182, udeFile);
        else
            m_owner->soundStub()->responseImportFile(m_profile, 0);
    }
}
