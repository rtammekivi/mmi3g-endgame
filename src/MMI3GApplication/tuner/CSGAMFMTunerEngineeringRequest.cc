/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CSGClient;

class CSGAMFMTunerEngineeringRequest {
public:
    void setTuner(const unsigned char &tuner) { m_tuner = tuner; }
    void setFrequency(const int &frequency) { m_frequency = frequency; }

private:
    int m_0[4];
    unsigned char m_tuner;
    int m_frequency;
};

class CSGAMFMTunerEngineeringRequestMessage {
public:
    CSGAMFMTunerEngineeringRequest &data() { return m_data; }
    void setSequence(int sequence) { m_sequence = sequence; }

private:
    char m_0[52];
    int m_sequence;
    CSGAMFMTunerEngineeringRequest m_data;
};

class CSGAMFMTunerEngineering {
public:
    int requestSetFrequency(CSGClient *client, unsigned char tuner, int frequency) __asm__("FUN_08fae470");

private:
    void track(unsigned response, int sequence, CSGClient *client) __asm__("FUN_08094130");
    void send(CSGAMFMTunerEngineeringRequestMessage *message) __asm__("FUN_08093164");
    CSGAMFMTunerEngineeringRequestMessage *createRequest(int kind) __asm__("FUN_08fae2cc");

    char m_0[16];
    int m_sequence;
};

int CSGAMFMTunerEngineering::requestSetFrequency(CSGClient *client, unsigned char tuner, int frequency)
{
    track(0x80000004, ++m_sequence, client);
    CSGAMFMTunerEngineeringRequestMessage *message = createRequest(9);
    message->data().setTuner(tuner);
    message->data().setFrequency(frequency);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}
