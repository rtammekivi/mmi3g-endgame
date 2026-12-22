/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 fopen=0x0804b778 fclose=0x0804b98c feof=0x08049be8 fgets=0x080497a4 strstr=0x0804ae2c */
#include "CEngineeringAccess.h"

struct FILE;
extern "C" FILE *fopen(const char *path, const char *mode);
extern "C" int fclose(FILE *file);
extern "C" int feof(FILE *file);
extern "C" char *fgets(char *line, int size, FILE *file);
extern "C" char *strstr(const char *text, const char *part);

extern const CHBTraceInfo tiMmeReadString __asm__("d_09d045d0");
extern const char sReadString[] __asm__("s_096d62d0");
extern const char sTemperatureStatus[] __asm__("s_096d630c");
extern const char sDriveFirmware[] __asm__("s_096d6330");
extern const char sDriveFirmwareText[] __asm__("s_096d6348");
extern const char sNoVersion[] __asm__("s_096d6368");
extern const char sGracenoteFile[] __asm__("s_096d60f4");
extern const char sReadText[] __asm__("s_096d6114");
extern const char sFileOpen[] __asm__("s_096d6370");
extern const char sVersionTag[] __asm__("s_096d6388");
extern const char sPadding[] __asm__("s_096d63a0");
extern const char sGracenoteVersion[] __asm__("s_096d63a4");
extern const char sNoDatabase[] __asm__("s_096d63c0");
extern const char sPartNumberTag[] __asm__("s_096d63e0");
extern const char sGracenotePartNumber[] __asm__("s_096d63ec");
extern const char sNoPartNumber[] __asm__("s_096d6410");
extern const char sSystemNameTag[] __asm__("s_096d641c");
extern const char sGracenoteSystemName[] __asm__("s_096d6428");
extern const char sNoSystemName[] __asm__("s_096d6448");
extern const char sInvalidKey[] __asm__("s_096d6458");

void CEngineeringAccessMme::requestReadString(const long long &key)
{
    CHBTrace trace(&tiMmeReadString);
    trace.info(sReadString, key);
    CHBString text;
    FILE *file = 0;
    char line[50];
    m_value = 0;
    switch (key) {
    case 0x100024:
        trace.info(sTemperatureStatus);
        m_driveControl->requestTemperature();
        break;
    case 0x100025:
        trace.info(sDriveFirmware);
        m_value = m_driveManager->status().m_info;
        if (m_value == 2) {
            const CHBString &firmware = m_driveManager->info().m_firmware;
            text = firmware;
            trace.info(sDriveFirmwareText, firmware.text());
            m_stub->responseReadString(1, key, text, 0);
        } else {
            m_stub->responseReadString(1, key, sNoVersion, 4);
        }
        break;
    case 0x100026: {
        file = fopen(sGracenoteFile, sReadText);
        if (file) {
            trace.info(sFileOpen);
            while (!feof(file)) {
                fgets(line, 50, file);
                char *found = strstr(line, sVersionTag);
                if (found) {
                    CHBString value;
                    value.append(found + 22);
                    text = value.left(value.size() - 2);
                    unsigned length = text.size();
                    if (length < 5) {
                        unsigned char missing = 4 - length;
                        unsigned char i = 0;
                        CHBString padding(sPadding);
                        CHBStringIterator end = text.end();
                        for (; i < missing; i++)
                            text.insert(end, padding);
                    } else {
                        text.truncate(4);
                    }
                    trace.info(sGracenoteVersion, text.text());
                    fclose(file);
                    m_stub->responseReadString(1, key, text, 0);
                    return;
                }
            }
        } else {
            trace.info(sNoDatabase);
            m_stub->responseReadString(1, key, sNoVersion, 4);
        }
        break;
    }
    case 0x100027: {
        file = fopen(sGracenoteFile, sReadText);
        if (file) {
            trace.info(sFileOpen);
            while (!feof(file)) {
                fgets(line, 50, file);
                char *found = strstr(line, sPartNumberTag);
                if (found) {
                    CHBString value;
                    value.append(found + 11);
                    text = value.left(value.size() - 2);
                    unsigned length = text.size();
                    if (length < 12) {
                        unsigned char missing = 11 - length;
                        unsigned char i = 0;
                        CHBString padding(sPadding);
                        CHBStringIterator end = text.end();
                        for (; i < missing; i++)
                            text.insert(end, padding);
                    } else {
                        text.truncate(11);
                    }
                    trace.info(sGracenotePartNumber, text.text());
                    fclose(file);
                    m_stub->responseReadString(1, key, text, 0);
                    return;
                }
            }
        } else {
            trace.info(sNoDatabase);
            m_stub->responseReadString(1, key, sNoPartNumber, 4);
        }
        break;
    }
    case 0x100028: {
        file = fopen(sGracenoteFile, sReadText);
        if (file) {
            trace.info(sFileOpen);
            while (!feof(file)) {
                fgets(line, 50, file);
                char *found = strstr(line, sSystemNameTag);
                if (found) {
                    CHBString value;
                    value.append(found + 11);
                    text = value.left(value.size() - 2);
                    unsigned length = text.size();
                    if (length < 14) {
                        unsigned char missing = 13 - length;
                        unsigned char i = 0;
                        CHBString padding(sPadding);
                        CHBStringIterator end = text.end();
                        for (; i < missing; i++)
                            text.insert(end, padding);
                    } else {
                        text.truncate(13);
                    }
                    trace.info(sGracenoteSystemName, text.text());
                    fclose(file);
                    m_stub->responseReadString(1, key, text, 0);
                    return;
                }
            }
        } else {
            trace.info(sNoDatabase);
            m_stub->responseReadString(1, key, sNoSystemName, 4);
        }
        break;
    }
    default:
        trace.info(sInvalidKey);
        m_stub->responseReadString(1, key, text, 2);
        break;
    }
}
