/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CNdlContext {
public:
    bool isValid() __asm__("FUN_0823422c");

    int m_values[12];
    int m_timeOffset;
};

class CNdlTime {
public:
    int getTime() __asm__("FUN_08234564");
    CNdlContext *getContext() __asm__("FUN_082343d4");

private:
    int m_values[275];
    int m_isActive;
};

int getSystemTime() __asm__("FUN_08ea3de0");

int CNdlTime::getTime()
{
    int time = getSystemTime();
    if (m_isActive) {
        CNdlContext *context = getContext();
        if (context && context->isValid())
            time = (time + context->m_timeOffset) & 0x7fffffff;
    }
    return time;
}
