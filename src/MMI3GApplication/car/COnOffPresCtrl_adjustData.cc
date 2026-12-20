/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHPersistenceDataC1Ev=0x0835cd10 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 _ZN9CIODeviceC1Ev=0x0807ff34 _ZN9CIODeviceD1Ev=0x0807ff4c strcpy=0x08048cd0 fopen=0x0804b778 fclose=0x0804b98c fwrite=0x0804c5e8 */
#include "COnOffPresCtrl.h"

extern "C" {
struct FILE;
char *strcpy(char *d, const char *s);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *f);
unsigned fwrite(const void *p, unsigned size, unsigned n, FILE *f);
}

extern const CHBTraceInfo tiAdjustData __asm__("d_09d01c38");
extern const char sAdjManager[] __asm__("s_096a87dc");
extern const char sAdjustDataPath[] __asm__("s_096a87ec");
extern const char sBtAddress[] __asm__("s_096a87fc");
extern const char sWlanAddress[] __asm__("s_096a8848");
extern const char sGracenoteVersion[] __asm__("s_096a8890");
extern const char sGracenoteKeyPath[] __asm__("s_096a88c8");
extern const char sWb[] __asm__("s_096a88dc");
extern const char sGracenoteKeyFailed[] __asm__("s_096a88e0");
extern const char sGracenoteWriteFailed[] __asm__("s_096a8910");
extern const char sAdjustDataOpenFailed[] __asm__("s_096a8938");
extern const char sAdjustDataCopied[] __asm__("s_096a8974");
extern const char sAdjGetFileError[] __asm__("s_096a89b0");
extern const char sAdjManagerOpenFailed[] __asm__("s_096a89e4");

struct SAdjGetFile {
    char path[128];
    int a;
    int b;
    int result;
};

struct SAdjustData {
    char pad[8];
    char version;
    char pad2[3];
    char btAddress[6];
    char wlanAddress[6];
    char pad3[3264 - 24];
    char gracenoteKey[256];
};

class CAdjustDataListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setBtAddress(const CSPHPersistenceData &data);
    virtual void setWlanAddress(const CSPHPersistenceData &data);
};

int readAdjustData(COnOffPresCtrl *self) __asm__("FUN_088db9d4");
int readAdjustData(COnOffPresCtrl *self)
{
    int ret = 0;
    CHBTrace t(&tiAdjustData);
    CIODevice dev;
    if (dev.open(sAdjManager, 3)) {
        SAdjGetFile req;
        strcpy(req.path, sAdjustDataPath);
        req.a = 1;
        req.b = 0;
        req.result = 2;
        dev.devctl(0xc08c0501, &req, sizeof req, 0, -1);
        switch (req.result) {
        case 0: {
            CIODevice file;
            SAdjustData buf;
            CSPHPersistenceData data;
            if (file.open(sAdjustDataPath, 1)) {
                file.read(&buf, sizeof buf, -1);
                t.info(sBtAddress, buf.btAddress[0], buf.btAddress[1], buf.btAddress[2], buf.btAddress[3], buf.btAddress[4], buf.btAddress[5]);
                t.info(sWlanAddress, buf.wlanAddress[0], buf.wlanAddress[1], buf.wlanAddress[2], buf.wlanAddress[3], buf.wlanAddress[4], buf.wlanAddress[5]);
                for (unsigned i = 0; i < 6; i++)
                    data.append(buf.btAddress[i]);
                ((CAdjustDataListener *)self->listener())->setBtAddress(data);
                data.resize(0, 0);
                for (unsigned i = 0; i < 6; i++)
                    data.append(buf.wlanAddress[i]);
                ((CAdjustDataListener *)self->listener())->setWlanAddress(data);
                if (buf.version > 1) {
                    t.info(sGracenoteVersion);
                    FILE *f = fopen(sGracenoteKeyPath, sWb);
                    if (!f) {
                        fclose(f);
                        t.error(sGracenoteKeyFailed);
                    } else {
                        unsigned n = fwrite(buf.gracenoteKey, 1, 256, f);
                        if (n != 256)
                            t.error(sGracenoteWriteFailed, n);
                        fclose(f);
                    }
                }
                ret = 1;
                file.close();
            } else
                t.error(sAdjustDataOpenFailed, file.lastResult());
            break;
        }
        case 1:
            t.info(sAdjustDataCopied);
            break;
        default:
            t.warning(sAdjGetFileError, req.result);
            break;
        }
        dev.close();
    } else
        t.error(sAdjManagerOpenFailed, dev.lastResult());
    return ret;
}
