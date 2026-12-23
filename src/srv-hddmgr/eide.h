#ifndef EIDE_H
#define EIDE_H

#define EIDE_SECTOR_SIZE 512
#define EIDE_MODEL_SIZE 41
#define EIDE_SERIAL_SIZE 21
#define EIDE_FIRMWARE_SIZE 9

#define SMART_ATTR_COUNT 30

#define EIDE_PMODE_ACTIVE 0
#define EIDE_PMODE_IDLE 1
#define EIDE_PMODE_STANDBY 2
#define EIDE_PMODE_SLEEP 3
#define EIDE_PMODE_UNKNOWN 0xffff

typedef struct eide {
    int fd;
    int error;
    int errors;
    int retries;
    char *path;
} eide_t;

typedef struct smart_attr {
    unsigned char id;
    unsigned char flagsLow;
    unsigned char flagsHigh;
    unsigned char value;
    unsigned char worst;
    unsigned char raw[6];
    unsigned char reserved;
} smart_attr_t;

typedef struct smart_value {
    unsigned char id;
    unsigned short flags;
    unsigned char value;
    unsigned char worst;
    union {
        unsigned char raw[8];
        unsigned words[2];
    };
    unsigned char reserved;
} smart_value_t;

const char *eidePowerModeName(unsigned mode) __asm__("FUN_0804dcf0");
int eideClose(eide_t *eide) __asm__("FUN_0804dd3c");
void eideReopen(eide_t *eide) __asm__("FUN_0804dd80");
int eideOpen(eide_t *eide, const char *path, int retries) __asm__("FUN_0804dddc");
int eideSetPowerMode(eide_t *eide, unsigned mode) __asm__("FUN_0804de98");
int eideGetPowerMode(eide_t *eide, unsigned *mode) __asm__("FUN_0804df94");
int eideGetTemperature(eide_t *eide, int *temp) __asm__("FUN_0804e0a4");
int eideReadSmartData(eide_t *eide, void *buf, unsigned size) __asm__("FUN_0804e180");
int eideGetSmartStatus(eide_t *eide, int *failing) __asm__("FUN_0804e238");
int eideReadModel(eide_t *eide, char *buf, unsigned size) __asm__("FUN_0804e2e0");
int eideReadSerial(eide_t *eide, char *buf, unsigned size) __asm__("FUN_0804e394");
int eideReadFirmware(eide_t *eide, char *buf, unsigned size) __asm__("FUN_0804e448");
int eideFindSmartAttr(unsigned id, const void *data, unsigned size, smart_value_t *value) __asm__("FUN_0804e4fc");
int eideDiagnostics(eide_t *eide, unsigned *result) __asm__("FUN_0804e5a4");
int eideSmartDiagnostics(eide_t *eide, int test, unsigned *result) __asm__("FUN_0804e6ac");
int eideReadSmartThresholds(eide_t *eide, void *buf, unsigned size) __asm__("FUN_0804e7d4");
int eideReadSmartLog(eide_t *eide, unsigned sector, void *buf, unsigned size) __asm__("FUN_0804e904");
int eideIdentify(eide_t *eide, void *buf, unsigned size) __asm__("FUN_0804ea44");
int eideGetApmLevel(eide_t *eide, int *level) __asm__("FUN_0804eb78");

#endif
