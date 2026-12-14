/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 fwrite=0x0804c5e8 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

struct FILE;
extern "C" {
unsigned fread(void *buf, unsigned size, unsigned n, FILE *f) __asm__("FUN_0804b5d4");
long ftell(FILE *f) __asm__("FUN_0804b8ac");
int fseek(FILE *f, long off, int whence) __asm__("FUN_0804ab8c");
FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
int fclose(FILE *f) __asm__("FUN_0804b98c");
unsigned fwrite(const void *buf, unsigned size, unsigned n, FILE *f);
}

extern const char msgReadLine[] __asm__("s_09637eb8");
extern const char msgSetUserData[] __asm__("s_09637fcc");
extern const char udLf[] __asm__("d_09638028");
extern const char udCr[] __asm__("s_0963802c");
extern const char udfFile[] __asm__("s_09637f40");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char msgStore[] __asm__("s_09638030");
extern const char msgStoreCreated[] __asm__("s_09638078");
extern const char msgStoreWriteError[] __asm__("s_096380b8");
extern const char msgStoreBomError[] __asm__("s_096380ec");
extern const char msgStoreCloseError[] __asm__("s_09638124");
extern const char msgStoreCreateError[] __asm__("s_09638154");
extern const char fmtHash[] __asm__("s_09638070");
extern const char modeWrite[] __asm__("s_09638074");
extern const char fmtLine[] __asm__("s_096380a8");
extern const char udEscLf[] __asm__("s_096380b0");
extern const char udEscCr[] __asm__("s_096380b4");
extern const unsigned char udBom[] __asm__("d_096380a4");
CHBString &hbReplaceAll(CHBString &s, const CHBString &from, const CHBString &to) __asm__("FUN_08078e7c");
extern const char msgLoad[] __asm__("s_096381c4");
extern const char modeRead[] __asm__("d_09638200");
extern const char msgLoadOpened[] __asm__("s_09638204");
extern const char msgLoadNoBom[] __asm__("s_09638230");
extern const char msgLoadBomError[] __asm__("s_09638258");
extern const char msgLoadKeyValue[] __asm__("s_09638284");
extern const char msgLoadCloseError[] __asm__("s_096382ac");
extern const char msgLoadOpenError[] __asm__("s_096382d8");
extern const char msgLoadHashError[] __asm__("s_09638304");
CHBString hbLeft(const CHBString &s, const CHBStringIterator &to) __asm__("FUN_080792ec");
CHBStringIterator hbAdvance(const CHBStringIterator &it, int n) __asm__("FUN_083be230");
extern const char msgCalcHash[] __asm__("s_09637ef4");
extern const char msgCalcHashResult[] __asm__("s_09637f18");

struct CUdNode;
class CUdFileMap {
public:
    CUdNode *first() const __asm__("FUN_08c7c3fc");
    CUdNode *next(CUdNode *n) const __asm__("FUN_08c7c3a0");
    const CHBString &key(CUdNode *n) const __asm__("FUN_087f2b24");
    const CHBString &value(CUdNode *n) const __asm__("FUN_087f2b0c");
    CHBString &ref(const CHBString &key) __asm__("FUN_087f2eb4");
    char m_data[48];
};

inline unsigned udHash(const CHBString &s)
{
    const char *p = s.c_str();
    unsigned h = 5381;
    while (*p) {
        h = (h << 5) + h ^ *p;
        p++;
    }
    return h;
}

class UserDataFile {
public:
    bool readLine(CHBString &line, FILE *f) __asm__("FUN_087f29c4");
    unsigned calculateFileHash() __asm__("FUN_087f2b3c");
    void setUserData(const CHBString &key, const CHBString &value) __asm__("FUN_087f2f18");
    bool store(const CHBString &filename) __asm__("FUN_087f307c");
    bool load(const CHBString &filename) __asm__("FUN_087f3378");
    const CHBString &getUserDataValue(const CHBString &key) const __asm__("FUN_087f3308");

    void *m_vptr;
    CHBString m_4;
    CHBString m_8;
    CUdFileMap m_map;
    CHBString m_60;
    CHBString m_64;
    char m_buf[256];
    char m_ch[2];
};

bool UserDataFile::readLine(CHBString &line, FILE *f)
{
    unsigned n = 0;
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    trace.info(msgReadLine);
    long pos = ftell(f);
    m_ch[0] = 0;
    m_ch[1] = 0;
    line.truncate(0);
    char *buf = m_buf;
    n = fread(buf, 1, 256, f);
    while (n != 0) {
        for (unsigned i = 0; i < n; i++) {
            if (m_buf[i] == 13)
                continue;
            if (m_buf[i] == 10) {
                fseek(f, pos + i + 1, 0);
                return true;
            }
            m_ch[0] = m_buf[i];
            line += m_ch;
        }
        n = fread(buf, 1, 256, f);
    }
    if (line.length() != 0)
        return true;
    return false;
}

unsigned UserDataFile::calculateFileHash()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    trace.info(msgCalcHash);
    CHBString data(256u);
    for (CUdNode *n = m_map.first(); n != 0; n = m_map.next(n)) {
        if (m_map.key(n) != m_8) {
            data += m_map.key(n);
            data += m_map.value(n);
        }
    }
    unsigned hash = udHash(data);
    trace.info(msgCalcHashResult, hash);
    return hash;
}

void UserDataFile::setUserData(const CHBString &key, const CHBString &value)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    if (trace.isEnabled(64))
        trace.debug(msgSetUserData, key.c_str(), value.c_str());
    if (key.length() != 0 && value.length() != 0) {
        int ok = key.find(CHBString(udLf)) == key.end() && key.find(CHBString(udCr)) == key.end()
                ? 1 : (hbAssertFailed(196, udfFile), 0);
        if (ok)
            m_map.ref(key) = value;
    }
}

bool UserDataFile::store(const CHBString &filename)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    if (trace.isEnabled(64))
        trace.debug(msgStore, filename.c_str());
    bool ok = true;
    m_64.format(fmtHash, calculateFileHash());
    setUserData(m_8, m_64);
    FILE *f = fopen(filename.c_str(), modeWrite);
    if (f) {
        trace.info(msgStoreCreated);
        if (fwrite(udBom, 1, 3, f) == 3) {
            for (CUdNode *n = m_map.first(); n != 0; n = m_map.next(n)) {
                m_60.format(fmtLine, m_map.key(n).c_str(), m_4.c_str(), m_map.value(n).c_str());
                m_64 = hbReplaceAll(m_60, CHBString(udLf), CHBString(udEscLf));
                m_60 = hbReplaceAll(m_64, CHBString(udCr), CHBString(udEscCr));
                m_60 += udLf;
                unsigned size = m_60.size();
                if (fwrite(m_60.c_str(), 1, size, f) != size) {
                    trace.error(msgStoreWriteError);
                    ok = false;
                    break;
                }
            }
        } else {
            trace.error(msgStoreBomError);
            ok = false;
        }
        if (fclose(f) != 0)
            trace.warning(msgStoreCloseError);
    } else {
        trace.error(msgStoreCreateError);
        ok = false;
    }
    return ok;
}

bool UserDataFile::load(const CHBString &filename)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    if (trace.isEnabled(64))
        trace.debug(msgLoad, filename.c_str());
    bool ok = true;
    FILE *f = fopen(filename.c_str(), modeRead);
    if (f) {
        trace.info(msgLoadOpened);
        char bom[3] = { 0, 0, 0 };
        if (fread(bom, 1, 3, f) == 3) {
            if (bom[0] != '\xef' || bom[1] != '\xbb' || bom[2] != '\xbf') {
                trace.warning(msgLoadNoBom);
                ok = false;
            }
        } else {
            trace.warning(msgLoadBomError);
            ok = false;
        }
        if (ok) {
            CHBStringIterator it;
            CHBString key;
            CHBString value;
            while (readLine(m_60, f) == true) {
                it = m_60.find(m_4);
                key = hbLeft(m_60, it);
                value = m_60.mid(hbAdvance(it, 3));
                if (key.length() != 0 && value.length() != 0) {
                    m_64 = hbReplaceAll(value, CHBString(udEscLf), CHBString(udLf));
                    value = hbReplaceAll(m_64, CHBString(udEscCr), CHBString(udCr));
                    m_map.ref(key) = value;
                    if (trace.isEnabled(64))
                        trace.debug(msgLoadKeyValue, key.c_str(), value.c_str());
                }
            }
        }
        if (fclose(f) != 0)
            trace.warning(msgLoadCloseError);
    } else {
        trace.error(msgLoadOpenError);
        ok = false;
    }
    m_64.format(fmtHash, calculateFileHash());
    if (getUserDataValue(m_8) != m_64) {
        trace.error(msgLoadHashError);
        ok = false;
    }
    return ok;
}
