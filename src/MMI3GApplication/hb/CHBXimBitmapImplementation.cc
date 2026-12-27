/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZNK14CHBCreatorListIPFP14CHBAlphaStreamP26CHBXimBitmapImplementationS1_EE2atEi=0x0806baf8 _ZN20CHBMaskedAlphaStreamC1EP14CHBAlphaStream=0x09242b94 memset=0x0804b7cc _ZNK14CHBCreatorListIPFP14CHBAlphaStreamP26CHBXimBitmapImplementationEE2atEi=0x0806baf8 _ZNK14CHBCreatorListIPFP14CHBColorStreamP26CHBXimBitmapImplementationEE2atEi=0x0806baf8 _ZN23CHBBitmapImplementationC2Ev=0x08c83810 _ZN23CHBBitmapImplementationC2ERKS_=0x08c83878 _ZTV26CHBXimBitmapImplementation=0x099f0258 _ZN26CHBXimBitmapImplementationC1ERKS_=0x09242c04 _ZN26CHBXimBitmapImplementationC1ERK12CHBXimHeader=0x09242f94 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN17CHBMutexSemaphore4lockEv=0x0807c6b4 _ZN17CHBMutexSemaphore6unlockEv=0x0807c6cc */
#include "CHBXimBitmapImplementation.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
extern "C" void *memset(void *data, int value, size_t size);
const int *ximValue(const void *data) __asm__("FUN_09244a18");
const unsigned short *ximId(const void *data) __asm__("FUN_09244a32");

class CHBMutexSemaphore {
public:
    void lock();
    void unlock();
};

class CHBMutexLock {
public:
    CHBMutexLock(CHBMutexSemaphore &mutex) : m_mutex(&mutex) { m_mutex->lock(); }
    ~CHBMutexLock() { m_mutex->unlock(); }

private:
    CHBMutexSemaphore *m_mutex;
};

template <class T>
struct CHBCreatorList {
    int count() const { return m_count; }
    T const &at(int index) const;

    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
};

typedef CHBAlphaStream *(*CreateMask)(CHBXimBitmapImplementation *bitmap);
typedef CHBAlphaStream *(*CreateAlpha)(CHBXimBitmapImplementation *bitmap, CHBAlphaStream *mask);
typedef CHBColorStream *(*CreateColor)(CHBXimBitmapImplementation *bitmap);

extern CHBMutexSemaphore creatorMutex __asm__("d_09d836e0");
extern CHBCreatorList<CreateMask> maskCreators __asm__("d_09d836b0");
extern CHBCreatorList<CreateAlpha> alphaCreators __asm__("d_09d836c0");
extern CHBCreatorList<CreateColor> colorCreators __asm__("d_09d836d0");
extern const CHBTraceInfo traceScanAdditionalData __asm__("d_09d836e8");
extern const char sInvalidAdditionalData[] __asm__("s_099f029c");
extern const CHBTraceInfo traceCreateMaskStream __asm__("d_09d836f4");
extern const CHBTraceInfo traceCreateAlphaStream __asm__("d_09d83700");
extern const CHBTraceInfo traceCreateColorStream __asm__("d_09d8370c");
extern const char sNoMaskStreamDriverFound[] __asm__("s_099f02c4");
extern const char sNoAlphaStreamDriverFound[] __asm__("s_099f02e0");
extern const char sNoColorStreamDriverFound[] __asm__("s_099f0300");
extern const int compressionIds[] __asm__("d_099f0470");
extern const int color32Types[] __asm__("d_099f047c");
extern const int color16Types[] __asm__("d_099f0488");
extern const int color8Types[] __asm__("d_099f0494");
extern const int alpha8Ids[] __asm__("d_099f04a0");
extern const int alpha8Types[] __asm__("d_099f04ac");
extern const int alpha4Ids[] __asm__("d_099f04b8");
extern const int alpha4Types[] __asm__("d_099f04c4");

int lookUp(int count, const int *ids, const int *types, int id) __asm__("FUN_09242dec");

int lookUp(int count, const int *ids, const int *types, int id)
{
    int type = 1;
    if ((ids && types) + 0) {
        while (count) {
            count--;
            if (ids[count] == id) {
                type = types[count];
                count = 0;
            }
        }
    }
    return type;
}

CHBXimBitmapImplementation::CHBXimBitmapImplementation(const CHBXimBitmapImplementation &other)
    : CHBBitmapImplementation(other), m_id(other.m_id), m_kind(other.m_kind), m_depth(other.m_depth), m_flags(other.m_flags), m_compression(other.m_compression),
      m_color(other.m_color), m_alphaDepth(other.m_alphaDepth), m_alphaCompression(other.m_alphaCompression), m_alpha(other.m_alpha),
      m_maskCompression(other.m_maskCompression), m_mask(other.m_mask), m_additionalData(other.m_additionalData)
{
}

CHBXimBitmapImplementation::CHBXimBitmapImplementation(const CHBXimHeader &header)
    : m_id(header.m_id), m_kind(header.m_kind), m_depth(header.m_depth), m_flags(header.m_flags), m_compression(header.m_compression),
      m_color(header.m_color), m_alphaDepth(header.m_alphaDepth), m_alphaCompression(header.m_alphaCompression), m_alpha(header.m_alpha),
      m_maskCompression(header.m_maskCompression), m_mask(header.m_mask), m_additionalData(header.m_additionalData)
{
    setSize(header.m_width, header.m_height);
    scanAdditionalData();
}

int CHBXimBitmapImplementation::pixelFormat() const
{
    int format = 0;
    if (m_color) {
        switch (m_kind) {
        case 0:
            format = (m_flags & 1) ? 3 : 2;
            break;
        case 1:
            if (m_depth == 8)
                format = 6;
            else if (m_depth == 4)
                format = 5;
            break;
        case 2:
            if (m_depth == 8)
                format = 8;
            else if (m_depth == 4)
                format = 7;
            break;
        }
    }
    return format;
}

void CHBXimBitmapImplementation::setSize(int width, int height)
{
    m_size = CHBBitmapSize(width, height);
    setFormat(pixelFormat(), m_depth);
    if (m_alpha)
        setAlpha(256, 0, 255);
    else if (m_mask)
        setAlpha(2, 0, 255);
}

int CHBXimBitmapImplementation::colorStreamType() const
{
    int type = 0;
    if (m_color) {
        if (m_depth > 16)
            type = lookUp(3, compressionIds, color32Types, m_compression);
        else if (m_depth > 8)
            type = lookUp(3, compressionIds, color16Types, m_compression);
        else
            type = lookUp(3, compressionIds, color8Types, m_compression);
    }
    return type;
}

int CHBXimBitmapImplementation::alphaStreamType() const
{
    int type = 0;
    if (m_alpha) {
        if (m_alphaDepth > 4)
            type = lookUp(3, alpha8Ids, alpha8Types, m_alphaCompression);
        else
            type = lookUp(3, alpha4Ids, alpha4Types, m_alphaCompression);
    }
    return type;
}

void CHBXimBitmapImplementation::scanAdditionalData()
{
    CHBTrace trace(&traceScanAdditionalData);
    const unsigned *data = m_additionalData;
    if (data) {
        unsigned rest = *data;
        data++;
        const unsigned *entry = data;
        while (rest) {
            unsigned id = entry[0];
            unsigned size = entry[1];
            if (((id == 0) | (size <= 3)) != 0) {
                trace.warning(sInvalidAdditionalData);
                break;
            }
            processAdditionalData(id, size - 4, entry + 2);
            entry += size / 4;
            rest -= size;
        }
    }
}

CHBXimBitmapImplementation *CHBXimBitmapImplementation::create(const void *data)
{
    CHBXimBitmapImplementation *bitmap = 0;
    if (data) {
        const unsigned short *ids = ximId(data);
        const int *values = ximValue(data);
        const int id = *values;
        if (id == 0x58494d32) {
            CHBXimHeader header;
            memset(&header, 0, sizeof(header));
            header.m_id = id;
            header.m_width = ids[4];
            header.m_height = ids[5];
            int color = values[3];
            int alpha = values[4];
            int mask = values[5];
            int additional = values[6];
            if (color && !(color & 3)) {
                const unsigned char *part = (const unsigned char *)data + color + 4;
                header.m_kind = *part++;
                header.m_depth = *part++;
                header.m_flags = *part++;
                header.m_compression = *part++;
                header.m_color = ximValue(part);
            }
            if (alpha && !(alpha & 3)) {
                const unsigned char *part = (const unsigned char *)data + alpha + 4;
                header.m_alphaDepth = *part++;
                header.m_alphaCompression = *part;
                part += 3;
                header.m_alpha = ximValue(part);
            }
            if (mask && !(mask & 3)) {
                const unsigned char *part = (const unsigned char *)data + mask + 4;
                header.m_maskCompression = *part;
                part += 4;
                header.m_mask = ximValue(part);
            }
            if (additional && !(additional & 3))
                header.m_additionalData = (const unsigned *)ximValue((const char *)data + additional);
            bitmap = new CHBXimBitmapImplementation(header);
        }
    }
    return bitmap;
}

CHBAlphaStream *CHBXimBitmapImplementation::createMaskStream()
{
    CHBAlphaStream *stream = 0;
    CHBTrace trace(&traceCreateMaskStream);
    if (m_mask) {
        CHBMutexLock lock(creatorMutex);
        int i;
        for (i = 0; i < maskCreators.count(); i++) {
            stream = maskCreators.at(i)(this);
            if (stream)
                i = maskCreators.count();
        }
        if (!stream)
            trace.warning(sNoMaskStreamDriverFound);
    }
    return stream;
}

CHBAlphaStream *CHBXimBitmapImplementation::createAlphaStream()
{
    CHBAlphaStream *stream = 0;
    CHBTrace trace(&traceCreateAlphaStream);
    CHBAlphaStream *mask = createMaskStream();
    if (m_alpha) {
        CHBMutexLock lock(creatorMutex);
        for (int i = 0; i < alphaCreators.count(); i++) {
            stream = alphaCreators.at(i)(this, mask);
            if (stream) {
                i = alphaCreators.count();
                mask = 0;
            }
        }
        if (!stream)
            trace.warning(sNoAlphaStreamDriverFound);
    } else if (mask) {
        stream = new CHBMaskedAlphaStream(mask);
        mask = 0;
    }
    delete mask;
    return stream;
}

CHBColorStream *CHBXimBitmapImplementation::createColorStream()
{
    CHBColorStream *stream = 0;
    CHBTrace trace(&traceCreateColorStream);
    if (m_color) {
        CHBMutexLock lock(creatorMutex);
        for (int i = 0; i < colorCreators.count(); i++) {
            stream = colorCreators.at(i)(this);
            if (stream)
                i = colorCreators.count();
        }
        if (!stream)
            trace.warning(sNoColorStreamDriverFound);
    }
    return stream;
}
