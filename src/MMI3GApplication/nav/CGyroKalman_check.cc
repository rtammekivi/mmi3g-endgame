/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

int navTracer() __asm__("FUN_09374d28");
void navTrace(int tracer, int level, const char *format, ...) __asm__("FUN_08ede47c");

extern const char s_09a1bb80[];
extern const char s_09a1bbb4[];
extern const char s_09a1bbe0[];

inline int isInfinite(int bits)
{
    return bits == 0x7f800000 || bits == (int)0xff800000;
}

inline int isIllegal(const float &value)
{
    int bits = *(const int *)&value;
    return ((bits & 0x7f800000) == 0x7f800000 && (bits & 0x7fffff) != 0) || isInfinite(bits);
}

class CGyroKalman {
public:
    void check() __asm__("FUN_0937d00c");

private:
    enum { Running = 2, StateSize = 6 };

    void reset(int isInitial) __asm__("FUN_0937c6c0");

    int m_0;
    float m_covariance[StateSize][StateSize];
    int m_148[127];
    int m_state;
    int m_660[66];
    float m_offset;
    float m_scale;
    float m_drift;
    int m_936[3];
    float m_heading;
    int m_952[12];
    float m_innovation;
};

void CGyroKalman::check()
{
    if (m_state != Running)
        return;
    if (isIllegal(m_innovation)) {
        navTrace(navTracer(), 4, s_09a1bb80, m_innovation);
        reset(0);
    } else if (isIllegal(m_heading) || isIllegal(m_scale) || isIllegal(m_offset) || isIllegal(m_drift)) {
        navTrace(navTracer(), 4, s_09a1bbb4);
        reset(0);
    }
    for (int i = 0; i < StateSize; i++) {
        if (m_covariance[i][i] < 0) {
            navTrace(navTracer(), 4, s_09a1bbe0);
            reset(0);
        }
    }
}
