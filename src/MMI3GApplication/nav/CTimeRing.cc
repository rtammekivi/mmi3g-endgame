/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CTimeRing {
public:
    int read(unsigned int *count, int *values) __asm__("FUN_082302bc");

private:
    char m_data[0x3e858];
    unsigned int m_count;
    int m_values[10];
    int m_isReady;
};

int CTimeRing::read(unsigned int *count, int *values)
{
    int isReady = 0;
    if (m_count > *count)
        m_count = *count;
    *count = 0;
    if (values) {
        if (m_isReady) {
            memcpy(values, m_values, m_count * sizeof(int));
            *count = m_count;
        }
        isReady = m_isReady;
        m_isReady = 0;
    }
    return isReady;
}
