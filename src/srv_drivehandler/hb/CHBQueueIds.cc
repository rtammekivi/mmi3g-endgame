/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBQueueOwnerC2Ei=0x08046c40 _ZN16CHBQueueNotifierC1Eitttttt=0x08046c98 */
enum { QUEUE_NONE = 0x7fff, QUEUE_ALL = 0xffff };

class CHBQueueIdList {
public:
    unsigned short &at(int index) __asm__("FUN_08046d10");
    unsigned short &last() __asm__("FUN_08046d44");
    void resize(int count, const unsigned short &fill) __asm__("FUN_08046dcc");
    void append(const unsigned short &id) __asm__("FUN_08047000");

    int m_count;
};

class CHBQueueIds : private CHBQueueIdList {
public:
    bool close(unsigned short &id) __asm__("FUN_08046bf8");
    bool closeAll() __asm__("FUN_08046e38");
    bool add(const unsigned short id) __asm__("FUN_0804701c");
};

class CHBQueueOwner {
public:
    CHBQueueOwner(int id);

private:
    int m_0[3];
};

class CHBQueueNotifier : public CHBQueueOwner {
public:
    CHBQueueNotifier(int id, unsigned short a, unsigned short b, unsigned short c, unsigned short d, unsigned short e,
                     unsigned short f);

private:
    unsigned short m_queueId;
    unsigned short m_14;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_20;
    unsigned short m_22;
    unsigned short m_24;
    unsigned short m_26;
};

bool CHBQueueIds::closeAll()
{
    bool closed = true;
    for (int i = m_count - 1; i != -1; i--) {
        if (!close(at(i)))
            closed = false;
    }
    resize(0, 0);
    return closed;
}

bool CHBQueueIds::add(const unsigned short id)
{
    if (((id != QUEUE_NONE) & (id != QUEUE_ALL)) == 0)
        return false;
    bool added = false;
    {
        append(id);
        if (m_count != 0 && last() == id)
            added = true;
    }
    return added;
}

CHBQueueNotifier::CHBQueueNotifier(int id, unsigned short a, unsigned short b, unsigned short c, unsigned short d,
                                   unsigned short e, unsigned short f)
    : CHBQueueOwner(id)
{
    m_16 = a;
    m_18 = b;
    m_20 = c;
    m_22 = d;
    m_24 = e;
    m_26 = f;
    m_queueId = QUEUE_NONE;
}
