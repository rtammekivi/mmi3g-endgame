/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/gps -Isrc/MMI3GApplication/hb -fcheck-new -fno-builtin-labs */
/* asmtree-syms: memcpy=0x08049910 labs=0x08049574 __sdivsi3_i4=0x08048e3c _ZN15CUbxMonHardwareC1EPKhi=0x08e7911c _ZN15CUbxMonHardwareD1Ev=0x08e7b16c _ZN15CUbxNavPositionC1EPKhi=0x08e789b4 _ZN15CUbxNavPositionD1Ev=0x08e7b28c _ZN15CUbxNavDilutionC1EPKhi=0x08e78b38 _ZN15CUbxNavDilutionD1Ev=0x08e7b364 _ZN15CUbxNavSolutionC1EPKhi=0x08e78c10 _ZN15CUbxNavSolutionD1Ev=0x08e7b410 _ZN11CUbxNavTimeC1EPKhi=0x08e78d04 _ZN11CUbxNavTimeD1Ev=0x08e7b4ac _ZN15CUbxNavVelocityC1EPKhi=0x08e78e30 _ZN15CUbxNavVelocityD1Ev=0x08e7b6fc _ZN17CUbxNavSatellitesC1EPKhi=0x08e78fcc _ZN17CUbxNavSatellitesD1Ev=0x08e7b808 */
#include "CGpsReceiver.h"

extern "C" long labs(long value);

struct SMonthDays {
    signed char m_days[12];
};

extern const SMonthDays monthDays __asm__("d_0986f2b2");
extern const int antennaStates[5] __asm__("d_0986f2c0");

class CUbxMessage {
protected:
    int m_0;
    const unsigned char *m_payload;
    int m_length;
};

class CUbxMonHardware : public CUbxMessage {
public:
    CUbxMonHardware(const unsigned char *payload, int length);
    ~CUbxMonHardware();
    unsigned short getNoise() const __asm__("FUN_08e79140");
    unsigned short getGain() const __asm__("FUN_08e7915c");
    unsigned getAntennaStatus() const __asm__("FUN_08e79178");
    int getAntennaPower() const __asm__("FUN_08e7918e");
};

class CUbxNavPosition : public CUbxMessage {
public:
    CUbxNavPosition(const unsigned char *payload, int length);
    ~CUbxNavPosition();
    int getTime() const __asm__("FUN_08e789d8");
    int getLongitude() const __asm__("FUN_08e789f0");
    int getLatitude() const __asm__("FUN_08e78a28");
    int getHeight() const __asm__("FUN_08e78a60");
    int getHeightAboveSea() const __asm__("FUN_08e78a9c");
    unsigned getHorizontalAccuracy() const __asm__("FUN_08e78ad8");
    unsigned getVerticalAccuracy() const __asm__("FUN_08e78b08");
};

class CUbxNavDilution : public CUbxMessage {
public:
    CUbxNavDilution(const unsigned char *payload, int length);
    ~CUbxNavDilution();
    int getTime() const __asm__("FUN_08e78b5c");
    short getPositionDilution() const __asm__("FUN_08e78b74");
    short getVerticalDilution() const __asm__("FUN_08e78ba8");
    short getHorizontalDilution() const __asm__("FUN_08e78bdc");
};

class CUbxNavSolution : public CUbxMessage {
public:
    CUbxNavSolution(const unsigned char *payload, int length);
    ~CUbxNavSolution();
    int getTime() const __asm__("FUN_08e78c34");
    short getPositionDilution() const __asm__("FUN_08e78c4c");
    int getFixDimension() const __asm__("FUN_08e78cac");
};

class CUbxNavTime : public CUbxMessage {
public:
    CUbxNavTime(const unsigned char *payload, int length);
    ~CUbxNavTime();
    int getTime() const __asm__("FUN_08e78d28");
    short getYear() const __asm__("FUN_08e78d40");
    short getMonth() const __asm__("FUN_08e78d5c");
    short getDay() const __asm__("FUN_08e78d72");
    short getHours() const __asm__("FUN_08e78d88");
    short getMinutes() const __asm__("FUN_08e78d9e");
    short getSeconds() const __asm__("FUN_08e78db4");
    int isTimeOfWeekValid() const __asm__("FUN_08e78de0");
    int isWeekValid() const __asm__("FUN_08e78df8");
    int isUtcValid() const __asm__("FUN_08e78e14");
};

class CUbxNavVelocity : public CUbxMessage {
public:
    CUbxNavVelocity(const unsigned char *payload, int length);
    ~CUbxNavVelocity();
    int getTime() const __asm__("FUN_08e78e54");
    int getNorthVelocity() const __asm__("FUN_08e78e6c");
    int getEastVelocity() const __asm__("FUN_08e78e84");
    int getDownVelocity() const __asm__("FUN_08e78e9c");
    int getSpeed() const __asm__("FUN_08e78eb4");
    unsigned getGroundSpeed() const __asm__("FUN_08e78ecc");
    unsigned getSpeedAccuracy() const __asm__("FUN_08e78f04");
    short getHeading() const __asm__("FUN_08e78f3c");
    short getHeadingAccuracy() const __asm__("FUN_08e78f84");
};

class CUbxNavSatellites : public CUbxMessage {
public:
    CUbxNavSatellites(const unsigned char *payload, int length);
    ~CUbxNavSatellites();
    int getTime() const __asm__("FUN_08e78ff0");
    int getAmount() const __asm__("FUN_08e79008");
    unsigned char getFlags(int index) const __asm__("FUN_08e7901e");
    short getNumber(int index) const __asm__("FUN_08e7903c");
    int getQuality(int index) const __asm__("FUN_08e7905a");
    short getSignalStrength(int index) const __asm__("FUN_08e79078");
    short getElevation(int index) const __asm__("FUN_08e79096");
    short getAzimuth(int index) const __asm__("FUN_08e790b4");
    int getRangeResidual(int index) const __asm__("FUN_08e790d8");
};

static inline int frameLength(const unsigned char *frame)
{
    return *(const unsigned short *)(frame + 4);
}

void CGpsReceiver::readUbxVersion(const unsigned char *frame)
{
    int length = frameLength(frame);
    for (int i = 0; length >= 40 + 30 * i; i++)
        ;
}

void CGpsReceiver::readUbxHardware(const unsigned char *const frame)
{
    CUbxMonHardware message(frame + 8, frameLength(frame));
    m_solution.m_antenna = 0;
    switch (message.getAntennaPower()) {
    case 0:
        m_solution.m_antenna = 4;
        break;
    case 1:
    case 2: {
        unsigned status = message.getAntennaStatus();
        if (status <= 4)
            m_solution.m_antenna = antennaStates[status];
        break;
    }
    }
    m_solution.m_noise = message.getNoise();
    m_solution.m_gain = message.getGain() * 1000 / 8191;
}

void CGpsReceiver::readUbxPosition(const unsigned char *const frame)
{
    CUbxNavPosition message(frame + 8, frameLength(frame));
    setSource(17, message.getTime());
    m_solution.m_latitude = message.getLatitude();
    m_solution.m_longitude = message.getLongitude();
    m_solution.m_altitude = message.getHeightAboveSea();
    m_solution.m_geoidSeparation = message.getHeight();
    m_solution.m_hasAccuracy = 1;
    m_solution.m_horizontalAccuracy = message.getHorizontalAccuracy();
    m_solution.m_verticalAccuracy = message.getVerticalAccuracy();
    m_completed |= 2;
}

void CGpsReceiver::readUbxDilution(const unsigned char *const frame)
{
    CUbxNavDilution message(frame + 8, frameLength(frame));
    setSource(16, message.getTime());
    m_solution.m_horizontalDilution = message.getHorizontalDilution();
    m_solution.m_verticalDilution = message.getVerticalDilution();
    m_solution.m_positionDilution = message.getPositionDilution();
    m_completed |= 4;
}

void CGpsReceiver::readUbxFix(const unsigned char *const frame)
{
    CUbxNavSolution message(frame + 8, frameLength(frame));
    setSource(18, message.getTime());
    m_solution.m_fixMode = message.getFixDimension();
    m_solution.m_positionDilution = message.getPositionDilution();
    m_completed |= 8;
}

void CGpsReceiver::readUbxTime(const unsigned char *const frame)
{
    CUbxNavTime message(frame + 8, frameLength(frame));
    setSource(19, message.getTime());
    m_solution.m_year = message.getYear();
    m_solution.m_month = message.getMonth();
    m_solution.m_day = message.getDay();
    m_solution.m_hours = message.getHours();
    m_solution.m_minutes = message.getMinutes();
    m_solution.m_seconds = message.getSeconds();
    if (m_solution.m_fixMode == 0 && message.isWeekValid() && message.isTimeOfWeekValid())
        m_solution.m_fixMode = 1;
    if (m_solution.m_fixMode != 0 && !message.isUtcValid()) {
        m_solution.m_seconds -= 14;
        if (m_solution.m_seconds < 0) {
            m_solution.m_seconds += 60;
            m_solution.m_minutes--;
            if (m_solution.m_minutes < 0) {
                m_solution.m_minutes += 60;
                m_solution.m_hours--;
                if (m_solution.m_hours < 0) {
                    m_solution.m_hours += 24;
                    m_solution.m_day--;
                    if (m_solution.m_day <= 0) {
                        SMonthDays days = monthDays;
                        m_solution.m_day += days.m_days[(m_solution.m_month + 10) % 12];
                        m_solution.m_month--;
                        if (m_solution.m_month == 2 && m_solution.m_year % 4 == 0
                            && (m_solution.m_year % 100 != 0 || m_solution.m_year % 400 == 0))
                            m_solution.m_day++;
                        if (m_solution.m_month <= 0) {
                            m_solution.m_month += 12;
                            m_solution.m_year--;
                        }
                    }
                }
            }
        }
    }
    m_completed |= 1;
}

void CGpsReceiver::readUbxVelocity(const unsigned char *const frame)
{
    CUbxNavVelocity message(frame + 8, frameLength(frame));
    setSource(20, message.getTime());
    m_solution.m_hasVelocity = 1;
    m_solution.m_velocities[0] = message.getNorthVelocity();
    m_solution.m_velocities[1] = message.getEastVelocity();
    m_solution.m_velocities[2] = message.getDownVelocity();
    m_solution.m_velocities[3] = message.getSpeed();
    m_solution.m_speed = message.getGroundSpeed();
    m_solution.m_course = message.getHeading();
    m_solution.m_speedAccuracy = message.getSpeedAccuracy();
    m_solution.m_courseAccuracy = message.getHeadingAccuracy();
    m_completed |= 16;
}

void CGpsReceiver::readUbxSatellites(const unsigned char *const frame)
{
    CUbxNavSatellites message(frame + 8, frameLength(frame));
    setSource(21, message.getTime());
    m_solution.m_hasResiduals = 1;
    m_solution.m_hasSatellites = 1;
    m_solution.m_residualMaximum = 0;
    m_solution.m_residualSum = 0;
    m_solution.m_amount = 0;
    m_solution.m_usableAmount = 0;
    m_solution.m_visibleAmount = 0;
    m_solution.m_lockedAmount = 0;
    m_solution.m_satelliteAmount = 0;
    m_solution.m_trackedAmount = 0;
    m_solution.m_carrierAmount = 0;
    for (int i = 0; i < message.getAmount(); i++) {
        if (i > 15)
            break;
        m_solution.m_elevations[i] = message.getElevation(i);
        m_solution.m_azimuths[i] = message.getAzimuth(i);
        m_solution.m_signals[i] = message.getSignalStrength(i);
        m_solution.m_isUsed[i] = message.getFlags(i);
        m_solution.m_satellites[i] = message.getNumber(i);
        m_solution.m_residuals[i] = message.getRangeResidual(i);
        if (m_solution.m_elevations[i] > 90 || m_solution.m_elevations[i] < 0 || m_solution.m_azimuths[i] > 359 || m_solution.m_azimuths[i] < 0)
            m_solution.m_isUsed[i] |= 128;
        if (message.getQuality(i) > 0)
            m_solution.m_visibleAmount++;
        if (message.getQuality(i) > 2)
            m_solution.m_usableAmount++;
        if (message.getQuality(i) > 3)
            m_solution.m_lockedAmount++;
        if (message.getQuality(i) > 4)
            m_solution.m_trackedAmount++;
        if (message.getQuality(i) == 7)
            m_solution.m_carrierAmount++;
        if (m_solution.m_isUsed[i] & 1) {
            if ((m_solution.m_isUsed[i] >> 3) & 1) {
                if (labs(m_solution.m_residuals[i]) > m_solution.m_residualMaximum)
                    m_solution.m_residualMaximum = labs(m_solution.m_residuals[i]);
                m_solution.m_residualSum += labs(m_solution.m_residuals[i]);
            }
            m_solution.m_satelliteAmount++;
        }
        m_solution.m_amount++;
    }
    if (m_solution.m_satelliteAmount != 0)
        m_solution.m_residualSum /= m_solution.m_satelliteAmount;
    m_completed |= 32;
}
