/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
enum { QUEUE_NONE = 0x7fff };

class CHBWorkerAddress {
public:
    bool operator==(const CHBWorkerAddress &other) const __asm__("FUN_08072604");
    void set(unsigned short queueId, int id) __asm__("FUN_08072668");

private:
    int m_id;
    unsigned short m_queueId;
};

class CHBProcessAddress {
public:
    bool operator==(const CHBProcessAddress &other) const __asm__("FUN_08073cb0");

private:
    int m_id;
    unsigned short m_queueId;
};

bool CHBWorkerAddress::operator==(const CHBWorkerAddress &other) const
{
    return m_queueId == other.m_queueId && m_id == other.m_id;
}

void CHBWorkerAddress::set(unsigned short queueId, int id)
{
    m_queueId = queueId;
    m_id = id;
    if (queueId == QUEUE_NONE)
        m_id = -1;
    if (id < 0)
        m_queueId = QUEUE_NONE;
}

bool CHBProcessAddress::operator==(const CHBProcessAddress &other) const
{
    return m_queueId == other.m_queueId && m_id == other.m_id;
}
