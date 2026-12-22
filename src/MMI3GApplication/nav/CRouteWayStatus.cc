/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CRouteStatusFlagsC1Ev=0x08218f4c */
class CRouteStatusFlags {
public:
    CRouteStatusFlags();
    CRouteStatusFlags(const CRouteStatusFlags &flags);
    void set(int flag) __asm__("FUN_08218f64");

private:
    unsigned int m_flags;
};

class CRouteWayReader {
public:
    int isReady() __asm__("FUN_08228bac");
    int hasMore() __asm__("FUN_08228d22");
    int isValid() __asm__("FUN_08228ad4");

private:
    int m_values[53];
};

class CRouteWayStatus {
public:
    CRouteStatusFlags update() __asm__("FUN_0822be44");
    void finish() __asm__("FUN_08217b98");
    int isActive() __asm__("FUN_0822be04");

private:
    int m_values[16];
    CRouteWayReader m_reader;
    int m_isFinished;
};

CRouteStatusFlags CRouteWayStatus::update()
{
    CRouteStatusFlags flags;
    if (m_isFinished) {
        flags.set(16);
        finish();
        m_isFinished = 0;
    } else if (isActive() && m_reader.isReady()) {
        if (!m_reader.hasMore()) {
            flags.set(16);
            finish();
        } else {
            flags.set(128);
            flags.set(32);
            flags.set(8);
            if (!m_reader.isValid())
                flags.set(64);
        }
    }
    return flags;
}
