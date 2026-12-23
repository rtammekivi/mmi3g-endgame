/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyIPFP16CHBServiceObjectPKhiEEvPT_PKS6_i=0x09244154 _ZN7CHBListIPFP16CHBServiceObjectPKhiEEixEi=0x0924420c _ZN7CHBListIPFP16CHBServiceObjectPKhiEE7squeezeEv=0x092441a4 _ZN19CHBServiceReferenceC1EP16CHBServiceObject=0x08c74eec */
#include "CHBList.h"
#include "CHBServiceReference.h"

typedef CHBServiceObject *(*CHBBitmapFactory)(const unsigned char *data, int length);

template void CHBList<CHBBitmapFactory>::squeeze();

class CHBSharedMutex {
public:
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CHBSharedMutexLock {
public:
    CHBSharedMutexLock(CHBSharedMutex &mutex) : m_mutex(mutex) { m_mutex.lock(); }
    ~CHBSharedMutexLock() { m_mutex.unlock(); }

private:
    CHBSharedMutex &m_mutex;
};

class CHBBitmapDecoder {
public:
    CHBServiceReference decode(const unsigned char *data, int length) __asm__("FUN_09244240");

private:
    CHBList<CHBBitmapFactory> m_factories;
    CHBSharedMutex m_mutex;
};

CHBServiceReference CHBBitmapDecoder::decode(const unsigned char *data, int length)
{
    CHBSharedMutexLock lock(m_mutex);
    CHBServiceObject *bitmap = 0;
    if ((data && length) + 0) {
        for (int i = 0; i < m_factories.count(); i++) {
            bitmap = m_factories[i](data, length);
            if (bitmap)
                i = m_factories.count();
        }
    }
    return CHBServiceReference(bitmap);
}
