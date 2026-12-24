/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
class CStreamData {
public:
    CStreamData &operator=(const CStreamData &other) __asm__("FUN_09391236");
    const char *getStart() const __asm__("FUN_09391250");
    const char *getEnd() const __asm__("FUN_09391260");
    int init(const char *start, const char *end) __asm__("FUN_093912d0");

private:
    const char *m_position;
    const char *m_start;
    const char *m_end;
};

class CPageSection {
public:
    int getBody(CStreamData *body) const __asm__("FUN_0938e8b4");

private:
    enum { HeadSize = 20, TailSize = 4 };

    int m_0;
    CStreamData m_stream;
};

class CDirectorySection {
public:
    int getBody(CStreamData *body) const __asm__("FUN_0938ea00");

private:
    enum { HeadSize = 12 };

    int m_0;
    CStreamData m_stream;
};

int CPageSection::getBody(CStreamData *body) const
{
    *body = m_stream;
    const char *start = m_stream.getStart() + HeadSize;
    const char *end = m_stream.getEnd() - TailSize;
    return body->init(start, end);
}

int CDirectorySection::getBody(CStreamData *body) const
{
    *body = m_stream;
    const char *start = m_stream.getStart() + HeadSize;
    const char *end = m_stream.getEnd();
    return body->init(start, end);
}
