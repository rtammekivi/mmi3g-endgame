/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CIODeviceC1Ev=0x0807ff34 _ZN9CIODeviceD1Ev=0x0807ff4c _ZN12CDTCPKeyListC1Ev=0x0835cd10 _ZN12CDTCPKeyListD1Ev=0x0835cd58 */
#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CMostProperty.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" char *strcpy(char *to, const char *from);

extern const CHBTraceInfo dumpTrace __asm__("d_09d089b0");
extern const CHBTraceInfo adjustDataTrace __asm__("d_09d089d4");
extern const char keyLength[] __asm__("s_09719e90");
extern const char hexByte[] __asm__("s_09719eb4");
extern const char textLine[] __asm__("d_09719ebc");
extern const char emptyLine[] __asm__("d_09719ec0");
extern const char managerPath[] __asm__("s_09719ec4");
extern const char adjustDataPath[] __asm__("s_09719ed4");
extern const char readKey[] __asm__("s_09719ee4");
extern const char readSeed[] __asm__("s_09719ef8");
extern const char readSrm[] __asm__("s_09719f0c");
extern const char staticKeyLength[] __asm__("s_09719f20");
extern const char dataOpenFailed[] __asm__("s_09719f3c");
extern const char alreadyCopied[] __asm__("s_09719f78");
extern const char getFileFailed[] __asm__("s_09719fb4");
extern const char managerOpenFailed[] __asm__("s_09719fe4");

class CDTCPKeyList {
public:
    CDTCPKeyList();
    ~CDTCPKeyList();
    void append(const char &value) __asm__("FUN_0832bf24");

private:
    int m_0[4];
};

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *path, int mode) __asm__("FUN_0807ff70");
    int read(void *data, int size, int timeout) __asm__("FUN_0808008c");
    int devctl(unsigned command, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    int close() __asm__("FUN_0808001c");
    int error() __asm__("FUN_08082e10");

private:
    int m_0[3];
};

CMostStream &operator<<(CMostStream &stream, const char &value) __asm__("FUN_080ee4d2");

struct CAdjustGetFile {
    char path[128];
    int copyOnce;
    int reserved;
    int result;
};

struct CAdjustData {
    char m_0[24];
    char staticKey[148];
    char seed[20];
    char srm[1024];
    char persistence[2304];
};

class CDTCPAdjustData {
public:
    void dumpKey() __asm__("FUN_089b9cc0");
    int readAdjustData() __asm__("FUN_089b9e2c");

private:
    int isInitialised() __asm__("FUN_089b9c64");
    void prepare() __asm__("FUN_089b9c38");

    char m_0[128];
    CMostPayload m_key;
    CMostPayload m_seed;
    CMostPayload m_srm;
    int m_available;
};

void CDTCPAdjustData::dumpKey()
{
    CHBTrace trace(&dumpTrace);
    int column = 0;
    CHBString line;
    char text[20];
    const unsigned char *key = m_key.data();
    if (trace.isEnabled(64))
        trace.debug(keyLength, m_key.size());
    for (unsigned i = 0; i < m_key.size(); i++) {
        sprintf(text, hexByte, key[i]);
        line += text;
        if (column > 14) {
            column = 0;
            if (trace.isEnabled(64))
                trace.debug(textLine, line.c_str());
            line = emptyLine;
        } else
            column++;
    }
    if (line.length()) {
        if (trace.isEnabled(64))
            trace.debug(textLine, line.c_str());
    }
}

int CDTCPAdjustData::readAdjustData()
{
    int result = 0;
    CHBTrace trace(&adjustDataTrace);
    CIODevice manager;
    if (manager.open(managerPath, 3)) {
        CAdjustGetFile request;
        strcpy(request.path, adjustDataPath);
        request.copyOnce = 1;
        request.reserved = 0;
        request.result = 2;
        if (isInitialised() == 1)
            request.copyOnce = 0;
        else
            request.copyOnce = 1;
        manager.devctl(0xc08c0501, &request, sizeof(request), 0, -1);
        switch (request.result) {
        case 0: {
            CIODevice file;
            CAdjustData data;
            CDTCPKeyList unused;
            CDTCPKeyList persistence;
            prepare();
            if (file.open(adjustDataPath, 1)) {
                m_key.clear();
                m_seed.clear();
                m_srm.clear();
                file.read(&data, sizeof(data), -1);
                for (unsigned i = 0; i < sizeof(data.staticKey); i++)
                    m_key << data.staticKey[i];
                if (trace.isEnabled(64))
                    trace.debug(readKey, m_key.size());
                for (unsigned i = 0; i < sizeof(data.seed) + sizeof(data.srm); i++) {
                    if (i < sizeof(data.seed))
                        m_seed << data.seed[i];
                    else
                        m_srm << data.seed[i];
                }
                if (trace.isEnabled(64))
                    trace.debug(readSeed, m_seed.size());
                if (trace.isEnabled(64))
                    trace.debug(readSrm, m_srm.size());
                for (unsigned i = 0; i < 2048; i++)
                    persistence.append(char(data.persistence[i]));
                if (trace.isEnabled(8)) {
                    if (trace.isEnabled(64))
                        trace.debug(staticKeyLength, sizeof(data.staticKey));
                    dumpKey();
                }
                file.close();
                m_available = 1;
                result = 1;
            } else {
                if (trace.isEnabled(64))
                    trace.debug(dataOpenFailed, file.error());
            }
            break;
        }
        case 1:
            trace.info(alreadyCopied);
            break;
        default:
            trace.info(getFileFailed, request.result);
            break;
        }
        manager.close();
    } else {
        if (trace.isEnabled(64))
            trace.debug(managerOpenFailed, manager.error());
    }
    return result;
}
