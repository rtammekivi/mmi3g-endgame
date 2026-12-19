/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SClampSignalC1Ev=0x0915fcdc _ZN12SClampSignalD1Ev=0x0915fd2c */
#include "CHBTrace.h"

struct SClampSignal {
    SClampSignal();
    ~SClampSignal();
    int clampS;
    int clamp15;
    int clampX;
    int clamp75;
};

class SClampOwnerBase {
public:
    virtual void b0();
    char pad[16];
};

class SClampSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setChargeState(const int &state);
    virtual void setSwitchOff(unsigned char v);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void setClampSignal(const SClampSignal &signal);
};

struct SClampLink {
    int pad[5];
    int handle;
    int pad2[2];
    int received;
};

struct SPersistReader {
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
};

struct SClampOwner : SClampOwnerBase, SClampSink {
    char pad[0x1fc - 24];
    SClampLink link;
    char pad2[0x244 - 0x1fc - sizeof(SClampLink)];
    SPersistReader *persist;
};

extern const CHBTraceInfo traceClampEnergy __asm__("d_09cff0b4");
extern const char sClampValid[] __asm__("s_0967ca20");
extern const char sClamp15Off[] __asm__("s_0967ca50");
extern const char sClamp15On[] __asm__("s_0967ca84");
extern const char sClampStub[] __asm__("s_0967cab4");
extern const char sChargeState[] __asm__("s_0967cae0");
extern unsigned char kombiPersistSeen __asm__("d_09a3bb70");
char *resolveClamp(int handle) __asm__("FUN_091f79ec");
int propByte(const void *element) __asm__("FUN_0809d03c");
void processStatusClampEnergyState(SClampOwner *self, int error) __asm__("FUN_08873164");

void processStatusClampEnergyState(SClampOwner *self, int error)
{
    CHBTrace trace(&traceClampEnergy);
    if (error == 0) {
        self->link.received = 1;
        trace.info(sClampValid);
        SClampSignal signal;
        switch (propByte(resolveClamp(self->link.handle) + 0x1a8)) {
        case 1:
            signal.clampS = 0;
            break;
        case 2:
            signal.clampS = 1;
            break;
        }
        switch (propByte(resolveClamp(self->link.handle) + 0x1c0)) {
        case 1:
            signal.clamp15 = 0;
            trace.info(sClamp15Off);
            break;
        case 2:
            signal.clamp15 = 1;
            trace.info(sClamp15On);
            break;
        }
        switch (propByte(resolveClamp(self->link.handle) + 0x1f0)) {
        case 1:
            signal.clamp75 = 0;
            break;
        case 2:
            signal.clamp75 = 1;
            break;
        }
        if (self->persist && kombiPersistSeen != 15) {
            self->persist->requestReadInt(3, 0x100032);
            self->persist->requestReadInt(3, 0x100033);
            self->persist->requestReadInt(3, 0x100031);
            self->persist->requestReadInt(3, 0x100006);
        }
        self->setClampSignal(signal);
        trace.info(sClampStub);
        int charge;
        if (propByte(resolveClamp(self->link.handle) + 0x268) & 1) {
            charge = (unsigned char)propByte(resolveClamp(self->link.handle) + 0x208);
            self->setChargeState(charge);
            unsigned char off = (unsigned char)propByte(resolveClamp(self->link.handle) + 0x238) * 10;
            self->setSwitchOff(off);
        }
        if (trace.isEnabled(64))
            trace.debug(sChargeState, (unsigned char)propByte(resolveClamp(self->link.handle) + 0x238) * 10, charge);
    }
}
