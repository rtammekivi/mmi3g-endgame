/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 memcpy=0x08049910 strlen=0x0804cc08 strncpy=0x0804b1ac strstr=0x0804ae2c */
#include "CEngineeringAccessPresCtrlVersionInfos.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04dd4");
extern const char sRequestReadStringKey[] __asm__("s_096e5778");
extern const char sU996a[] __asm__("s_096e5a68");
extern const char sRt[] __asm__("s_096e58cc");
extern const char sCannotOpenFile[] __asm__("s_096e58d0");
extern const char sXxxxx[] __asm__("s_096e58e8");
extern const char sNextLine[] __asm__("s_096e58f0");
extern const char sVersionEquals[] __asm__("s_096e6660");
extern const char sStringCannotBeFound[] __asm__("s_096e5950");
extern const char sSizeofStringToFind[] __asm__("s_096e5900");
extern const char sStrPtr[] __asm__("s_096e5934");
extern const char sTheVersion[] __asm__("s_096e5940");
extern const char sGsmVersion[] __asm__("s_096e5af0");
extern const char sCreateCSGVersionInfoClientProxy[] __asm__("s_096e53e0");
extern const char sNadPhone[] __asm__("s_096e5404");
extern const char sCpp[] __asm__("s_096e5260");
extern const char sImageVersions[] __asm__("s_096e5b00");
extern const char sCreateCDiagnoseSpeechProxy[] __asm__("s_096e5380");
extern const char sSssDiagnose[] __asm__("s_096e539c");
extern const char sSdsDialogVersion[] __asm__("s_096e5a70");
extern const char sGetValidData[] __asm__("s_096e5a8c");
extern const char sCouldNotGetValidData[] __asm__("s_096e5abc");
extern const char sCantOpenSource[] __asm__("s_096e597c");
extern const char sCantOpenSourceValue[] __asm__("s_096e5990");
extern const char sBufferLineLength[] __asm__("s_096e59a4");
extern const char sIgnore[] __asm__("s_096e59f4");
extern const char sCharacter[] __asm__("s_096e5a00");
extern const char sVersionLength[] __asm__("s_096e5a10");
extern const char sChar[] __asm__("s_096e5a44");
extern const char sVersion[] __asm__("s_096e5a48");
extern const char sDbVersion[] __asm__("s_096e5a58");
extern const char sCreateCSPSwdlDevCtrlProxy[] __asm__("s_096e5410");
extern const char sSoftwareDownloadPresCtrl[] __asm__("s_096e542c");
extern const char sVersionSel[] __asm__("s_096e57bc");
extern const char sVersionRd[] __asm__("s_096e57d4");
extern const char sVersYearNotOk[] __asm__("s_096e57ec");
extern const char sDataNotAvailable[] __asm__("s_096e57fc");
extern const char sVersWeekNotOk[] __asm__("s_096e5810");
extern const char sVersDayNotOk[] __asm__("s_096e5820");
extern const char sVersDayWeekYear[] __asm__("s_096e5830");
extern const char sVersDigits[] __asm__("s_096e5858");
extern const char sDayCode[] __asm__("s_096e58b4");
extern const char sRequestReadStringInvalidKey[] __asm__("s_096e5b10");

extern const char *muVersionFile __asm__("d_09a50410");
extern CHBString dbVersionFile __asm__("d_09d04dec");

extern "C" void *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(void *file) __asm__("FUN_0804b98c");
extern "C" int feof(void *file) __asm__("FUN_08049be8");
extern "C" char *fgets(char *buffer, int size, void *file) __asm__("FUN_080497a4");
extern "C" char *strstr(const char *text, const char *part) __asm__("FUN_0804ae2c");
extern "C" char *strncpy(char *to, const char *from, unsigned size) __asm__("FUN_0804b1ac");
extern "C" unsigned strlen(const char *text) __asm__("FUN_0804cc08");
extern "C" void *memcpy(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
extern "C" int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
extern "C" int close(int fd) __asm__("FUN_0804d12c");
extern "C" int devctl(int fd, int command, void *data, unsigned size, int *info) __asm__("FUN_0804acdc");

int readVersionRegister(int fd, unsigned *value) __asm__("FUN_0894f994");

void CEngineeringAccessPresCtrlVersionInfos::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    CHBString result;
    m_60 = 0;
    switch (key) {
    case 2: {
        CHBString dayCode;
        unsigned versDay = 0;
        unsigned versWeek = 0;
        unsigned versYear = 0;
        int select = open(sVersionSel, 1);
        if (select != -1) {
            int index = 8;
            if (devctl(select, 0x80040502, &index, 4, 0) == 0) {
                int read = open(sVersionRd, 0);
                if (read != -1) {
                    if (readVersionRegister(read, &versYear) != 0) {
                        trace.info(sVersYearNotOk);
                        close(read);
                        CHBString notAvailable(sDataNotAvailable);
                        m_listener->responseReadString(1, key, notAvailable, 2);
                        return;
                    }
                    close(read);
                }
            }
            close(select);
        }
        select = open(sVersionSel, 1);
        if (select != -1) {
            int index = 9;
            if (devctl(select, 0x80040502, &index, 4, 0) == 0) {
                int read = open(sVersionRd, 0);
                if (read != -1) {
                    if (readVersionRegister(read, &versWeek) != 0) {
                        trace.info(sVersWeekNotOk);
                        close(read);
                        CHBString notAvailable(sDataNotAvailable);
                        m_listener->responseReadString(1, key, notAvailable, 2);
                        return;
                    }
                    close(read);
                }
            }
            close(select);
        }
        select = open(sVersionSel, 1);
        if (select != -1) {
            int index = 10;
            if (devctl(select, 0x80040502, &index, 4, 0) == 0) {
                int read = open(sVersionRd, 0);
                if (read != -1) {
                    if (readVersionRegister(read, &versDay) != 0) {
                        trace.info(sVersDayNotOk);
                        close(read);
                        CHBString notAvailable(sDataNotAvailable);
                        m_listener->responseReadString(1, key, notAvailable, 2);
                        return;
                    }
                    close(read);
                }
            }
            close(select);
        }
        trace.info(sVersDayWeekYear, versDay, versWeek, versYear);
        unsigned versDay10 = (versDay & 0xf0) >> 4;
        unsigned versDay1 = versDay & 15;
        unsigned versWeek10 = (versWeek & 0xf0) >> 4;
        unsigned versWeek1 = versWeek & 15;
        unsigned versYear10 = (versYear & 0xf0) >> 4;
        unsigned versYear1 = versYear & 15;
        trace.info(sVersDigits, versDay10, versDay1, versWeek10, versWeek1, versYear10, versYear1);
        dayCode.format(sDayCode, versYear10, versYear1, versWeek10, versWeek1, versDay10, versDay1);
        m_listener->responseReadString(1, key, dayCode, 0);
        break;
    }
    case 0x100d: {
        char line[256];
        int found = 0;
        char *position = 0;
        void *file = fopen(muVersionFile, sRt);
        if (file == 0) {
            trace.info(sCannotOpenFile, muVersionFile);
            CHBString unknown(sXxxxx);
            m_listener->responseReadString(1, key, unknown, 0);
            return;
        }
        while (!feof(file)) {
            if (fgets(line, 256, file) != 0) {
                trace.info(sNextLine, line);
                position = strstr(line, sVersionEquals);
                if (position != 0 && position == line) {
                    found = 1;
                    break;
                }
            }
        }
        fclose(file);
        if (found) {
            char version[8];
            if (trace.isEnabled(64))
                trace.debug(sSizeofStringToFind, 11, position);
            position += 10;
            trace.info(sStrPtr, position);
            strncpy(version, position, 5);
            version[5] = 0;
            trace.info(sTheVersion, version);
            m_listener->responseReadString(1, key, CHBString(version), 0);
        } else {
            trace.info(sStringCannotBeFound, sVersionEquals, muVersionFile);
            CHBString unknown(sXxxxx);
            m_listener->responseReadString(1, key, unknown, 0);
        }
        file = 0;
        break;
    }
    case 0x1005: {
        char buffer[256];
        void *file = fopen(dbVersionFile.c_str(), sRt);
        if (file == 0) {
            if (trace.isEnabled(64))
                trace.debug(sCantOpenSource, dbVersionFile.c_str());
            CHBString cantOpen(sCantOpenSourceValue);
            m_listener->responseReadString(1, key, cantOpen, 4);
            return;
        }
        fgets(buffer, 256, file);
        int versionLength = 0;
        fclose(file);
        int lineLength = strlen(buffer);
        int start = lineLength - 1;
        trace.info(sBufferLineLength, buffer, lineLength, versionLength, start, buffer[start]);
        while (buffer[start] < ' ') {
            start--;
            trace.info(sIgnore);
        }
        trace.info(sCharacter, buffer[start]);
        while (((buffer[start] >= '0' && buffer[start] <= '9') || buffer[start] == '.') != 0) {
            start--;
            versionLength++;
            trace.info(sVersionLength, versionLength, start, buffer[start]);
        }
        for (short i = start + 1; i < start + versionLength + 1; i++)
            trace.info(sChar, buffer[i]);
        char version[256];
        const char *first = &buffer[start];
        memcpy(version, first + 1, versionLength);
        version[versionLength] = 0;
        trace.info(sVersion, version);
        CHBString dbVersion(version);
        if (trace.isEnabled(64))
            trace.debug(sDbVersion, dbVersion.c_str());
        m_listener->responseReadString(1, key, dbVersion, 0);
        break;
    }
    case 0x1006:
        if (mSPSwdlDevCtrlProxyPtr == 0) {
            trace.info(sCreateCSPSwdlDevCtrlProxy);
            mSPSwdlDevCtrlProxyPtr = CSPSwdlDevCtrlProxy::createProxy(sSoftwareDownloadPresCtrl);
            if (mSPSwdlDevCtrlProxyPtr == 0)
                hbAssertFailed(836, sCpp);
        }
        mSPSwdlDevCtrlProxyPtr->requestNotification(0x80000007, this);
        mSPSwdlDevCtrlProxyPtr->requestVersion(this);
        break;
    case 0x1007:
        m_listener->responseReadString(1, key, CHBString(sU996a), 0);
        break;
    case 0x100c:
        if (mDiagnoseSpeechProxyPtr == 0) {
            trace.info(sCreateCDiagnoseSpeechProxy);
            mDiagnoseSpeechProxyPtr = CDiagnoseSpeechProxy::createProxy(sSssDiagnose);
            if (mDiagnoseSpeechProxyPtr == 0)
                hbAssertFailed(855, sCpp);
            mDiagnoseSpeechProxyPtr->requestNotification(0xc0000004, this);
        }
        result = mDiagnoseSpeechProxyPtr->getDialogVersion(m_60);
        if (trace.isEnabled(64))
            trace.debug(sSdsDialogVersion, result.c_str());
        if (m_60 == 2) {
            if (trace.isEnabled(64))
                trace.debug(sGetValidData, result.c_str());
            m_listener->responseReadString(1, key, result, 0);
        } else {
            trace.info(sCouldNotGetValidData);
            mDiagnoseSpeechProxyPtr->requestNotification(0xc0000004, this);
        }
        break;
    case 0x100f:
        trace.info(sGsmVersion);
        if (mSGVersionInfoClientProxyPtr == 0) {
            trace.info(sCreateCSGVersionInfoClientProxy);
            mSGVersionInfoClientProxyPtr = CSGVersionInfoClientProxy::createProxy(sNadPhone);
            if (mSGVersionInfoClientProxyPtr == 0)
                hbAssertFailed(880, sCpp);
        }
        mSGVersionInfoClientProxyPtr->requestNotification(0x80000000, this);
        mSGVersionInfoClientProxyPtr->requestVersions(this);
        break;
    case 0x1011:
        trace.info(sImageVersions);
        mSPSwdlDevCtrlProxyPtr->requestDeviceVersions(this, 1);
        break;
    default:
        trace.info(sRequestReadStringInvalidKey);
        m_listener->responseReadString(1, key, result, 2);
        break;
    }
}
