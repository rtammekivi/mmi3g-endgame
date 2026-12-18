/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct Status {
    char header[56];
    struct Mechanical {
        char data[0x10c];
    } mechanical;
    struct Disc {
        char data[0x17c];
    } disc;
    int door;
};

struct Entry08062c2c;

struct Handler {
    char m_0[16];
    char m_list[36];
    Status m_status;
    int m_requested[3];

    int requestIndex() __asm__("FUN_080716e4");
    Status *createReply(const Entry08062c2c *e) __asm__("FUN_08062b38");
    void sendReply(int index, Status *reply) __asm__("FUN_08071628");
    void requestAttribute(unsigned id) __asm__("FUN_08062d10");
};

const Entry08062c2c *entryAt(char *list, int i) __asm__("FUN_08062cfc");

void Handler::requestAttribute(unsigned id)
{
    int i;
    switch (id) {
    case 0xc0000000: {
        m_requested[0] = 2;
        i = requestIndex();
        if (i < 0)
            return;
        Status *reply = createReply(entryAt(m_list, i));
        reply->mechanical = m_status.mechanical;
        sendReply(i, reply);
        break;
    }
    case 0xc0000001: {
        m_requested[1] = 2;
        i = requestIndex();
        if (i < 0)
            return;
        Status *reply = createReply(entryAt(m_list, i));
        reply->disc = m_status.disc;
        sendReply(i, reply);
        break;
    }
    case 0xc0000002: {
        m_requested[2] = 2;
        i = requestIndex();
        if (i < 0)
            return;
        Status *reply = createReply(entryAt(m_list, i));
        {
            int o = 0x2f4;
            int d = o - 52;
            *(int *)((char *)reply + d) = *(int *)((char *)this + o);
        }
        sendReply(i, reply);
        break;
    }
    }
}
