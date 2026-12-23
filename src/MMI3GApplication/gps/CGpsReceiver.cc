/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
extern const char fieldDelimiters[] __asm__("s_0986f12c");

class CSentenceReader {
public:
    void setDelimiters(const char *delimiters) __asm__("FUN_08e7d870");
    void setLenient() __asm__("FUN_08e78828");
    void skipField() __asm__("FUN_08e7d9f4");
    int readSeconds() __asm__("FUN_08e7883c");
    int readNumber() __asm__("FUN_08e78850");
    void readValue() __asm__("FUN_08e7887c");
};

struct SGpsQuality {
    int m_0[7];
    int m_source;
    int m_lastSource;
    int m_36[4];
    int m_mode;
    int m_56;
};

class CGpsReceiver {
public:
    void setSource(int source, int time) __asm__("FUN_08e79354");
    void setSource(int source, CSentenceReader &reader) __asm__("FUN_08e793b8");
    void readTimes(CSentenceReader &reader) __asm__("FUN_08e79bac");
    void readSatelliteAmount(CSentenceReader &reader) __asm__("FUN_08e7aab0");
    int readMessage(const unsigned char *message, void *result, int isChecked) __asm__("FUN_08e7bb2c");
    void readSolution(const unsigned char *message) __asm__("FUN_08e7ba90");
    void readAcknowledge(const unsigned char *message) __asm__("FUN_08e7b24c");
    int getSolution(void *result) __asm__("FUN_08e7a7a4");

private:
    int m_0[6];
    short m_lastMessage;
    int m_time;
    int m_32[56];
    int m_256[13];
    int m_satelliteAmount;
    int m_312[22];
    short m_hasTimes;
    int m_firstTime;
    int m_secondTime;
    int m_412[14];
    short m_468;
    short m_message;
    int m_source;
    int m_lastSource;
    int m_480[3];
    int m_kind;
    int m_496;
    int m_repeats;
};

int isChecksumValid(const unsigned char *message) __asm__("FUN_08e7c140");

void CGpsReceiver::setSource(int source, int time)
{
    if ((m_lastSource > 15 || m_source > 15) && source <= 15) {
        if (m_repeats++ > 15)
            m_lastSource = 0;
    } else {
        m_repeats = 0;
        if (time && m_time != time) {
            m_time = time;
            m_lastMessage = m_message;
            m_lastSource = m_source;
        }
        m_source = source;
    }
}

void CGpsReceiver::readTimes(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(15, reader);
    m_hasTimes = 1;
    m_firstTime = reader.readSeconds();
    m_secondTime = reader.readSeconds();
}

void CGpsReceiver::readSatelliteAmount(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(10, 0);
    reader.readNumber();
    reader.readValue();
    m_satelliteAmount = reader.readNumber();
    if (m_satelliteAmount > 12)
        m_satelliteAmount = 12;
    m_468 = 0;
}

int CGpsReceiver::readMessage(const unsigned char *message, void *result, int isChecked)
{
    m_message = *(const short *)message;
    if (isChecked && !isChecksumValid(message))
        return 0;
    if (m_kind != 5)
        m_kind = 5;
    switch (message[2]) {
    case 1:
        readSolution(message);
        return getSolution(result);
    case 10:
        readAcknowledge(message);
        return 0;
    }
    return 0;
}
