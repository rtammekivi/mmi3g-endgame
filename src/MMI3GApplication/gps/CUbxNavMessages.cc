/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *dst, const void *src, unsigned n);

unsigned readUnsigned(const unsigned char *data) __asm__("FUN_08e7d15c");
int readSigned(const unsigned char *data) __asm__("FUN_08e7d1a0");
unsigned readLong(const unsigned char *data) __asm__("FUN_08e7d1a0");
unsigned short readShort(const unsigned char *data) __asm__("FUN_08e7d1c0");

class CUbxMessage {
protected:
    const unsigned char *getPayload() const { return m_payload; }

    int m_0;
    const unsigned char *m_payload;
};

class CUbxNavPosition : public CUbxMessage {
public:
    int getLongitude() const __asm__("FUN_08e789f0");
    int getLatitude() const __asm__("FUN_08e78a28");
    int getHeight() const __asm__("FUN_08e78a60");
    int getHeightAboveSea() const __asm__("FUN_08e78a9c");
    unsigned getHorizontalAccuracy() const __asm__("FUN_08e78ad8");
    unsigned getVerticalAccuracy() const __asm__("FUN_08e78b08");
};

class CUbxNavDilution : public CUbxMessage {
public:
    short getPositionDilution() const __asm__("FUN_08e78b74");
    short getVerticalDilution() const __asm__("FUN_08e78ba8");
    short getHorizontalDilution() const __asm__("FUN_08e78bdc");
};

class CUbxNavSolution : public CUbxMessage {
public:
    short getPositionDilution() const __asm__("FUN_08e78c4c");
    unsigned getFlags() const __asm__("FUN_08e78c80");
    int getFixType() const __asm__("FUN_08e78c96");
    int getFixDimension() const __asm__("FUN_08e78cac");
};

class CUbxNavVelocity : public CUbxMessage {
public:
    unsigned getGroundSpeed() const __asm__("FUN_08e78ecc");
    unsigned getSpeedAccuracy() const __asm__("FUN_08e78f04");
    short getHeading() const __asm__("FUN_08e78f3c");
    short getHeadingAccuracy() const __asm__("FUN_08e78f84");
};

struct SUbxSatellite {
    unsigned char m_channel;
    unsigned char m_number;
    unsigned char m_flags;
    unsigned char m_quality;
    unsigned char m_signalStrength;
    unsigned char m_elevation;
    unsigned char m_azimuth[2];
    unsigned char m_rangeResidual[4];
};

struct SUbxSatelliteInfo {
    unsigned char m_header[8];
    SUbxSatellite m_satellites[1];
};

class CUbxNavSatellites : public CUbxMessage {
public:
    unsigned char getFlags(int index) const __asm__("FUN_08e7901e");
    unsigned char getNumber(int index) const __asm__("FUN_08e7903c");
    unsigned char getQuality(int index) const __asm__("FUN_08e7905a");
    unsigned char getSignalStrength(int index) const __asm__("FUN_08e79078");
    unsigned char getElevation(int index) const __asm__("FUN_08e79096");
    int getRangeResidual(int index) const __asm__("FUN_08e790d8");
};

int CUbxNavPosition::getLongitude() const
{
    return readSigned(m_payload + 4) / 10;
}

int CUbxNavPosition::getLatitude() const
{
    return readSigned(m_payload + 8) / 10;
}

int CUbxNavPosition::getHeight() const
{
    return readSigned(m_payload + 12) / 100;
}

int CUbxNavPosition::getHeightAboveSea() const
{
    return readSigned(m_payload + 16) / 100;
}

unsigned CUbxNavPosition::getHorizontalAccuracy() const
{
    return readLong(m_payload + 20) / 1000;
}

unsigned CUbxNavPosition::getVerticalAccuracy() const
{
    return readLong(m_payload + 24) / 1000;
}

short CUbxNavDilution::getPositionDilution() const
{
    return readShort(m_payload + 6) / 10u;
}

short CUbxNavDilution::getVerticalDilution() const
{
    return readShort(m_payload + 10) / 10u;
}

short CUbxNavDilution::getHorizontalDilution() const
{
    return readShort(m_payload + 12) / 10u;
}

short CUbxNavSolution::getPositionDilution() const
{
    return readShort(m_payload + 44) / 10u;
}

int CUbxNavSolution::getFixDimension() const
{
    int dimension;
    if (getFlags() & 1) {
        switch (getFixType()) {
        case 1:
            dimension = 2;
            break;
        case 2:
            dimension = 2;
            break;
        case 3:
            dimension = 3;
            break;
        case 4:
            dimension = 3;
            break;
        default:
            dimension = 0;
        }
    } else {
        dimension = 0;
    }
    return dimension;
}

unsigned CUbxNavVelocity::getGroundSpeed() const
{
    return readLong(m_payload + 20) * 36 / 10;
}

unsigned CUbxNavVelocity::getSpeedAccuracy() const
{
    return readLong(m_payload + 28) * 36 / 10;
}

short CUbxNavVelocity::getHeading() const
{
    int heading = readSigned(m_payload + 24);
    heading /= 10000;
    if (heading < 0)
        heading += 3600;
    return heading;
}

short CUbxNavVelocity::getHeadingAccuracy() const
{
    int accuracy = readSigned(m_payload + 32);
    accuracy /= 10000;
    if (accuracy < 0)
        accuracy += 3600;
    return accuracy;
}

unsigned char CUbxNavSatellites::getFlags(int index) const
{
    const SUbxSatellite &satellite = ((const SUbxSatelliteInfo *)m_payload)->m_satellites[index];
    return satellite.m_flags;
}

unsigned char CUbxNavSatellites::getNumber(int index) const
{
    const SUbxSatellite &satellite = ((const SUbxSatelliteInfo *)m_payload)->m_satellites[index];
    return satellite.m_number;
}

unsigned char CUbxNavSatellites::getQuality(int index) const
{
    const SUbxSatellite &satellite = ((const SUbxSatelliteInfo *)m_payload)->m_satellites[index];
    return satellite.m_quality;
}

unsigned char CUbxNavSatellites::getSignalStrength(int index) const
{
    const SUbxSatellite &satellite = ((const SUbxSatelliteInfo *)m_payload)->m_satellites[index];
    return satellite.m_signalStrength;
}

unsigned char CUbxNavSatellites::getElevation(int index) const
{
    const SUbxSatellite &satellite = ((const SUbxSatelliteInfo *)m_payload)->m_satellites[index];
    return satellite.m_elevation;
}

int CUbxNavSatellites::getRangeResidual(int index) const
{
    return readSigned(((const SUbxSatelliteInfo *)m_payload)->m_satellites[index].m_rangeResidual) / 100;
}

unsigned readUnsigned(const unsigned char *data)
{
    unsigned value;
    memcpy(&value, data, 4);
    return value;
}

int readSigned(const unsigned char *data)
{
    int value;
    memcpy(&value, data, 4);
    return value;
}
