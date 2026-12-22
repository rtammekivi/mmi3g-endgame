/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CJobResultC1Ei=0x0822f8f4 */
class CJobResult {
public:
    CJobResult(int id) __asm__("FUN_0822f8f4");

    int m_value;
    int m_id;
    int m_valid;
};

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
