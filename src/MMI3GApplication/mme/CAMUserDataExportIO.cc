/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueD1Ev=0x0807d524 _ZN12CAMShortListC1Ei=0x087ec7ac _ZN12CAMShortListD1Ev=0x087ec2a8 sscanf=0x0804b4d8 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

struct CHBVersion {
    unsigned short m_major;
    unsigned short m_minor;
    unsigned short major() const { return m_major; }
    unsigned short minor() const { return m_minor; }
    bool operator==(const CHBVersion &o) const __asm__("FUN_0836a704");
};

class CValueStream {
};

CValueStream &operator<<(CValueStream &s, const int &v) __asm__("FUN_0805e9f6");
CValueStream &operator<<(CValueStream &s, const short &v) __asm__("FUN_0810f3ba");

class CVMValue {
public:
    CVMValue();
    ~CVMValue();
    void clear() __asm__("FUN_0807a1cc");
    int readU32(unsigned &n) __asm__("FUN_0805e9d8");
    void readS16(short &v) __asm__("FUN_0810f39c");
    int m_0;
    CValueStream m_stream;
    char m_pad[11];
    int m_size;
    int m_20;
};

class CAMShortList {
public:
    explicit CAMShortList(int capacity);
    ~CAMShortList();
    void append(const short &v) __asm__("FUN_087ec910");
    short &at(int i) __asm__("FUN_087ec7dc");
    int m_count;
    int m_capacity;
    short *m_data;
    short m_default;
};

int sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804b4d8");
void udTruncate(CHBString &s, const CHBStringIterator &at) __asm__("FUN_08078750");
CHBStringIterator udFind(const CHBString &self, const CHBString &s, CHBStringIterator from) __asm__("FUN_087eba88");

class UserDataFile {
public:
    void setUserData(const CHBString &key, const CHBString &value) __asm__("FUN_087f2f18");
    int store(const CHBString &filename) __asm__("FUN_087f307c");
    bool load(const CHBString &filename) __asm__("FUN_087f3378");
    const CHBString &getUserDataValue(const CHBString &key) const __asm__("FUN_087f3308");
    char m_data[0x148];
};

class CAMTimer {
public:
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_12 != 0; }
    int m_0[3];
    int m_12;
};

struct CAMProfileEntry {
    unsigned char m_profile;
    unsigned char m_1;
    CHBVersion m_version;
    short m_6;
    unsigned m_count;
    CHBString m_key;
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
int strNotEq(const CHBString &a, const CHBString &b) __asm__("FUN_0813706c");
int udeSprintf(char *buf, const char *fmt, ...) __asm__("FUN_0804bf58");
CHBString &udeAppend(CHBString *s, const char *p) __asm__("FUN_08078aec");
extern const char udeFile[] __asm__("s_096339f0");
extern const char msgImportUserData[] __asm__("s_09634510");
extern const char strEmpty[] __asm__("s_09634534");
extern const char msgImportRequest[] __asm__("s_09634538");
extern const char msgImportPartial[] __asm__("s_0963458c");
extern const char msgImportFinished[] __asm__("s_096345d0");
extern const char strSuccess[] __asm__("s_09633dd4");
extern const char strError[] __asm__("s_09633ddc");
extern const char msgImportVersion[] __asm__("s_09634628");
extern const char msgImportLoadFailed[] __asm__("s_09634690");

extern const char msgExportUserData[] __asm__("s_09633a08");
extern const char fmtVersion[] __asm__("s_09633a2c");
extern const char keyVersion[] __asm__("s_09633a30");
extern const char msgExportRequest[] __asm__("s_09633a38");
extern const char msgGetResp[] __asm__("s_09633a88");
extern const char msgGetUnexpected[] __asm__("s_09633ad4");
extern const char msgDataU32[] __asm__("s_09633b40");
extern const char msgDataU16[] __asm__("s_09633b84");
extern const char fmtDec[] __asm__("s_09633bc8");
extern const char fmtSpaceDec[] __asm__("s_09633bcc");
extern const char msgVerMismatch[] __asm__("s_09633bd0");
extern const char msgExportFailed[] __asm__("s_09633c38");
extern const char msgSizeMismatch[] __asm__("s_09633ca4");
extern const char msgHBVerMismatch[] __asm__("s_09633d0c");
extern const char msgGetRequest[] __asm__("s_09633d74");
extern const char msgExportFinished[] __asm__("s_09633de4");
extern const char msgGetIgnored[] __asm__("s_09633e4c");
extern const char strTrue[] __asm__("s_09634250");
extern const char strFalse[] __asm__("s_09634258");
extern const char msgSetResp[] __asm__("s_09634260");
extern const char msgSetUnexpected[] __asm__("s_096342a4");
extern const char msgSetStoreFailed[] __asm__("s_09634310");
extern const char msgSetRequest[] __asm__("s_09634378");
extern const char msgSetPartial[] __asm__("s_096343dc");
extern const char msgSetFinished[] __asm__("s_09634434");
extern const char msgSetIgnored[] __asm__("s_0963449c");

static inline int udeMismatch(unsigned char a, unsigned char b, unsigned idx) { return a != b || idx == 3; }

class CAMUserDataExport {
public:
    void exportUserData() __asm__("FUN_087ebc10");
    int requestProfile(const CHBString &devCtrl, unsigned char profile, unsigned char entry) __asm__("FUN_087ebb04");
    void responseGetProfileDataOfProfile(const CHBString &role, unsigned char profileId, unsigned char setId,
                                         const CHBVersion &version, CVMValue &data) __asm__("FUN_087ebd28");
    void responseSetProfileDataOfProfile(const CHBString &role, unsigned char profileId, unsigned char setId,
                                         const int ok) __asm__("FUN_087ecc90");
    void importUserData() __asm__("FUN_087ecf30");
    bool readProfileData(int index, CVMValue &data) __asm__("FUN_087ec92c");
    int requestSetProfileData(const CHBString &devCtrl, unsigned char profile, unsigned char entry,
                              const CHBVersion *ids, const CVMValue &data, const int &a, const int &b) __asm__("FUN_087ebb4c");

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
                                          &m_entries[i]->m_version, data, 1, 4);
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

void CAMUserDataExport::responseGetProfileDataOfProfile(const CHBString &role, unsigned char profileId, unsigned char setId,
                                                        const CHBVersion &version, CVMValue &data)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    if (trace.isEnabled(64))
        trace.debug(msgGetResp, role.c_str(), profileId, setId, version.major(), version.minor());
    unsigned idx;
    for (idx = 0; idx < 3; idx++) {
        if (m_entries[idx]->m_profile == setId)
            break;
    }
    if (strNotEq(role, m_devCtrl) || udeMismatch(profileId, (unsigned char)m_profile, idx)) {
        do { trace.warning(msgGetUnexpected, role.c_str(), profileId, setId); } while (0);
        return;
    }
    if (m_exportTimer->isActive()) {
        m_exportTimer->stop();
        short v;
        CHBString buf(256u);
        char tmp[8];
        unsigned n;
        if (version == m_entries[idx]->m_version) {
            data.readU32(n);
            trace.info(msgDataU32, n);
            if (n == m_entries[idx]->m_count * 2 + 2) {
                data.readS16(v);
                trace.info(msgDataU16, v);
                if (v == m_version) {
                    buf.format(fmtDec, v);
                    for (unsigned i = 0; i < m_entries[idx]->m_count; i++) {
                        data.readS16(v);
                        trace.info(msgDataU16, v);
                        udeSprintf(tmp, fmtSpaceDec, v);
                        udeAppend(&buf, tmp);
                    }
                } else {
                    trace.warning(msgVerMismatch, m_version, v);
                    trace.error(msgExportFailed);
                    if (!m_owner)
                        hbAssertFailed(263, udeFile);
                    else
                        m_owner->soundStub()->responseCreateExportFile(m_profile, 0);
                    return;
                }
            } else {
                trace.warning(msgSizeMismatch, m_entries[idx]->m_count * 2 + 2, data.m_size - 4);
                trace.error(msgExportFailed);
                if (!m_owner)
                    hbAssertFailed(278, udeFile);
                else
                    m_owner->soundStub()->responseCreateExportFile(m_profile, 0);
                return;
            }
        } else {
            trace.warning(msgHBVerMismatch, m_entries[idx]->m_version.major(), m_entries[idx]->m_version.minor(),
                          version.major(), version.minor());
            trace.error(msgExportFailed);
            if (!m_owner)
                hbAssertFailed(293, udeFile);
            else
                m_owner->soundStub()->responseCreateExportFile(m_profile, 0);
            return;
        }
        m_file.setUserData(m_entries[idx]->m_key, buf);
        if (idx != 2) {
            if (trace.isEnabled(64))
                trace.debug(msgGetRequest, m_devCtrl.c_str(), (unsigned char)m_profile, m_entries[idx + 1]->m_profile);
            requestProfile(m_devCtrl, (unsigned char)m_profile, m_entries[idx + 1]->m_profile);
            m_exportTimer->start(m_timeout, 1);
        } else {
            m_180 = m_file.store(m_name);
            trace.info(msgExportFinished, m_180 ? strSuccess : strError);
            if (!m_owner)
                hbAssertFailed(322, udeFile);
            else
                m_owner->soundStub()->responseCreateExportFile(m_profile, m_180);
        }
    } else
        trace.error(msgGetIgnored);
}

void CAMUserDataExport::responseSetProfileDataOfProfile(const CHBString &role, unsigned char profileId, unsigned char setId,
                                                        const int ok)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    if (trace.isEnabled(64))
        trace.debug(msgSetResp, role.c_str(), profileId, setId, ok ? strTrue : strFalse);
    unsigned idx;
    for (idx = 0; idx < 3; idx++) {
        if (m_entries[idx]->m_profile == setId)
            break;
    }
    if (strNotEq(role, m_devCtrl) || udeMismatch(profileId, (unsigned char)m_profile, idx)) {
        do { trace.warning(msgSetUnexpected, role.c_str(), profileId, setId); } while (0);
        return;
    }
    if (m_importTimer->isActive()) {
        m_importTimer->stop();
        if (!ok) {
            trace.warning(msgSetStoreFailed, setId);
            m_184 = ok;
        }
        CVMValue data;
        for (int i = idx + 1; i != 3; i++) {
            if (readProfileData(i, data) == true) {
                if (trace.isEnabled(64))
                    trace.debug(msgSetRequest, m_devCtrl.c_str(), (unsigned char)m_profile, m_entries[i]->m_profile);
                requestSetProfileData(m_devCtrl, (unsigned char)m_profile, m_entries[i]->m_profile,
                                      &m_entries[i]->m_version, data, 1, 4);
                m_importTimer->start(m_timeout, 1);
                return;
            }
            trace.warning(msgSetPartial);
            m_184 = 0;
        }
        trace.info(msgSetFinished, m_184 ? strSuccess : strError);
        if (!m_owner)
            hbAssertFailed(408, udeFile);
        else
            m_owner->soundStub()->responseImportFile(m_profile, m_184);
    } else
        trace.error(msgSetIgnored);
}

extern const char msgWriteDataSet[] __asm__("s_09634070");
extern const char msgValueList[] __asm__("s_096340a0");
extern const char strNull[] __asm__("s_096340d8");
extern const char strSpace[] __asm__("s_096340e0");
extern const char msgStreamInt[] __asm__("s_096340e4");
extern const char msgStreamShort[] __asm__("s_09634124");
extern const char msgVersionMismatch[] __asm__("s_09634164");
extern const char msgSetTooBig[] __asm__("s_096341c4");
extern const char msgKeyNotFound[] __asm__("s_09634218");

bool CAMUserDataExport::readProfileData(int index, CVMValue &data)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    trace.info(msgWriteDataSet, index);
    CAMShortList list((int)m_entries[index]->m_count + 1);
    short value;
    CHBString valueList(256u);
    CHBStringIterator it;
    valueList = m_file.getUserDataValue(m_entries[index]->m_key);
    if (trace.isEnabled(64))
        trace.debug(msgValueList, valueList.c_str());
    if (valueList != CHBString(strNull)) {
        int i = 0;
        it = udFind(valueList, CHBString(strSpace), valueList.end());
        while (it != valueList.end()) {
            sscanf(valueList.mid(it).c_str(), fmtDec, &value);
            i++;
            list.append(value);
            udTruncate(valueList, it);
            it = udFind(valueList, CHBString(strSpace), valueList.end());
            if (i >= (int)m_entries[index]->m_count + 1) {
                trace.warning(msgSetTooBig, (int)m_entries[index]->m_count + 1);
                return false;
            }
        }
        sscanf(valueList.c_str(), fmtDec, &value);
        list.append(value);
        int a = m_version;
        int b = list.at(list.m_count - 1);
        if (a == b) {
            data.clear();
            CValueStream &s = data.m_stream;
            s << list.m_count * 2;
            if (trace.isEnabled(64))
                trace.debug(msgStreamInt, list.m_count * 2);
            for (i = list.m_count; i > 0; i--) {
                s << list.at(i - 1);
                trace.info(msgStreamShort, list.at(i - 1));
            }
            return true;
        }
        short &got = list.at(0);
        trace.warning(msgVersionMismatch, m_version, got);
    } else
        trace.warning(msgKeyNotFound);
    return false;
}
