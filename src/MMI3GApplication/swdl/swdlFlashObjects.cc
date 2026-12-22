/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CSwdlTargetC1Ev=0x086df220 _ZN11CSwdlTargetC2Ev=0x086df27c _ZN11CSwdlTargetC1ERK12CASWDLStringiii=0x086df2d8 _ZTV11CSwdlTarget=0x095cdd18 _ZN15CSwdlFlashEventC1ERKS_=0x086eb6c4 _ZTV15CSwdlFlashEvent=0x095ceda8 _ZN12CSwdlSectorsC1ERKS_=0x080bbb08 _ZN12CSwdlSectorsD1Ev=0x080bbb74 _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN11CFormatTextC1ERK9CHBStringiic=0x08c56fbc _ZN11CFormatTextD1Ev=0x08c57098 */
#include "CASWDLString.h"
#include "libcImports.h"

#pragma interface

class CSwdlTarget {
public:
    CSwdlTarget();
    CSwdlTarget(const CASWDLString &name, int kind, int unit, int size);
    virtual int open();

    CASWDLString m_name;
    char m_kind;
    int m_unit;
    int m_size;
    int m_1c;
    int m_20;
    CASWDLString m_source;
    CASWDLString m_version;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
};

CSwdlTarget::CSwdlTarget()
    : m_kind(0), m_unit(0), m_size(0), m_1c(0), m_20(0), m_3c(2), m_40(2), m_44(2), m_48(0), m_4c(0)
{
}

CSwdlTarget::CSwdlTarget(const CASWDLString &name, int kind, int unit, int size)
    : m_name(name), m_kind(kind), m_unit(unit), m_size(size), m_1c(0), m_20(0), m_3c(2), m_40(2), m_44(2), m_48(0),
      m_4c(1)
{
}

class CSwdlSectors {
public:
    CSwdlSectors(const CSwdlSectors &sectors);
    int m_count;
    int m_capacity;
    int *m_data;
    int m_grow;
};

extern const char s_flashWorker[] __asm__("s_095cedf0");

class CSwdlFlashEvent {
public:
    CSwdlFlashEvent(const CSwdlFlashEvent &event);
    virtual void run();

    int m_4;
    int m_8;
    void *m_target;
    int m_10;
    int m_14;
    CSwdlSectors m_sectors;
};

CSwdlFlashEvent::CSwdlFlashEvent(const CSwdlFlashEvent &event)
    : m_4(event.m_4), m_8(event.m_8), m_target(event.m_target), m_10(event.m_10), m_14(event.m_14),
      m_sectors(event.m_sectors)
{
    if (!m_target)
        hbAssertFailed(419, s_flashWorker);
}

class CFormatText {
public:
    CFormatText(const CHBString &format, int from, int to, char mark);
    ~CFormatText();
    int write(const CHBString &text) __asm__("FUN_08c57820");
    char m_data[48];
};

CHBString messageFormat(const void *message) __asm__("FUN_086237c8");

int writeMessage(const CHBString &text, const void *message) __asm__("FUN_086e4294");
int writeMessage(const CHBString &text, const void *message)
{
    CFormatText format(messageFormat(message), 0, 0, 63);
    return format.write(text);
}

struct CSwdlIdList {
    void resize(int count) __asm__("FUN_0807db4c");
    int m_0;
    struct Items {
        int append(int id) __asm__("FUN_080ee4d2");
    } m_items;
};

struct CSwdlArchive {
    int count() __asm__("FUN_0866c7fc");
    int id(int index) __asm__("FUN_086e4374");
    void putByte(const char &value) __asm__("FUN_0866e008");
    CHBString *text() __asm__("FUN_086e4128");
};

int readIds(CSwdlIdList &list, CSwdlArchive &archive) __asm__("FUN_086e438c");
int readIds(CSwdlIdList &list, CSwdlArchive &archive)
{
    int count = archive.count();
    list.resize(count);
    for (int i = 0; i < count; i++)
        list.m_items.append(archive.id(i));
    return 1;
}

struct CSwdlBlob {
    const char *data() const __asm__("FUN_0807d964");
    int m_0[4];
    int m_size;
};

void appendSize(CHBString *text, int size) __asm__("FUN_0837d6bc");

int writeBlob(const CSwdlBlob &blob, CSwdlArchive &archive) __asm__("FUN_086e43f0");
int writeBlob(const CSwdlBlob &blob, CSwdlArchive &archive)
{
    const char *data = blob.data();
    int size = blob.m_size;
    appendSize(archive.text(), size);
    for (int i = 0; i < size; i++) {
        char value = data[i];
        archive.putByte(value);
    }
    return 1;
}

struct CSwdlGeometry {
    unsigned sectorSize() const __asm__("FUN_086de1e4");
};

struct CSwdlFlash {
    int m_0[22];
    CSwdlGeometry m_geometry;
    int sectorCount(unsigned size) __asm__("FUN_086eb300");
};

int CSwdlFlash::sectorCount(unsigned size)
{
    int sectors = size / m_geometry.sectorSize();
    unsigned sectorSize = m_geometry.sectorSize();
    return sectors + (size != size / sectorSize * sectorSize);
}

struct CSwdlImage {
    int m_0;
    char *m_data;
    int m_8[3];
    int m_owned;
    void release()
    {
        if (m_owned && m_data) {
            delete[] m_data;
            m_data = 0;
        }
    }
};

extern CSwdlImage *s_currentImage __asm__("d_09a3950c");

void deleteImage(CSwdlImage *image) __asm__("FUN_086e2458");
void deleteImage(CSwdlImage *image)
{
    if (image) {
        if (image == s_currentImage)
            s_currentImage = 0;
        image->release();
        if (image)
            ::operator delete(image);
    }
}

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();

    void *m_vtable;
    void *m_mutex;
};

extern char s_flashDeviceMutex[] __asm__("d_09cf5908");
CASWDLString fileName(const void *entry) __asm__("FUN_086ec2c8");

struct CSwdlOpenFiles {
    int find(const CASWDLString &name) __asm__("FUN_086ec808");
    void remove(int from, int to) __asm__("FUN_086ece34");
};

struct CSwdlFileTable {
    int m_0;
    CSwdlOpenFiles m_files;
    void close(const void *entry) __asm__("FUN_086eceac");
};

void CSwdlFileTable::close(const void *entry)
{
    CSwdlDeviceLock lock(s_flashDeviceMutex);
    CASWDLString name = fileName(entry);
    int index = m_files.find(name);
    if (index != -1)
        m_files.remove(index, index);
}
