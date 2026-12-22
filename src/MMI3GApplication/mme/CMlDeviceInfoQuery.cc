/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strcpy=0x08048cd0 devctl=0x0804acdc _ZN23CMlDeviceInfoQueryEventD1Ev=0x085def24 _ZN23CMlDeviceInfoQueryEventC1ERK19CMlDeviceInfoRecordhh=0x085deee8 */
#include "CHBString.h"

extern "C" {
char *strcpy(char *to, const char *from);
int devctl(int file, int command, void *data, unsigned size, int *info);
}

enum { DEVICE_NAME_SIZE = 64, QUERY_DEVICE = 0xc1780503 };

struct CMlDeviceInfoRecord {
    char m_0[228];
    char m_name[DEVICE_NAME_SIZE];
    char m_292[84];
};

class CMlDeviceInfoQueryEvent {
public:
    CMlDeviceInfoQueryEvent(const CMlDeviceInfoRecord &record, unsigned char error, unsigned char slot);
    ~CMlDeviceInfoQueryEvent();
    void send() __asm__("FUN_085df14c");

private:
    CMlDeviceInfoRecord m_record;
    unsigned char m_error;
    unsigned char m_slot;
};

class CMlDeviceInfoQueryJob {
public:
    int execute() __asm__("FUN_085df16c");

private:
    int m_0[9];
    int m_file;
    CHBString m_name;
    unsigned char m_slot;
};

int CMlDeviceInfoQueryJob::execute()
{
    CMlDeviceInfoRecord record;
    int error = -1;
    if (m_name.length() < (unsigned)DEVICE_NAME_SIZE) {
        strcpy(record.m_name, m_name.c_str());
        error = devctl(m_file, QUERY_DEVICE, &record, sizeof record, 0);
    }
    CMlDeviceInfoQueryEvent event(record, error, m_slot);
    event.send();
    return 1;
}
