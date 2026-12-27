/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 _ZNK18CSensorGyroQuality4saveER17CSensorDataWriter=0x09381ec0 _ZNK10CSensorGps4saveER17CSensorDataWriter=0x09380288 */
#include "CSensorPhalanx.h"
#include "CSensorDataWriter.h"

extern "C" unsigned strlen(const char *text);

enum { CALIBRATION_VERSION = 1003 };

void CSensorPhalanx::encodeCalibration(CSensorDataWriter &writer, int isFfs)
{
    unsigned short version = CALIBRATION_VERSION;
    writer.write(3, sizeof(version), &version);
    unsigned short state = isFfs ? m_savedState : m_calibrationState;
    writer.write(0, sizeof(state), &state);
    writer.write(4, sizeof(m_manufacturerCalibration), &m_manufacturerCalibration);
    writer.write(8, sizeof(m_gpsUsage), &m_gpsUsage);
    writer.write(10, sizeof(m_mileage), &m_mileage);
    writer.write(12, sizeof(m_savedMileage), &m_savedMileage);
    short mode = sensorMode;
    writer.write(14, sizeof(mode), &mode);
    writer.write(15, sizeof(m_temperatureSensor), &m_temperatureSensor);
    const char *text = m_console.text();
    unsigned length = strlen(text);
    if (length) {
        length++;
        if (length & 1)
            length++;
        writer.write(13, length, text);
    }
    m_quality.save(writer);
    m_calibration.store(writer, isFfs);
    m_gps.save(writer);
}
