#ifndef CGMAPSTYLEARCHIVE_H
#define CGMAPSTYLEARCHIVE_H

#pragma interface
#include "CGMapStyleImages.h"

class CHBString;

class CGMapStyleMapper {
public:
    CGMapStyleMapper(const CHBString &fileName);
    virtual ~CGMapStyleMapper();
    virtual void map();
    const void *data() __asm__("FUN_08d1fad4");
    unsigned size() const __asm__("FUN_08d1fafc");

private:
    int m_4[5];
};

class CGMapStylePages {
public:
    CGMapStylePages(unsigned capacity);
    ~CGMapStylePages();
    void clear();
    int reserve(unsigned capacity);

private:
    int **m_pages;
    unsigned short m_pageCount;
    CGMapStyleMutex m_mutex;
};

struct SGMapStyleText {
    const unsigned *m_data;
    unsigned m_size;
};

struct SGMapStyleTextEntry {
    unsigned m_offset;
    unsigned m_size;
};

struct SGMapStyleTextTable {
    unsigned m_tag;
    unsigned m_count;
    SGMapStyleTextEntry m_entries[1];
};

struct SGMapStyleArchiveHeader {
    unsigned m_tag;
    unsigned m_4[6];
    int m_sectionCount;
    unsigned m_sections[1];
};

class CGMapStyleDatabase {
public:
    CGMapStyleDatabase();
    virtual ~CGMapStyleDatabase();
    virtual void database2();
    virtual void database3();
    virtual void database4();
    virtual void database5();
    virtual void database6();
};

class CGMapStyleListener {
public:
    virtual void styleChanged();
};

class CGMapStyleTextureRenderer {
public:
    virtual void renderer0();
    virtual void renderer1();
    virtual void renderer2();
    virtual void renderer3();
    virtual void renderer4();
    virtual void renderer5();
    virtual void renderer6();
    virtual void renderer7();
    virtual void renderer8();
    virtual void renderer9();
    virtual void renderer10();
    virtual void renderer11();
    virtual void renderer12();
    virtual void renderer13();
    virtual void renderer14();
    virtual void renderer15();
    virtual void renderer16();
    virtual void renderer17();
    virtual void renderer18();
    virtual void renderer19();
    virtual void renderer20();
    virtual void renderer21();
    virtual void renderer22();
    virtual void renderer23();
    virtual void renderer24();
    virtual void renderer25();
    virtual void renderer26();
    virtual void renderer27();
    virtual int createTexture(int width, int height, unsigned key, CGMapStyleDatabase *source);
};

class CGMapStyleArchive : public CGMapStyleDatabase, public CGMapStyleListener {
public:
    CGMapStyleArchive(const CHBString &fileName, int isOpening, int flags, CGMapStyleMapper *mapper);
    virtual ~CGMapStyleArchive();
    virtual void convert(CGMapStyleImage &image, int format, int target, unsigned char **pixels,
                         unsigned char **alpha, int *isAllocated);
    virtual int parse(const SGMapStyleArchiveHeader *header);
    virtual int readTexts(const void *data);
    virtual int readArchive3d(const void *data);
    virtual int readFonts(const void *data);
    virtual bool readResources(const void *data);
    virtual bool readProperties(const void *data);
    virtual int readFontFile(const void *data);
    virtual int readSection(unsigned tag, const void *data);
    virtual void archive16();
    virtual void archive17();
    virtual void archive18();
    virtual void archive19();
    virtual void archive20();
    virtual void archive21();

    int texture(unsigned key, int *texture, CGMapStyleTextureRenderer *renderer);
    int sharedTexture(unsigned key, int *texture, void *context);
    bool load(unsigned key, CGMapStyleImage *image, int *format);
    bool load(unsigned key, CGMapStyleImage *image);
    void pixels(unsigned key, int, int, int target, unsigned char **pixels, unsigned char **alpha,
                int *isAllocated);
    int textureFormat(unsigned key);
    unsigned size() const;
    int sectionCount() const __asm__("FUN_08d1f100");
    int open();
    const unsigned *text(unsigned index, unsigned *size) const;

private:
    CGMapStyleMapper *m_mapper;
    CGMapStylePages m_pages;
    const unsigned *m_data;
    const void *m_properties;
    const SGMapStyleHeader *m_resources;
    CGMapStyleImages *m_images;
    SGMapStyleText *m_texts;
    unsigned m_textCount;
    void *m_fonts[10];
    unsigned char m_fontCount;
    unsigned m_size;
    CGMapStyleMutex m_mutex;
    int m_isLoaded;
    int m_isParsed;
    int m_flags;
    int m_isMapperShared;
};

#endif
