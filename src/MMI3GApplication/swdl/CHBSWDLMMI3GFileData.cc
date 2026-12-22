/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CHBSWDLMMI3GFileData=0x09947ac4 _ZN17CHBSWDLDataObjectC2Ev=0x08f9e9b8 _ZN17CHBSWDLDataObjectD2Ev=0x08f9e9d0 _ZN20CHBSWDLMMI3GFileDataC1ERK9CHBStringS2_S2_S2_iS2_=0x08f9d02c _ZN20CHBSWDLMMI3GFileDataD0Ev=0x08f9d6f0 _ZN20CHBSWDLMMI3GFileDataD1Ev=0x08f9d778 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBSWDLDebugLog.h"
#include "CHBSWDLMMI3GFileData.h"
#include "CHBTrace.h"

struct stat {
    long long st_ino;
    int st_size;
    int m_12[15];
};

FILE *hbFopen(const char *path, const char *mode) __asm__("FUN_086e7b80");
unsigned hbFread(void *buffer, unsigned size, unsigned count, FILE *file) __asm__("FUN_086e7cb4");
int hbFileno(FILE *file) __asm__("FUN_086e7fc8");
int hbFstat(int fd, struct stat *status) __asm__("FUN_086e80f8");

extern const CHBTraceInfo traceOpenSource __asm__("d_09d776cc");
extern const CHBTraceInfo traceReadData __asm__("d_09d77750");
extern const CHBTraceInfo traceDestructor __asm__("d_09d7775c");
extern const CHBTraceInfo traceConstructor __asm__("d_09d77768");
extern const char separator[] __asm__("s_09947b08");
extern const char modeRead[] __asm__("s_09947b0c");
extern const char msgLengthLine[] __asm__("s_09947b10");
extern const char msgLength[] __asm__("s_09947b40");
extern const char msgLengthZero[] __asm__("s_09947b70");
extern const char msgOpenFailed[] __asm__("s_09947bb0");
extern const char msgOpenFailedLine[] __asm__("s_09947be0");
extern const char msgReadFrom[] __asm__("s_09947c3c");
extern const char msgOpenBeforeRead[] __asm__("s_09947c78");
extern const char msgBytesRead[] __asm__("s_09947cbc");
extern const char msgBytesRequested[] __asm__("s_09947d00");
extern const char msgBytesTotal[] __asm__("s_09947d30");
extern const char msgNoSource[] __asm__("s_09947d78");

CHBSWDLMMI3GFileData::CHBSWDLMMI3GFileData(const CHBString &root, const CHBString &directory, const CHBString &subdirectory,
    const CHBString &fileName, int id, const CHBString &version)
    : m_source(0)
    , m_id(id)
    , m_version(version)
{
    CHBTrace trace(&traceConstructor);
    m_4 = 0;
    m_length = 0;
    m_root = root;
    m_directory = directory;
    m_subdirectory = subdirectory;
    m_fileName = fileName;
    int absolute = root == CHBString(separator) && directory.length() && directory.at(0) == '/';
    if (absolute) {
        m_path = directory;
        m_path.append(subdirectory);
        m_path.append(fileName);
    } else {
        m_path = root;
        m_path.append(directory);
        m_path.append(subdirectory);
        m_path.append(fileName);
    }
}

CHBSWDLMMI3GFileData::~CHBSWDLMMI3GFileData()
{
    CHBTrace trace(&traceDestructor);
    closeSource();
}

int CHBSWDLMMI3GFileData::openSource()
{
    CHBTrace trace(&traceOpenSource);
    int result = 0;
    m_position = 0;
    m_length = 0;
    m_source = hbFopen(path().c_str(), modeRead);
    if (m_source) {
        struct stat status;
        if (hbFstat(hbFileno(m_source), &status) == 0) {
            if (status.st_size > 0) {
                m_length = status.st_size;
                result = 1;
                hbPrintf(msgLengthLine, m_fileName.c_str(), m_length);
                trace.info(msgLength, m_fileName.c_str(), m_length);
                swdlDebugLog(msgLength, m_fileName.c_str(), m_length);
            } else {
                trace.info(msgLengthZero);
                swdlDebugLog(msgLengthZero);
            }
        }
    } else {
        trace.info(msgOpenFailed, path().c_str());
        swdlDebugLog(msgOpenFailed, path().c_str());
        hbPrintf(msgOpenFailedLine, path().c_str());
    }
    return result;
}

int CHBSWDLMMI3GFileData::readData(char *buffer, unsigned size)
{
    CHBTrace trace(&traceReadData);
    int count = 0;
    trace.info(msgReadFrom, m_fileName.c_str());
    if (!m_source) {
        openSource();
        trace.info(msgOpenBeforeRead);
    }
    if (m_source) {
        count = hbFread(buffer, 1, size, m_source);
        trace.info(msgBytesRead, count);
        trace.info(msgBytesRequested, size);
        m_position += count;
        trace.info(msgBytesTotal, m_position);
    } else {
        trace.info(msgNoSource);
    }
    return count;
}
