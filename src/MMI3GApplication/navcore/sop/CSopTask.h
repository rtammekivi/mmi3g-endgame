#ifndef CSOPTASK_H
#define CSOPTASK_H

#include "CISPosKernel.h"

struct SPosMileage {
    char m_unknown0[10];
    short m_distance;
};

struct SPosHistory {
    SPosHistory(CISPosKernel *kernel, CPosHypotheses *hypotheses);

    int m_unknown0[4];
};

class CPosHypothesesData : public CPosHypotheses {
public:
    CPosHypothesesData();
};

class CPosDatabase {
public:
    CPosDatabase();
    void init() __asm__("FUN_08ee2890");
    void open() __asm__("FUN_08ee2870");

    char m_unknown0[104];
};

class CPosPosition {
public:
    char m_state;
    char m_unknown1[13];
    short m_cycle;
    char m_unknown16[28];
    SKdvPoint m_position;
    char m_unknown56[428];
    char m_name[92];
};

class CPosOutput : public CPosPosition {
public:
    CPosOutput();
    void send() __asm__("FUN_08ee1368");
    void restart() __asm__("FUN_08ee1700");
    void stop() __asm__("FUN_08ee2080");
    void finish() __asm__("FUN_08ee1dd4");
    void begin() __asm__("FUN_08ee11b0");
    void prepare() __asm__("FUN_08ee20b0");
    void start() __asm__("FUN_08ee1fd0");

    char m_unknown576[20];
};

class CPosHeading {
public:
    CPosHeading(CPosHypotheses *hypotheses);
    void init() __asm__("FUN_08eed988");

    char m_unknown0[36];
};

class CPosDemo;

class CPosMessages {
public:
    CPosMessages();
    void open() __asm__("FUN_08ee2140");
    void send(const CPosOutput *output) __asm__("FUN_08ee215c");
    void sendTour(const CPosDemo *demo) __asm__("FUN_08ee215c");
    void sendTourName(const char *name) __asm__("FUN_08ee2178");
    void receive() __asm__("FUN_08ee212c");
    void setReady() __asm__("FUN_08ee2190");
    int isPositionEntered() __asm__("FUN_08ee2238");
    void wait(int time) __asm__("FUN_08ee2270");

    int m_unknown0;
};

class CPosDemo : public CPosPosition {
public:
    CPosDemo();
    void step() __asm__("FUN_08ee7d6c");
    int isRunning() const { return m_isRunning; }
    unsigned short interval() const { return m_interval; }

    int m_isRunning;
    char m_unknown580[116];
    unsigned short m_interval;
    char m_unknown698[6];
};

struct SPosMotion {
    char m_unknown0[36];
    float m_speed;
    char m_unknown40[12];
    float m_height;
};

struct SPosMessage {
    SPosMessage(int kind, short cycle);

    int m_kind;
    short m_cycle;
    short m_count;
    union {
        int m_value;
        float m_factor;
        char m_data[432];
    };
};

struct SPosGyro {
    void setFactor(float factor) { m_factor = factor; }

    char m_unknown0[1096];
    float m_factor;
};

class CPosSensors {
public:
    CPosSensors();
    void receive(const SPosMessage *message) __asm__("FUN_08edf298");
    void receiveData(const void *data, unsigned short size) __asm__("FUN_08edf21c");
    void receiveTimeout(unsigned short cycle) __asm__("FUN_08edf230");
    void receiveReset(unsigned short cycle, int kind) __asm__("FUN_08edf264");
    void setOffset(int offset) __asm__("FUN_08edf1d0");
    void setMode(int mode) __asm__("FUN_08edf1ec");
    void setFactor(float factor) __asm__("FUN_08edf200");
    void setPosition(const SKdvPoint *point, int isKept, int heading) __asm__("FUN_08ef045c");
    int update() __asm__("FUN_08ef0404");
    int mileage() const __asm__("FUN_08ede550");
    const SPosMileage *current() const __asm__("FUN_08ede53c");
    void setDebugLevel(int level) __asm__("FUN_08ede4f8");
    void resume() __asm__("FUN_08eefea0");
    void holdGps(int isHeld) __asm__("FUN_08edf3fc");
    unsigned short cycle() const { return m_cycle; }
    int vehicleId() const { return m_vehicleId; }

    char m_unknown0[1448];
    SPosGyro m_gyro;
    char m_unknown2548[3148];
    unsigned short m_cycle;
    char m_unknown5698[10];
    int m_vehicleId;
    char m_unknown5712[508];
};

class CPosWriter {
public:
    CPosWriter();

    char m_unknown0[72];
};

class CPosTrace {
public:
    CPosTrace(STraceChannel *channel);

    char m_unknown0[524];
};

class CPosLog {
public:
    CPosLog();

    int m_unknown0;
};

class CSopTask {
public:
    CSopTask();
    virtual ~CSopTask();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void start(int isFirst);
    virtual void enter();
    virtual void publish();

    void run() __asm__("FUN_08edeae4");
    void tracePosition() __asm__("FUN_08edf08c");
    int checkDatabase() __asm__("FUN_08ede6d4");
    int updateMileage() __asm__("FUN_08ede810");
    void waitForPower() __asm__("FUN_08ede8e0");
    int checkRestart() __asm__("FUN_08ede9d4");
    void init(int isWaiting) __asm__("FUN_08edecac");
    int startMode() __asm__("FUN_08ede664");

    int m_distance;
    short m_debugLevel;
    int m_unknown12;
    CISPosKernel m_kernel;
    SPosHistory m_history;
    CPosHypothesesData m_hypotheses;
    CPosDatabase m_database;
    CPosOutput m_output;
    CPosHeading m_heading;
    CPosMessages m_messages;
    CPosDemo m_demo;
    CPosSensors m_sensors;
    char m_unknown13436[44];
    int m_isFirst;
    int m_isDatabaseClosed;
    CPosWriter m_writerData;
    CPosWriter *m_writer;
    int m_isForced;
    CPosTrace m_trace;
    CPosLog m_log;
};

CSopTask *sopTask() __asm__("FUN_08ee8698");
int isDatabaseChanging() __asm__("FUN_08ee8898");
int hasDatabaseAccess() __asm__("FUN_08ee8824");
void releaseDatabaseAccess() __asm__("FUN_08ee8860");
int openDatabase() __asm__("FUN_0827ce48");
void closeDatabase() __asm__("FUN_0827ceb0");
int lockDatabase() __asm__("FUN_08ec0e3c");
int unlockDatabase() __asm__("FUN_08ec0e4c");
int setLayerFilter(int layer) __asm__("FUN_0827275c");
int readClock() __asm__("FUN_08e882c4");
int positionChanged() __asm__("FUN_082b9228");
int isPowerDown(int task) __asm__("FUN_08ede614");
int debugLevel(int task) __asm__("FUN_08e854cc");

#endif
