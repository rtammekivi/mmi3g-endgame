/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile[] __asm__("s_099869b8");

struct MapViewerRoadBlockSegment {
    unsigned m_id;
    CHBString m_name;
};

struct MapViewerScreenViewPort {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct MapViewerPoiVisibility {
    int m_category;
    int m_visible;
};

struct MapViewerVisiblePoi {
    unsigned m_category;
    int m_visible;
};

struct MapViewerFlagSetting {
    int m_view;
    int m_flag;
    int m_value;
    int m_enabled;
};

struct MapViewerPoiLocation {
    char m_0[104];
};

struct MapViewerPoi {
    int m_type;
    long long m_id;
    MapViewerPoiLocation m_location;
    MapViewerScreenViewPort m_area;
    CHBString m_name;
};

struct MapViewerRoute {
    MapViewerScreenViewPort m_area;
    unsigned m_id;
    int m_active;
};

struct MapViewerPosition {
    int m_longitude;
    int m_latitude;
};

struct MapViewerViewPort {
    MapViewerPosition m_position;
    short m_rotation;
    int m_view;
};

class CSPHMapViewerSAStream {
public:
    void put(const MapViewerRoadBlockSegment &value) __asm__("FUN_09054fe8");
    void get(MapViewerScreenViewPort &value) __asm__("FUN_09055154");
    void put(const MapViewerScreenViewPort &value) __asm__("FUN_090551e4");
    void get(MapViewerPoiVisibility &value) __asm__("FUN_09055344");
    void put(const MapViewerVisiblePoi &value) __asm__("FUN_090553b8");
    void get(MapViewerFlagSetting &value) __asm__("FUN_09055424");
    void put(const MapViewerPoi &value) __asm__("FUN_090554b8");
    void putArea(const MapViewerScreenViewPort &value) __asm__("FUN_09055594");
    void put(const MapViewerRoute &value) __asm__("FUN_0905561c");
    void put(const MapViewerViewPort &value) __asm__("FUN_0905569c");

private:
    int readInt32() __asm__("FUN_086ffbb4");
    long long readInt64() __asm__("FUN_086ffaec");
    int readBool() __asm__("FUN_086ffcc0");
    void writeInt32(int value) __asm__("FUN_0870018c");
    void writeInt16(short value) __asm__("FUN_08700200");
    void writeInt64(long long value) __asm__("FUN_087000d4");
    void writeBool(int value) __asm__("FUN_08700344");
    void writeString(const CHBString &value) __asm__("FUN_08700698");
    void put(const MapViewerPoiLocation &value) __asm__("FUN_090dfe88");
    void put(const MapViewerPosition &value) __asm__("FUN_090552dc");
};

void CSPHMapViewerSAStream::put(const MapViewerRoadBlockSegment &value)
{
    if (!this)
        hbAssertFailed(1012, sourceFile);
    writeInt64(value.m_id);
    if (lockStatus(&saLock) != -1)
        return;
    CHBString name(value.m_name);
    writeString(name);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::get(MapViewerScreenViewPort &value)
{
    if (!this)
        hbAssertFailed(1091, sourceFile);
    int left = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_left = left;
    int top = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_top = top;
    int right = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_right = right;
    int bottom = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_bottom = bottom;
}

void CSPHMapViewerSAStream::put(const MapViewerScreenViewPort &value)
{
    if (!this)
        hbAssertFailed(1132, sourceFile);
    writeInt32(value.m_left);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_top);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_right);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_bottom);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::get(MapViewerPoiVisibility &value)
{
    if (!this)
        hbAssertFailed(1225, sourceFile);
    int category = readInt64();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_category = category;
    int visible = readBool();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_visible = visible;
}

void CSPHMapViewerSAStream::put(const MapViewerVisiblePoi &value)
{
    if (!this)
        hbAssertFailed(1250, sourceFile);
    writeInt64(value.m_category);
    if (lockStatus(&saLock) != -1)
        return;
    writeBool(value.m_visible);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::get(MapViewerFlagSetting &value)
{
    if (!this)
        hbAssertFailed(1277, sourceFile);
    int view = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_view = view;
    int flag = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_flag = flag;
    value.m_value = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    int enabled = readInt64();
    if (lockStatus(&saLock) != -1)
        return;
    value.m_enabled = enabled;
}

void CSPHMapViewerSAStream::put(const MapViewerPoi &value)
{
    if (!this)
        hbAssertFailed(1397, sourceFile);
    writeInt32(value.m_type);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt64(value.m_id);
    if (lockStatus(&saLock) != -1)
        return;
    put(value.m_location);
    if (lockStatus(&saLock) != -1)
        return;
    put(value.m_area);
    if (lockStatus(&saLock) != -1)
        return;
    CHBString name(value.m_name);
    writeString(name);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::putArea(const MapViewerScreenViewPort &value)
{
    if (!this)
        hbAssertFailed(1477, sourceFile);
    writeInt32(value.m_left);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_top);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_right);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_bottom);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::put(const MapViewerRoute &value)
{
    if (!this)
        hbAssertFailed(1551, sourceFile);
    putArea(value.m_area);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt64(value.m_id);
    if (lockStatus(&saLock) != -1)
        return;
    writeBool(value.m_active);
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHMapViewerSAStream::put(const MapViewerViewPort &value)
{
    if (!this)
        hbAssertFailed(1615, sourceFile);
    put(value.m_position);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt16(value.m_rotation);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_view);
    if (lockStatus(&saLock) != -1)
        return;
}
