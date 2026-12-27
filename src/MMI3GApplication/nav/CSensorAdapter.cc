/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN14CSensorAdapterC1Ev=0x08ef05f4 _ZN11CSensorBaseC2Ev=0x08eefd28 _ZN11CSensorSinkC2Ev=0x08ef0ce0 _ZTV14CSensorAdapter=0x09918614 _ZN13CSensorFilterC1EP14CSensorChannel=0x08edeebc _ZN14CSensorStorageC1Ev=0x09374b70 _ZN14SSensorMessageC1Ei=0x08eef3c8 _ZN14SSensorMessageC1ERK12SSensorRates=0x08eef444 memcpy=0x08049910 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN13SSensorPacketC1Eii=0x08edf1b4 _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN18CSensorWheelRecordC1Eii=0x08f33e94 _ZN18CSensorWheelRecordD1Ev=0x08eefa2c _ZN17CSensorRateRecordC1EPK17SSensorRateReport=0x08f3425c _ZN17CSensorRateRecordD1Ev=0x08eefaf0 __fpscr_values=0x09a61230 */
#include "CSensorAdapter.h"
#include "CTmcTraceStream.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

struct SSharedPart {
    int m_id;
    short m_size;
};

struct SSensorRateReport {
    int m_0;
    int m_4;
    float m_first;
    float m_second;
    float m_third;
    short m_20;
};

class CSensorWheelRecord : public CTmcTraceRecord {
public:
    CSensorWheelRecord(int left, int right);
    virtual ~CSensorWheelRecord();

private:
    char m_36[564];
};

class CSensorRateRecord : public CTmcTraceRecord {
public:
    CSensorRateRecord(const SSensorRateReport *report);
    virtual ~CSensorRateRecord();
};

extern const SSharedPart sharedParts[] __asm__("d_099188e8");
extern const char hasStorage __asm__("d_09874989");
extern const char s_file[] __asm__("s_09918784");
extern const char s_load[] __asm__("s_099187e8");
extern const char s_save[] __asm__("s_09918824");
extern const char s_saved[] __asm__("s_09918838");
extern const char s_notSaved[] __asm__("s_09918850");
extern const char s_noName[] __asm__("d_0991886c");
extern const char s_flashReady[] __asm__("s_09918870");
extern const char s_flashError[] __asm__("s_09918884");
extern const char s_time[] __asm__("s_099188a0");
extern const char s_queue[] __asm__("s_099188b0");
extern const char s_readError[] __asm__("s_099188d8");

void navTrace(CSensorChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int getNavMemory(int id, char **data, int *size) __asm__("FUN_08e82a30");
int calibrationKey() __asm__("FUN_09388028");
int loadData(UInt16 key, UInt16 size, short *length, void *data) __asm__("FUN_08e8b904");
int saveData(UInt16 key, UInt16 size, const void *data) __asm__("FUN_08e8b804");
int initFlash() __asm__("FUN_08e8b9c0");
void setAllocator(void *(*allocate)(unsigned)) __asm__("FUN_08e791a4");
void setReleaser(void (*release)(void *)) __asm__("FUN_08e791bc");
void *allocateMemory(unsigned size) __asm__("FUN_08eefa18");
void releaseMemory(void *memory) __asm__("FUN_08eefa00");
int traceLevel(int module) __asm__("FUN_08e854cc");
int triggerPort(int id) __asm__("FUN_08ea1dc4");
void sendTrigger(int port, int value) __asm__("FUN_08ea26c4");
void sendTrigger(int port, float value) __asm__("FUN_08ea25e0");
void callTest(void *test, short left, short right) __asm__("FUN_083047e2");
int navTime() __asm__("FUN_08e882c4");
int getQueueSize() __asm__("FUN_093830bc");
int getQueuePercent() __asm__("FUN_09383034");
int readQueue(void *data) __asm__("FUN_09383164");
int toDegrees(const CISPosGeo *position, int *x, int *y) __asm__("FUN_0827cc28");
int fromDegrees(int x, int y, CISPosGeo *position) __asm__("FUN_0827cc58");
void setupStorage(void *storage) __asm__("FUN_09374bac");
int setFilter(void *filter, void *storage) __asm__("FUN_08edf028");
void readMounting(void *sensors, SMounting *mounting) __asm__("FUN_09374d9c");

void SSensorData::clear()
{
    m_time = 0;
    m_clock = 0;
    m_direction = 0;
    m_way = 0;
    m_heading = 0;
    m_20 = 0.0f;
    m_24 = 0.0f;
    m_28 = 0.0f;
    m_32 = 0.0f;
    m_speed = 0.0f;
    m_40 = 0.0f;
    m_44 = 0.0f;
    m_48 = 0.0f;
    m_52 = 0.0f;
    m_y = 0.0f;
    m_x = 0.0f;
    m_64 = 0.0f;
    m_68 = 0.0f;
}

SSensorMessage::SSensorMessage(const SSensorRates &rates) : m_id(5)
{
    *reinterpret_cast<SSensorRates *>(&m_data) = rates;
}

static inline int getPartAmount()
{
    return 2;
}

void CSensorAdapter::getSharedMemory(int id, char **const data, int *size)
{
    char *memory;
    int available;
    *data = 0;
    *size = 0;
    memory = 0;
    getNavMemory(3, &memory, &available);
    char *shared = memory;
    if (shared) {
        int offset = 0;
        for (int i = 0; i < getPartAmount(); i++) {
            if (sharedParts[i].m_id == id) {
                *data = shared + offset;
                int length = sharedParts[i].m_size;
                if (length < 0) {
                    if (i != 1)
                        assertFailed(0, s_file, 241);
                    *size = available - offset;
                } else {
                    *size = length;
                }
                break;
            }
            int length = sharedParts[i].m_size;
            if (length <= 0)
                assertFailed(0, s_file, 250);
            offset += length;
        }
    }
}

inline int CSensorAdapter::reset()
{
    m_6228 = 0;
    m_6232 = 0;
    m_6236 = 0;
    m_6240 = 1;
    m_6244 = 0;
    m_6248 = 0;
    m_queueSize = 0;
    m_queuePercent = 0;
    m_queueTime = 0;
    memset(&m_state, 0, sizeof(m_state));
    m_data.clear();
    return 0;
}

CSensorAdapter::CSensorAdapter()
    : m_filter(&m_debug), m_lastTime(0), m_lastPoll(-100000), m_5688(0), m_dataTime(0), m_dataAmount(0), m_isBackward(0)
{
    reset();
}

void CSensorAdapter::setRates(float first, float second, float third)
{
    SSensorRates rates;
    rates.m_first = first;
    rates.m_second = second;
    rates.m_third = third;
    process(&SSensorMessage(rates));
}

void CSensorAdapter::sendState6(int value)
{
    SSensorMessage message(0);
    message.m_id = 6;
    message.m_value = value;
    process(&message);
}

void CSensorAdapter::sendState7(int value)
{
    SSensorMessage message(0);
    message.m_id = 7;
    message.m_value = value;
    process(&message);
}

void CSensorAdapter::sendState9(short value)
{
    SSensorMessage message(0);
    message.m_id = 9;
    message.m_short = value;
    process(&message);
}

void CSensorAdapter::sendState11(int value)
{
    SSensorMessage message(0);
    message.m_id = 11;
    message.m_value = value;
    process(&message);
}

int CSensorAdapter::getValue()
{
    int value = 0;
    m_valueCallback.call(&value);
    return value;
}

void CSensorAdapter::setWheels(const SSensorWheels *wheels)
{
    callTest(m_test, wheels->m_left, wheels->m_right);
    int left = 1;
    if (wheels->m_left >= 0)
        left = wheels->m_left > 0 ? 2 : 0;
    int right = 1;
    if (wheels->m_right >= 0)
        right = wheels->m_right > 0 ? 2 : 0;
    char buffer[64];
    CTmcTraceStream stream(&m_debug, buffer, sizeof(buffer));
    CSensorWheelRecord record(left, right);
    stream.write(&record);
}

void CSensorAdapter::setRates(const SSensorRates *rates)
{
    SSensorRateReport report;
    char buffer[64];
    report.m_0 = 0;
    report.m_4 = 0;
    report.m_20 = 0;
    report.m_first = rates->m_first;
    report.m_second = rates->m_second;
    report.m_third = rates->m_third;
    CSensorRateRecord record(&report);
    CTmcTraceStream stream(&m_notice, buffer, sizeof(buffer));
    stream.write(&record);
}

void CSensorAdapter::loadFromFlash(void *data, UInt32 *size)
{
    UInt16 length;
    int error = loadData(calibrationKey() + 64, *size, reinterpret_cast<short *>(&length), data);
    UInt32 amount = length;
    int isRead = amount <= *size && (error == 0 || error == 10);
    if (isRead) {
        *size = amount;
        return;
    }
    navTrace(&m_error, s_load, *size, length, error);
    *size = 0;
}

void CSensorAdapter::saveToFlash(const void *data, int size)
{
    navTrace(&m_notice, s_save, size);
    if (!saveData(calibrationKey() + 64, size, data))
        navTrace(&m_notice, s_saved);
    else
        navTrace(&m_info, s_notSaved);
}

void CSensorAdapter::start()
{
    m_debug.setup(0, s_noName, 1, 1, 1, 0, 0, 0);
    m_notice.setup(3, 0, 1, 2, 1, 0, 1, 0);
    m_info.setup(3, 0, 1, 1, 1, 0, 2, 0);
    m_error.setup(3, 0, 1, 1, 1, 0, 3, 0);
    m_extra.setup(3, 0, 1, 1, 0, 0, 5, 0);
    int error = initFlash();
    if (!error)
        navTrace(&m_info, s_flashReady);
    else
        navTrace(&m_info, s_flashError, error);
    memset(&m_state, 0, sizeof(m_state));
    m_data.clear();
    setAllocator(allocateMemory);
    setReleaser(releaseMemory);
    m_plain.setup(0, s_noName, 1, 1, 0, 0, 0, 0);
    m_plain.setModule(97);
    setTraceLevel(traceLevel(3));
    startBase();
    sendTrigger(triggerPort(25), 0);
}

void CSensorAdapter::trace(int channel, const char *format, va_list arguments)
{
    switch (channel) {
    case 0:
        m_plain.write(format, arguments);
        break;
    case 1:
        m_debug.write(format, arguments);
        break;
    case 2:
        m_notice.write(format, arguments);
        break;
    case 3:
        m_info.write(format, arguments);
        break;
    case 4:
        m_error.write(format, arguments);
        break;
    case 5:
        m_extra.write(format, arguments);
        break;
    case 6:
        m_info.write(format, arguments);
        break;
    }
}

void CSensorAdapter::dump(int channel, const char *data, int size, va_list arguments)
{
    switch (channel) {
    case 0:
        m_plain.dump(data, size, arguments);
        break;
    case 1:
        m_debug.dump(data, size, arguments);
        break;
    case 2:
        m_notice.dump(data, size, arguments);
        break;
    case 3:
    case 6:
        m_info.dump(data, size, arguments);
        break;
    case 4:
        m_error.dump(data, size, arguments);
        break;
    case 5:
        m_extra.dump(data, size, arguments);
        break;
    }
}

void CSensorAdapter::trace(int channel, const char *text)
{
    switch (channel) {
    case 0:
        m_plain.write(text);
        break;
    case 1:
        m_debug.write(text);
        break;
    case 2:
        m_notice.write(text);
        break;
    case 3:
    case 6:
        m_info.write(text);
        break;
    case 4:
        m_error.write(text);
        break;
    case 5:
        m_extra.write(text);
        break;
    }
}

int CSensorAdapter::receive(void *data)
{
    int time = navTime();
    int difference = time - m_lastTime;
    if (difference > 100)
        navTrace(&m_debug, s_time, difference * 10);
    m_lastTime = time;
    int amount = getQueueSize();
    if (m_queueSize > 0) {
        if (amount == 0) {
            navTrace(&m_info, s_queue, m_queueSize, m_queuePercent, (time - m_queueTime) * 0.01f);
            m_queueSize = 0;
            m_queuePercent = 0;
            m_queueTime = 0;
        } else if (amount > m_queueSize) {
            m_queueSize = amount;
            m_queuePercent = getQueuePercent();
        }
    } else if (amount > 50) {
        m_queueSize = amount;
        m_queuePercent = getQueuePercent();
        m_queueTime = time;
    }
    int length = readQueue(data);
    if (length < 0) {
        navTrace(&m_error, s_readError);
        length = 0;
    }
    return length;
}

int CSensorAdapter::poll()
{
    SSensorPacket packet(1, 0);
    packet.m_length = receive(&packet.m_command);
    if (!packet.m_length)
        return 0;
    sendPacket(&packet);
    return 1;
}

void CSensorAdapter::setTunnelExit(const CISPosGeo *position, short isSafe, short heading)
{
    SSensorPacket packet(1, static_cast<UInt16>(m_data.m_time));
    packet.m_command = 26;
    packet.m_length = 20;
    if (!toDegrees(position, &packet.m_x, &packet.m_y)) {
        heading = 90 - heading;
        if (heading < 0)
            heading += 360;
        packet.m_heading = heading;
        packet.m_isSafe = isSafe;
        packet.m_time = static_cast<UInt16>(m_data.m_time);
        sendPacket(&packet);
    }
}

void CSensorAdapter::setPosition(const CISPosGeo *position, short heading)
{
    if (position->m_x || position->m_y) {
        int x;
        int y;
        if (!toDegrees(position, &x, &y)) {
            heading = 90 - heading;
            if (heading < 0)
                heading += 360;
            setSensorPosition(x, y, heading);
        }
    }
}

void CSensorAdapter::setData(const SSensorData *data)
{
    if (hasStorage) {
        setupStorage(&m_storage);
        setFilter(&m_filter, &m_storage);
    }
    memcpy(&m_data, data, sizeof(m_data));
    fromDegrees(static_cast<int>(data->m_x * 100000.0f), static_cast<int>(data->m_y * 100000.0f), &m_position);
    if (data->m_direction > 0)
        m_isBackward = 0;
    else if (data->m_direction < 0)
        m_isBackward = 1;
    m_dataAmount++;
    m_dataCallback.call(data);
    if (static_cast<UInt16>(data->m_time) - static_cast<UInt16>(m_dataTime) > 100) {
        m_dataTime = data->m_time;
        float heading = 90.0f - data->m_heading;
        if (heading < 0.0f)
            heading += 360.0f;
        sendTrigger(triggerPort(28), heading);
        sendTrigger(triggerPort(27), static_cast<int>(data->m_72));
        sendTrigger(triggerPort(26), static_cast<int>(data->m_76));
        sendTrigger(triggerPort(24), data->m_speed);
    }
}

void CSensorAdapter::process(const SSensorMessage *message)
{
    switch (message->m_id) {
    case 1:
        setData(&message->m_data);
        break;
    case 2:
        setState(&message->m_state);
        break;
    case 3:
        setValue3(message->m_value);
        break;
    case 4:
        setWheels(&message->m_wheels);
        break;
    case 5:
        setRates(reinterpret_cast<const SSensorRates *>(&message->m_data));
        break;
    case 6:
        setValue6(message->m_value);
        break;
    case 7:
        setValue7(message->m_value);
        break;
    case 8:
        setActive();
        break;
    case 9:
        setValue9(message->m_short);
        break;
    case 10:
        setInactive();
        break;
    case 12:
        trigger();
        break;
    }
}

void CSensorAdapter::getMounting(SMounting *mounting)
{
    memset(mounting, 0, sizeof(*mounting));
    const short *values = reinterpret_cast<const short *>(reinterpret_cast<const char *>(this) + 1448);
    mounting->m_14 = values[358];
    mounting->m_12 = values[359];
    mounting->m_16 = values[357];
    readMounting(reinterpret_cast<char *>(this) + 1160, mounting);
}
