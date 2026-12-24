/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN14CSensorWaitingC1Ev=0x093925ec _ZN14CSensorWaitingD1Ev=0x09392600 close=0x0804d12c memset=0x0804b7cc open=0x0804cc5c read=0x0804af98 select=0x08049f30 */
#include "CNavTraceSetup.h"

class CSensorWaiting {
public:
    CSensorWaiting();
    ~CSensorWaiting();

private:
    int m_state;
};

struct SSensorSet {
    int m_bits[8];
};

enum { SET_BITS = 32, SENSOR_DATA = 436, MAX_ERRORS = 50 };

extern CNavTraceChannel sensorNotice __asm__("d_09d96338");
extern CNavTraceChannel sensorError __asm__("d_09d96328");
extern int sensorFile __asm__("d_09d96348");
extern int sensorErrors __asm__("d_09a5fa68");
extern const char s_starting[] __asm__("s_09a1f4e0");
extern const char s_noFile[] __asm__("s_09a1f4fc");

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" int open(const char *name, int mode, ...);
extern "C" int read(int file, void *data, unsigned size);
extern "C" int close(int file);
extern "C" int select(int amount, SSensorSet *readers, SSensorSet *writers, SSensorSet *errors, void *time);
void navTrace(CNavTraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
const char *getSensorFileName() __asm__("FUN_08ea1f20");
void initSensorBuffer() __asm__("FUN_09382ffc");
int getSensorSpace() __asm__("FUN_09383088");
void storeSensorData(const char *data, int amount) __asm__("FUN_0938329c");
int countSensorData(const char *data, int size) __asm__("FUN_09383dcc");

void readSensors() __asm__("FUN_09392624");

void readSensors()
{
    int amount = 0;
    sensorNotice.setup(3, 0, 1, 2, 1, 0, 1, 0);
    sensorError.setup(3, 0, 1, 1, 1, 0, 3, 0);
    navTrace(&sensorNotice, s_starting);
    initSensorBuffer();
    for (;;) {
        sensorFile = open(getSensorFileName(), 0);
        if (sensorFile < 0) {
            if (++sensorErrors > MAX_ERRORS) {
                navTrace(&sensorError, s_noFile);
                sensorErrors = 0;
            }
            navSleep(10);
        }
        if (sensorFile >= 0) {
            for (;;) {
                SSensorSet readers;
                int limit = sensorFile + 1;
                memset(&readers, 0, sizeof(readers));
                readers.m_bits[(unsigned)sensorFile / SET_BITS] |= 1 << ((unsigned)sensorFile % SET_BITS);
                {
                    CSensorWaiting waiting;
                    amount = select(limit, &readers, 0, 0, 0);
                }
                if (amount <= 0)
                    continue;
                if (readers.m_bits[(unsigned)sensorFile / SET_BITS] & 1 << ((unsigned)sensorFile % SET_BITS)) {
                    int size;
                    do {
                        char data[SENSOR_DATA];
                        {
                            CSensorWaiting waiting;
                            size = read(sensorFile, data, sizeof(data));
                        }
                        if (size > 0) {
                            int entries = countSensorData(data, size);
                            if (entries > 0) {
                                while (getSensorSpace() < entries)
                                    navSleep(10);
                                storeSensorData(data, entries);
                            }
                        }
                    } while (size > 0);
                    if (size < 0)
                        break;
                }
            }
            close(sensorFile);
        }
    }
}
