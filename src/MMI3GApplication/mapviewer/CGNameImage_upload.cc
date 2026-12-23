/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN14CGImageContextC1ERK11CGNameImageiiiiii=0x092446ec _ZN14CGImageContextD1Ev=0x092445f8 _ZN11CGPixelLockC2Ev=0x09244838 _ZN15CGPixelReadLockD1Ev=0x09244980 _ZN16CGPixelWriteLockD1Ev=0x092449cc _ZTV15CGPixelReadLock=0x099f05c8 _ZTV16CGPixelWriteLock=0x099f05d8 */
#pragma interface "CGNameImage_upload.cc"

extern "C" int pthread_mutex_lock(void *mutex);
extern "C" int pthread_mutex_unlock(void *mutex);
extern "C" void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format,
                             int type, const void *pixels) __asm__("FUN_080490f8");

enum { GL_TEXTURE_2D = 0xde1, GL_RGBA = 0x1908, GL_UNSIGNED_BYTE = 0x1401 };

class CGGMemTracker {
public:
    void allocTexImage2D(int level, int internalFormat, int width, int height, int border, int type) __asm__("FUN_08cf8be8");
};

extern CGGMemTracker memoryTracker __asm__("d_09d0b444");
extern int pixelMutex[2] __asm__("d_09d0ce28");
extern unsigned char *pixelBuffer __asm__("d_09a5af8c");
extern unsigned pixelBufferSize __asm__("d_09a5af90");

struct CGNameBitmap {
    int m_0[3];
    int m_width;
    int m_height;
};

class CGNameImage {
public:
    void upload(int color) __asm__("FUN_08d201e4");

private:
    enum { BytesPerPixel = 4 };

    void convert(int count, unsigned char **pixels, int color) __asm__("FUN_08d1e94c");

    int height() const { return m_bitmap->m_height; }

    CGNameBitmap *m_bitmap;
};

class CGImageContext {
public:
    CGImageContext(const CGNameImage &image, int x, int y, int width, int height, int isReadable, int isWritable);
    ~CGImageContext();

private:
    int m_data[7];
};

class CGPixelLock {
public:
    CGPixelLock();
    virtual ~CGPixelLock();

private:
    int m_data[4];
};

class CGPixelReadLock : public CGPixelLock {
public:
    CGPixelReadLock() : m_pixels(0) {}
    virtual ~CGPixelReadLock();

private:
    const void *m_pixels;
};

class CGPixelWriteLock : public CGPixelLock {
public:
    CGPixelWriteLock() : m_pixels(0) {}
    virtual ~CGPixelWriteLock();

private:
    void *m_pixels;
};

void CGNameImage::upload(int color)
{
    pthread_mutex_lock(pixelMutex);
    unsigned size = m_bitmap->m_width * m_bitmap->m_height * BytesPerPixel;
    if (size > pixelBufferSize) {
        if (pixelBuffer) {
            delete[] pixelBuffer;
            pixelBuffer = 0;
        }
        pixelBufferSize = size;
        pixelBuffer = new unsigned char[size];
        if (!pixelBuffer)
            pixelBufferSize = 0;
    }
    unsigned char *buffer = pixelBuffer;
    if (buffer) {
        CGImageContext context(*this, 0, 0, 0, height(), 1, 1);
        CGPixelReadLock source;
        CGPixelWriteLock target;
        unsigned char *pixels[1];
        pixels[0] = buffer;
        convert(1, pixels, color);
        memoryTracker.allocTexImage2D(0, GL_RGBA, m_bitmap->m_width, m_bitmap->m_height, 0, GL_UNSIGNED_BYTE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_bitmap->m_width, m_bitmap->m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                     pixels[0]);
    }
    pthread_mutex_unlock(pixelMutex);
}
