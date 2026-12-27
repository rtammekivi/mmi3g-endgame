/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15SNavGpsPositionC1Ev=0x08e3ca5c _ZN15SNavGpsPositionD1Ev=0x08e3cab0 _ZN15SNavGpsAccuracyC1Ev=0x081d59d4 _ZN15SNavGpsAccuracyD1Ev=0x081d5a40 _ZN14SNavLocRawdataC1Ev=0x081d5a9c _ZN14SNavLocRawdataD1Ev=0x081d5b30 _ZN19SNavVehiclePositionC1Ev=0x081d5bcc _ZN19SNavVehiclePositionD1Ev=0x081d5c24 _ZN22SNavPositionAttributesC1Ev=0x081d5c34 _ZN22SNavPositionAttributesD1Ev=0x081d5c68 */
#include "CSNCNavPositioningImpl.h"

extern const CHBTraceInfo traceSensorStatus __asm__("d_09a765a8");
extern const CHBTraceInfo traceLocRawdata __asm__("d_09a7659c");
extern const CHBTraceInfo traceGpsRawdata __asm__("d_09a765b4");
extern const char textSensorStatusCount[] __asm__("s_09411ad8");
extern const char textLocRawdataCount[] __asm__("s_09411b04");
extern const char textGpsRawdataCount[] __asm__("s_09411b30");

enum { TRACE_INTERVAL = 50 };

enum {
    INVALID_LATITUDE = -119,
    MAX_ATTRIBUTES = 5,
    ATTRIBUTES_SIZE = 64
};

void CSNCNavPositioningImpl::readSensorStatus(const SNavCoreMessage *message)
{
    const SPosSensorStatusResult *result = (const SPosSensorStatusResult *)message;
    CHBTrace trace(&traceSensorStatus);
    m_sensorStatus = result->m_status;
    if (m_sensorStatusCount % TRACE_INTERVAL == 0)
        trace.info(textSensorStatusCount, m_sensorStatusCount);
    ++m_sensorStatusCount;
    setSensorStatus(m_sensorStatus);
}

void CSNCNavPositioningImpl::readPosition(const SNavCoreMessage *message)
{
    const SPosPositionResult *result = (const SPosPositionResult *)message;
    unsigned short heading = result->m_heading;
    int latitude = result->m_latitude;
    int longitude = result->m_longitude;
    unsigned char quality = result->m_quality;
    int altitude = result->m_altitude;
    limit(&altitude, -32768, 32767);
    if ((latitude == INVALID_LATITUDE) & (longitude == 0))
        latitude = 0;
    SNavVehiclePosition position;
    position.m_heading = heading;
    position.m_latitude = latitude;
    position.m_longitude = longitude;
    position.m_quality = quality;
    position.m_altitude = altitude;
    setPosition(position);
    m_hasPosition = 1;
}

void CSNCNavPositioningImpl::readLocRawdata(const SNavCoreMessage *message)
{
    const SPosRawdataResult *result = (const SPosRawdataResult *)message;
    CHBTrace trace(&traceLocRawdata);
    if (posLocRawdataCount % TRACE_INTERVAL == 0)
        trace.info(textLocRawdataCount, posLocRawdataCount);
    ++posLocRawdataCount;
    const SPosRawdata &raw = result->m_raw;
    SNavLocRawdata rawdata;
    rawdata.m_isValid = raw.m_values[0] & 1;
    rawdata.m_4 = raw.m_values[1];
    rawdata.m_8 = raw.m_values[2];
    int speed = raw.m_values[3];
    limit(&speed, -32768, 32767);
    rawdata.m_speed = speed;
    rawdata.m_14 = raw.m_values[4];
    rawdata.m_16 = raw.m_values[5];
    rawdata.m_20 = raw.m_values[6];
    rawdata.m_24 = raw.m_values[7];
    rawdata.m_28 = raw.m_values[8];
    rawdata.m_32 = raw.m_values[9];
    rawdata.m_36 = raw.m_values[10];
    setLocRawdata(rawdata);
}

void CSNCNavPositioningImpl::readGpsRawdata(const SNavCoreMessage *const message)
{
    int latitude;
    int longitude;
    int horizontal;
    int vertical;
    int positional;
    CHBTrace trace(&traceGpsRawdata);
    if (m_gpsCount % TRACE_INTERVAL == 0)
        trace.info(textGpsRawdataCount, m_gpsCount);
    ++m_gpsCount;
    const SPosGpsResult *const result = (const SPosGpsResult *)message;
    const SPosGpsRaw &raw = result->m_raw;
    latitude = result->m_raw.m_values[0];
    longitude = raw.m_values[1];
    const int satellites = (unsigned char)raw.m_values[2];
    int firstPrecision = (unsigned char)raw.m_values[4];
    int secondPrecision = (unsigned char)raw.m_values[5];
    int altitude = raw.m_values[6];
    unsigned char quality = raw.m_values[7];
    int offset = raw.m_values[8];
    int year = raw.m_values[9];
    const int &mask = 0xffff;
    year &= mask;
    int month = (unsigned char)raw.m_values[10];
    int day = (unsigned char)raw.m_values[11];
    int hour = (unsigned char)raw.m_values[12];
    int minute = (unsigned char)raw.m_values[13];
    int second = (unsigned char)raw.m_values[14];
    limit(&firstPrecision, 10, 80);
    limit(&secondPrecision, 10, 80);
    limit(&altitude, -32768, 32767);
    limit(&offset, -128, 127);
    limit(&month, 1, 12);
    limit(&day, 1, 31);
    limit(&hour, 0, 23);
    limit(&minute, 0, 59);
    limit(&second, 0, 59);
    const SPosGpsAccuracy &accuracy = result->m_accuracy;
    horizontal = accuracy.m_values[1];
    vertical = accuracy.m_values[2];
    positional = accuracy.m_values[3];
    int value = accuracy.m_values[4];
    limit(&value, -32768, 32767);
    {
        SNavGpsPosition position;
        position.m_latitude = latitude;
        position.m_longitude = longitude;
        position.m_satellites = satellites;
        position.m_24 = firstPrecision;
        position.m_25 = secondPrecision;
        position.m_altitude = altitude;
        position.m_quality = quality;
        position.m_29 = offset;
        position.m_year = year;
        position.m_month = month;
        position.m_day = day;
        position.m_hour = hour;
        position.m_minute = minute;
        position.m_second = second;
        setGpsPosition(position);
    }
    {
        SNavGpsAccuracy gpsAccuracy;
        gpsAccuracy.m_first = horizontal;
        gpsAccuracy.m_second = vertical;
        gpsAccuracy.m_third = positional;
        gpsAccuracy.m_value = value;
        setGpsAccuracy(gpsAccuracy);
    }
    if (!m_hasPosition) {
        SNavVehiclePosition position;
        position.m_heading = 0;
        position.m_latitude = latitude;
        position.m_longitude = longitude;
        position.m_quality = quality;
        position.m_altitude = raw.m_values[6] & mask;
        setPosition(position);
    }
    if (!m_sensorStatusCount)
        setSensorStatus(m_sensorStatus);
}

void CSNCNavPositioningImpl::readPositionAttributes(const SNavCoreMessage *message)
{
    const SPosAttributesResult *result = (const SPosAttributesResult *)message;
    SNavPositionAttributes attributes;
    const SPosAttributes *raw = &result->m_attributes;
    attributes.m_0 = result->m_attributes.m_values[0];
    attributes.m_1 = raw->m_values[1];
    attributes.m_2 = raw->m_values[2];
    attributes.m_3 = raw->m_values[3];
    attributes.m_4 = raw->m_values[4];
    attributes.m_5 = raw->m_values[5];
    int count = raw->m_count;
    if ((unsigned)count > MAX_ATTRIBUTES)
        count = 0;
    attributes.m_data.reserve(ATTRIBUTES_SIZE);
    attributes.m_data.writeCount(count);
    for (int i = 0; i < count; ++i) {
        attributes.m_data.writeByte(raw->m_attributes[i].m_kind);
        attributes.m_data.writeByte(raw->m_attributes[i].m_value);
    }
    setPositionAttributes(attributes);
}
