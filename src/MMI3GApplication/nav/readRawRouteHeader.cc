/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
#include "CGHydraScope.h"

struct SRawRouteSource {
    int m_0[9];
    const char *m_data;
};

struct SRawRouteHeader {
    int m_values[4];
};

class CGdbReader {
public:
    void open(const char *data, int position) __asm__("FUN_080b625e");
    int read() __asm__("FUN_080b611c");
    int readLong() __asm__("FUN_080b615c");

private:
    const char *m_data;
    int m_position;
};

enum {
    RAW_ROUTE_MAGIC = 0x19022002
};

int readRawRouteHeader(SRawRouteSource *const &source, SRawRouteHeader &header) __asm__("FUN_08ca9dd0");

inline int isOther(int major, int minor)
{
    return (major != 1) | (minor != 1);
}

inline void readValues(CGdbReader &reader, SRawRouteHeader &header)
{
    header.m_values[0] = reader.readLong();
    header.m_values[1] = reader.readLong();
    header.m_values[2] = reader.readLong();
    header.m_values[3] = reader.readLong();
}

int readRawRouteHeader(SRawRouteSource *const &source, SRawRouteHeader &header)
{
    CGHydraScope scope;
    CGdbReader reader;
    reader.open(source->m_data, 0);
    if (reader.readLong() != RAW_ROUTE_MAGIC)
        return 0;
    int major = reader.read();
    int minor = reader.read();
    if (isOther(major, minor))
        return 0;
    readValues(reader, header);
    return 1;
}
