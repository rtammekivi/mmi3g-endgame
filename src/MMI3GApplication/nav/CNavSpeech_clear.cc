/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0807e79c */
class ISpeechEngine {
public:
    virtual void v0();
    virtual void release();
};

class CNavSpeech {
public:
    void clear() __asm__("FUN_08e5abcc");

private:
    char m_0[24];
    ISpeechEngine *m_engine;
    char *m_buffer;
};

void shutDownNavSpeech() __asm__("FUN_08e5dbac");

void CNavSpeech::clear()
{
    shutDownNavSpeech();
    if (m_engine) {
        m_engine->release();
        m_engine = 0;
        if (m_buffer)
            delete[] m_buffer;
        m_buffer = 0;
    }
}
