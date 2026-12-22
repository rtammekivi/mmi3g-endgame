/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0807e79c */

struct SGMapRequestRange {
    SGMapRequestRange(long long range) : m_range(range) {}

    long long m_range;
};

class CGMapScreenRequests {
public:
    void request(int id, int mode, const SGMapRequestRange &range, int first, int second, int third, int fourth, int fifth)
        __asm__("FUN_08d2bd24");
};

class CGMapScreenClient {
public:
    void request(const int &id, const int &mode) __asm__("FUN_08122898");

private:
    char m_client[756];
    CGMapScreenRequests *m_requests;
};

void CGMapScreenClient::request(const int &id, const int &mode)
{
    CGMapScreenRequests *requests = m_requests;
    requests->request(id, mode, SGMapRequestRange(0), 0, 0, 0, 0, 0);
}

class CGMapMessageBuffer {
public:
    void release() __asm__("FUN_08124b30");

private:
    int m_size;
    int m_capacity;
    char *m_data;
};

void CGMapMessageBuffer::release()
{
    delete[] m_data;
    m_data = 0;
}

struct SGMapScrollPoint {
    SGMapScrollPoint &operator=(const SGMapScrollPoint &point)
    {
        m_x = point.m_x;
        m_y = point.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct SGMapScrollMessage {
    char m_header[888];
    SGMapScrollPoint m_point;
};

class CGMapScrollClient {
public:
    void scroll(const SGMapScrollPoint &point) __asm__("FUN_08d2bce8");

private:
    SGMapScrollMessage *createMessage(int id) __asm__("FUN_08d2aea4");
    void post(SGMapScrollMessage *message) __asm__("FUN_08093164");
};

void CGMapScrollClient::scroll(const SGMapScrollPoint &point)
{
    SGMapScrollMessage *message = createMessage(59);
    message->m_point = point;
    post(message);
}
