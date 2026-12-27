#ifndef CICONRENDERERIMPL_H
#define CICONRENDERERIMPL_H

#pragma interface

struct CIconBitmapData {
    int m_reserved[3];
    unsigned m_width;
    unsigned m_height;
};

extern CIconBitmapData emptyBitmap __asm__("d_09d0ad18");

class CIconBitmap {
public:
    CIconBitmap() : m_data(&emptyBitmap) {}
    ~CIconBitmap();
    int width() const { return m_data->m_width; }
    int height() const { return m_data->m_height; }

private:
    CIconBitmapData *m_data;
};

class CIconRasterizer {
public:
    virtual ~CIconRasterizer();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void convert(const CIconBitmap &bitmap, int format, int target, void **pixels, int *offset, int *count);
};

class CIconLibrary;
class CFontLibrary;
class CHBString;

class CStyleArchive : public CIconRasterizer {
public:
    CStyleArchive(const CHBString &path, int hasIcons, int hasFonts, int flags);
    virtual ~CStyleArchive();
    static CStyleArchive *instance() __asm__("FUN_08557254");
    int load(int id, CIconBitmap &bitmap, int &format) __asm__("FUN_08d1e180");
    int load(int id, CIconBitmap &bitmap) __asm__("FUN_08d1e1e4");
    CIconLibrary *icons() const { return m_icons; }
    CFontLibrary *fonts() const { return m_fonts; }

private:
    int m_data[7];
    CIconLibrary *m_icons;
    CFontLibrary *m_fonts;
};

class CIconKey {
public:
    CIconKey(int parts);
    ~CIconKey();
    void set(const char *name, int part) __asm__("FUN_08d1c220");

private:
    const char **m_parts;
    int m_count;
    int m_capacity;
};

struct CIconEntry {
    int m_reserved[4];
    int m_dayId;
    int m_dayData[2];
    int m_nightId;
};

struct CPoiEntry {
    int m_reserved[4];
    int m_id;
};

struct CRoadIconVariant {
    int m_id;
    int m_size[2];
    int m_labelX;
    int m_labelY;
    int m_labelWidth;
    int m_labelHeight;
    int m_fontIndex;
    int m_fontColor;
    int m_reserved;
};

struct CRoadIconEntry {
    int m_reserved[3];
    CRoadIconVariant m_variants[2];
};

struct CFontEntry {
    unsigned short m_size;
    int m_bold;
    int m_data[2];
};

class CIconFinder {
public:
    CIconFinder(CIconLibrary *icons);
    ~CIconFinder();
    int find(const CIconKey &key, CIconEntry *&entry) __asm__("FUN_08d1cbb8");
    int find(const CIconKey &key, CPoiEntry *&entry) __asm__("FUN_08d1cd00");
    int find(const CIconKey &key, CRoadIconEntry *&entry) __asm__("FUN_08d1cf40");
    int find(const CIconKey &key, CFontEntry &entry) __asm__("FUN_08d1d238");

private:
    int m_data[2];
};

class CFontFinder {
public:
    CFontFinder(CFontLibrary *fonts);
    ~CFontFinder();

private:
    int m_data[16];
};

struct CIconDeviceCommand {
    int m_command;
    int m_bytesToWrite;
    unsigned m_bytesToRead;
};

class CHBPOSIXDevice {
public:
    int readFromClient(int request, void *data, int size) __asm__("FUN_08c75cc0");
    int writeToClient(int request, const void *data, int size, int result) __asm__("FUN_08c75724");
    int replyError(int request, int error) __asm__("FUN_08c7592c");
};

class CIconrendererDevice {
public:
    CIconrendererDevice();
    virtual ~CIconrendererDevice();
    void devctl(CHBPOSIXDevice *device, int request, const CIconDeviceCommand *command) __asm__("FUN_0855c7ac");

private:
    int m_device;
    CStyleArchive *m_archive;
};

struct CRoadIconRendering {
    CRoadIconRendering();
    ~CRoadIconRendering();

    int m_font;
    int m_fontSize;
    int m_fontColor;
    int m_deltaX;
    int m_deltaY;
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_data[4];
};

class CSPHIconrendererStub {
public:
    CSPHIconrendererStub();
    virtual ~CSPHIconrendererStub();
    virtual void onMessage();
    virtual void onDisconnect();
    virtual void requestResourceIdForTMCEventIcon(const int &icon, const int &subIndex) = 0;
    virtual void requestResourceIdForPOIIcon(const int &category, const int &subIndex) = 0;
    virtual void requestRenderingInformationForRoadIcon(const int &icon, const int &textLength) = 0;
    virtual void responseResourceIdForTMCEventIcon(const unsigned &id);
    virtual void responseResourceIdForPOIIcon(const unsigned &id);
    virtual void responseRenderingInformationForRoadIcon(const int &id, const CRoadIconRendering &rendering);
    virtual void onConnect();
    virtual void onConnectionLost();

private:
    int m_data[26];
};

class CIconrendererImpl : public CSPHIconrendererStub, public CHBObject {
public:
    CIconrendererImpl();
    virtual ~CIconrendererImpl();
    virtual void requestResourceIdForTMCEventIcon(const int &icon, const int &subIndex);
    virtual void requestResourceIdForPOIIcon(const int &category, const int &subIndex);
    virtual void requestRenderingInformationForRoadIcon(const int &icon, const int &textLength);

private:
    int m_iconWidth;
    int m_iconHeight;
    int m_poiWidth;
    int m_poiHeight;
    int m_lastIcon;
    int m_roadWidth;
    int m_roadHeight;
    int m_reserved;
    int m_lastCategory;
    int m_lastSubIndex;
    int m_lastRoadIcon;
    int m_lastTextLength;
    int m_state[5];
    CStyleArchive *m_archive;
    CIconFinder m_icons;
    CFontFinder m_fonts;
    CIconrendererDevice m_device;
};

class CSPHIconrendererClient {
public:
    CSPHIconrendererClient();
    ~CSPHIconrendererClient();
    int requestResourceIdForTMCEventIcon(int icon, int subIndex) __asm__("FUN_0855b9e0");
    int requestResourceIdForPOIIcon(int category, int subIndex) __asm__("FUN_0855ba24");
    int requestRenderingInformationForRoadIcon(int icon, int textLength) __asm__("FUN_0855ba68");

private:
    int m_data[7];
};

#endif
