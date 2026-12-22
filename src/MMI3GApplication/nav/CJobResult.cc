/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CJobResultC1Em=0x0822f8f4 memset=0x0804b7cc */
extern "C" void *memset(void *data, int value, unsigned int size);

int getJobIndex(int id) __asm__("FUN_08ed05d0");

class CJobResult {
public:
    CJobResult(unsigned long id);

    int m_value;
    int m_id;
    int m_valid;
    int m_index;
    char m_text[24];
};

CJobResult::CJobResult(unsigned long id) : m_value(0), m_id(-1), m_valid(0), m_index(0)
{
    memset(m_text, 0, sizeof(m_text));
    if (id - 65 <= 49) {
        m_index = getJobIndex(id) - 1;
        if (m_index > 0)
            m_id = id;
        else
            m_index = 0;
    }
}

class CTrailJob {
public:
    CJobResult getFailedResult() __asm__("FUN_0822f9c0");
    CJobResult getResult() __asm__("FUN_0822f9e8");
    int getTrail() __asm__("FUN_0822ed9e");

private:
    void *m_vtable;
    int m_id;
};

CJobResult CTrailJob::getFailedResult()
{
    CJobResult result(m_id);
    result.m_value = 0;
    result.m_valid = 0;
    return result;
}

CJobResult CTrailJob::getResult()
{
    CJobResult result(m_id);
    result.m_value = getTrail();
    result.m_valid = 1;
    return result;
}
