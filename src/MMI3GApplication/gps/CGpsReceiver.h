#ifndef CGPSRECEIVER_H
#define CGPSRECEIVER_H

class CSentenceReader {
public:
    void setDelimiters(const char *delimiters) __asm__("FUN_08e7d870");
    void setLenient() __asm__("FUN_08e78828");
    void skipField() __asm__("FUN_08e7d9f4");
    bool skipText(const char *text) __asm__("FUN_08e7de38");
    const char *getRest() const __asm__("FUN_08e7d968");
    int peekCharacter() __asm__("FUN_08e7dbe0");
    int readCharacter() __asm__("FUN_08e7db90");
    int readSeconds() __asm__("FUN_08e7883c");
    int readNumber() __asm__("FUN_08e78850");
    short readShortNumber() __asm__("FUN_08e78864");
    float readValue() __asm__("FUN_08e7887c");
    float readVersion() __asm__("FUN_08e78890");
    int readDigits(int amount) __asm__("FUN_08e78918");
    int readLong(int digits) __asm__("FUN_08e788a4");
    short readShort(int digits) __asm__("FUN_08e788b8");
    unsigned short readUnsignedShort(int digits) __asm__("FUN_08e788d0");
    signed char readByte(int digits) __asm__("FUN_08e788e8");
    unsigned char readUnsignedByte(int digits) __asm__("FUN_08e78900");
    int isValid() const __asm__("FUN_08e78818");
};

struct SGpsBinaryBlock {
    unsigned char m_kind;
    signed char m_shifts[7];
    int m_amplitudes[4];
    short m_corrections[4];
    int m_angles[3];
    short m_rates[3];
    unsigned char m_health;
    unsigned char m_week;
    unsigned short m_epoch;
    unsigned short m_clock;
};

struct SGpsSolution {
    int m_version;
    int m_receiver;
    int m_fixMode;
    int m_quality;
    int m_antenna;
    short m_lastMessage;
    int m_time;
    short m_year;
    short m_month;
    short m_day;
    short m_hours;
    short m_minutes;
    short m_seconds;
    short m_milliseconds;
    short m_visibleAmount;
    short m_satelliteAmount;
    short m_heightAccuracy;
    int m_latitude;
    int m_longitude;
    int m_altitude;
    int m_geoidSeparation;
    int m_speed;
    int m_speedAccuracy;
    short m_course;
    short m_courseAccuracy;
    short m_horizontalDilution;
    short m_verticalDilution;
    short m_positionDilution;
    int m_signal;
    short m_hasSatellites;
    short m_satellites[16];
    unsigned char m_isUsed[16];
    short m_elevations[16];
    short m_azimuths[16];
    short m_signals[16];
    float m_averages[16];
    short m_hasResiduals;
    int m_amount;
    int m_residuals[16];
    int m_residualSum;
    int m_residualMaximum;
    short m_hasErrors;
    int m_errors[3];
    short m_hasAccuracy;
    int m_horizontalAccuracy;
    int m_verticalAccuracy;
    short m_hasVelocity;
    short m_velocities[4];
    short m_usableAmount;
    short m_lockedAmount;
    short m_trackedAmount;
    short m_carrierAmount;
    short m_noise;
    short m_gain;
};

class CGpsListener {
public:
    virtual void log(int level, const char *format, ...);
};

class CGpsReceiver {
public:
    void reset() __asm__("FUN_08e79214");
    void setSource(int source, int time) __asm__("FUN_08e79354");
    void setSource(int source, CSentenceReader &reader) __asm__("FUN_08e793b8");
    void readResiduals(CSentenceReader &reader) __asm__("FUN_08e79ac0");
    void readRangeResiduals(CSentenceReader &reader) __asm__("FUN_08e7a9fc");
    void readErrors(CSentenceReader &reader) __asm__("FUN_08e79c1c");
    int readBinaryBlock(CSentenceReader &reader, SGpsBinaryBlock *block) __asm__("FUN_08e79cd0");
    void readText(CSentenceReader &reader) __asm__("FUN_08e79e70");
    void readPosition(CSentenceReader &reader) __asm__("FUN_08e7a030");
    void readUsedSatellites(CSentenceReader &reader) __asm__("FUN_08e7a1f4");
    void readVisibleSatellites(CSentenceReader &reader) __asm__("FUN_08e7a388");
    void readCourse(CSentenceReader &reader) __asm__("FUN_08e7a50c");
    void readVersion(CSentenceReader &reader) __asm__("FUN_08e7a5dc");
    void readSignal(CSentenceReader &reader) __asm__("FUN_08e7ab34");
    void readSignals(CSentenceReader &reader) __asm__("FUN_08e7ac30");
    void readMinimum(CSentenceReader &reader) __asm__("FUN_08e79854");
    void readTimes(CSentenceReader &reader) __asm__("FUN_08e79bac");
    void readSatelliteAmount(CSentenceReader &reader) __asm__("FUN_08e7aab0");
    void readBinarySolution(CSentenceReader &reader, SGpsSolution *solution) __asm__("FUN_08e7947c");
    int readSentence(CSentenceReader &reader, SGpsSolution *solution, int message) __asm__("FUN_08e7acfc");
    void readUbxVersion(const unsigned char *frame) __asm__("FUN_08e7b14c");
    void readUbxHardware(const unsigned char *frame) __asm__("FUN_08e7b18c");
    void readUbxMonitor(const unsigned char *frame) __asm__("FUN_08e7b24c");
    void readUbxPosition(const unsigned char *frame) __asm__("FUN_08e7b2ac");
    void readUbxDilution(const unsigned char *frame) __asm__("FUN_08e7b384");
    void readUbxFix(const unsigned char *frame) __asm__("FUN_08e7b430");
    void readUbxTime(const unsigned char *frame) __asm__("FUN_08e7b4cc");
    void readUbxVelocity(const unsigned char *frame) __asm__("FUN_08e7b71c");
    void readUbxSatellites(const unsigned char *frame) __asm__("FUN_08e7b828");
    void readUbxNavigation(const unsigned char *frame) __asm__("FUN_08e7ba90");
    void requestFormat() __asm__("FUN_08e7a6dc");
    int getSolution(SGpsSolution *solution) __asm__("FUN_08e7a7a4");

private:
    void clearSolution();
    void sendCommand(const char *command) __asm__("FUN_08e792ec");

    CGpsListener *m_listener;
    SGpsSolution m_solution;
    short m_usedSatellites[16];
    short m_reportedAmount;
    short m_message;
    int m_source;
    int m_lastSource;
    int m_completed;
    int m_receiver;
    int m_version;
    int m_format;
    int m_wantedFormat;
    int m_repeats;
    float m_averageSignal;
    int m_signalAmount;
    int m_signalMessages;
    int m_antennaMessages;
};

#endif
