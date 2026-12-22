/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CNdlFileKeyC1EPKciiitx=0x08237960 _ZN11CNdlFileKeyC1EPKviiitx=0x08237404 _ZN11CNdlFileKeyC1Ev=0x08237300 memcpy=0x08049910 memset=0x0804b7cc */
#include "CNavTrace.h"
#include "CNdlFileKey.h"

extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

CNdlFileKey::CNdlFileKey()
{
    memset(m_key, 0, sizeof(m_key));
    m_first = 0;
    m_second = 0;
    m_third = 0;
    m_type = 0;
    m_size = 0;
    m_isValid = 0;
}

CNdlFileKey::CNdlFileKey(const void *key, int first, int second, int third, unsigned short type, long long size)
{
    memcpy(m_key, key, sizeof(m_key));
    m_first = first;
    m_second = second;
    m_third = third;
    m_type = type;
    m_size = size;
    m_isValid = 1;
}

extern const char s_noFile[] __asm__("s_09426354");

class CNdlFileFinder {
public:
    int init(int mode) __asm__("FUN_08e8bfcc");
    int find(void *key, const char *path) __asm__("FUN_08e8cb34");

private:
    int m_values[13];
};

CNdlFileKey::CNdlFileKey(const char *path, int first, int second, int third, unsigned short type, long long size)
{
    m_first = first;
    m_second = second;
    m_third = third;
    m_type = type;
    m_size = size;
    m_isValid = 0;
    CNdlFileFinder finder;
    if (!finder.init(1)) {
        if (finder.find(m_key, path))
            navTrace(ndlErrorTrace, s_noFile, path);
        else
            m_isValid = 1;
    }
}

int getKeyPosition(const CNdlFileKey *key, int *position) __asm__("FUN_08e8c21c");
int findNdlFile(int unused, const char *path) __asm__("FUN_082379e4");

int findNdlFile(int unused, const char *path)
{
    int position = -1;
    CNdlFileKey key(path, 0, 0, 0, 0, 0);
    if (!key.isValid())
        return -1;
    if (getKeyPosition(&key, &position))
        return -1;
    return position;
}
