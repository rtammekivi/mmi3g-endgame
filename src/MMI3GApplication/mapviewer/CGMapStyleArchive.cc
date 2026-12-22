/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CGMapStyleArchive=0x09831dd0 _ZN17CGMapStyleArchiveD0Ev=0x08d1df34 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN15CGMapStyleMutexC1Eii=0x080847d8 _ZN15CGMapStyleMutexD1Ev=0x080847ec _ZN15CGMapStylePagesC1Ej=0x08d2002c _ZN15CGMapStylePagesD1Ev=0x08d1fedc _ZN16CGMapStyleImagesC1EPK16SGMapStyleHeader=0x08d1d3c4 _ZN16CGMapStyleImagesD1Ev=0x08d1d40c _ZN16CGMapStyleMapperC1ERK9CHBString=0x08d1faa4 _ZN17CGMapStyleArchive11readSectionEjPKv=0x08d1f324 _ZN17CGMapStyleArchive13sharedTextureEjPiPv=0x08d1e0c8 _ZN17CGMapStyleArchive13textureFormatEj=0x08d1e2e0 _ZN17CGMapStyleArchive4openEv=0x08d1f118 _ZN17CGMapStyleArchive5parseEPK23SGMapStyleArchiveHeader=0x08d1f4c8 _ZN17CGMapStyleArchive6pixelsEjiiiPPhS1_Pi=0x08d1e240 _ZN17CGMapStyleArchive7textureEjPiP25CGMapStyleTextureRenderer=0x08d1e000 _ZN17CGMapStyleArchive9readFontsEPKv=0x08d1f45c _ZN17CGMapStyleArchiveC1ERK9CHBStringiiP16CGMapStyleMapper=0x08d1f198 _ZN17CGMapStyleArchiveD1Ev=0x08d1de78 _ZN18CGMapStyleDatabaseC2Ev=0x08d12918 _ZN18CGMapStyleDatabaseD2Ev=0x08d12930 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZNK17CGMapStyleArchive4sizeEv=0x08d1f0e4 _ZNK17CGMapStyleArchive4textEjPj=0x08d1f420 _Znwj=0x0807e738 _ZN16CGMapStyleImages4loadEjP15CGMapStyleImage=0x08d1d448 _ZN16CGMapStyleImages4loadEjP15CGMapStyleImagePi=0x08d1d4e0 _ZN17CGMapStyleArchive13readResourcesEPKv=0x08d1f62c _ZN17CGMapStyleArchive14readPropertiesEPKv=0x08d1f674 _ZN17CGMapStyleArchive4loadEjP15CGMapStyleImage=0x08d1e1e4 _ZN17CGMapStyleArchive4loadEjP15CGMapStyleImagePi=0x08d1e180 memset=0x0804b7cc */
#include "CGMapStyleArchive.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStyleTexture __asm__("d_09d0cdec");
extern const CHBTraceInfo traceStyleLoad __asm__("d_09d0cdf8");
extern const CHBTraceInfo traceStyleResources __asm__("d_09d0cdc8");
extern const CHBTraceInfo traceStyleProperties __asm__("d_09d0cdbc");
extern const CHBTraceInfo traceStyleArchive __asm__("d_09d0ce10");
extern const char s_09831e7c[] __asm__("s_09831e7c");
extern const char s_09831f30[] __asm__("s_09831f30");
extern const char s_09831f50[] __asm__("s_09831f50");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memset(void *memory, int value, unsigned size);
void *operator new(unsigned size);
void *operator new[](unsigned size);
void operator delete(void *memory);
void operator delete[](void *memory);
int glFormat(int format) __asm__("FUN_092586a0");
void *loadFont(const void *data) __asm__("FUN_08d5dc80");
int createSharedTexture(void *context, int width, int height, unsigned key, CGMapStyleDatabase *source)
    __asm__("FUN_08d07f90");

CGMapStyleArchive::CGMapStyleArchive(const CHBString &fileName, int isOpening, int flags, CGMapStyleMapper *mapper)
    : m_mapper(0), m_pages(400), m_data(0), m_properties(0), m_resources(0), m_images(0), m_texts(0),
      m_textCount(0), m_fontCount(0), m_size(0), m_mutex(1, 0), m_isLoaded(0), m_isParsed(0), m_flags(flags),
      m_isMapperShared(0)
{
    CHBTrace trace(&traceStyleArchive);
    trace.info(s_09831f30, m_isLoaded, mapper);
    lockMutex(&m_mutex);
    memset(m_fonts, 0, sizeof(m_fonts));
    if (!m_isLoaded) {
        if (!mapper) {
            m_mapper = new CGMapStyleMapper(fileName);
        } else {
            m_mapper = mapper;
            m_isMapperShared = 1;
        }
        if (m_mapper) {
            m_data = (const unsigned *)m_mapper->data();
            m_size = m_mapper->size();
            if (m_data) {
                if (*m_data != 0x786172)
                    m_data = 0;
                else
                    m_isLoaded = 1;
            } else {
                delete m_mapper;
                m_mapper = 0;
            }
            trace.info(s_09831f50, m_data, m_size, m_isLoaded);
        }
    }
    if (isOpening)
        open();
    unlockMutex(&m_mutex);
}

CGMapStyleArchive::~CGMapStyleArchive()
{
    lockMutex(&m_mutex);
    if (!m_isMapperShared) {
        delete m_mapper;
        m_mapper = 0;
    }
    m_data = 0;
    m_properties = 0;
    m_resources = 0;
    m_isParsed = 0;
    delete[] m_texts;
    if (m_images) {
        delete m_images;
    }
    m_images = 0;
    unlockMutex(&m_mutex);
}

int CGMapStyleArchive::texture(unsigned key, int *texture, CGMapStyleTextureRenderer *renderer)
{
    CHBTrace trace(&traceStyleTexture);
    lockMutex(&m_mutex);
    if (m_images) {
        CGMapStyleImage image;
        m_images->load(key, &image);
        unlockMutex(&m_mutex);
        *texture = renderer->createTexture(image.width(), image.height(), key, this);
    } else {
        unlockMutex(&m_mutex);
    }
    return *texture != 0;
}

int CGMapStyleArchive::sharedTexture(unsigned key, int *texture, void *context)
{
    CHBTrace trace(&traceStyleTexture);
    lockMutex(&m_mutex);
    if (m_images) {
        CGMapStyleImage image;
        m_images->load(key, &image);
        unlockMutex(&m_mutex);
        *texture = createSharedTexture(context, image.width(), image.height(), key, this);
    } else {
        unlockMutex(&m_mutex);
    }
    return *texture != 0;
}

bool CGMapStyleArchive::load(unsigned key, CGMapStyleImage *image, int *format)
{
    CHBTrace trace(&traceStyleLoad);
    bool isFound = false;
    if (m_images)
        isFound = m_images->load(key, image, format);
    return isFound;
}

bool CGMapStyleArchive::load(unsigned key, CGMapStyleImage *image)
{
    CHBTrace trace(&traceStyleLoad);
    bool isFound = false;
    if (m_images)
        isFound = m_images->load(key, image);
    return isFound;
}

void CGMapStyleArchive::pixels(unsigned key, int, int, int target, unsigned char **pixels, unsigned char **alpha,
                               int *isAllocated)
{
    int format = 0;
    CGMapStyleImage image;
    lockMutex(&m_mutex);
    if (m_images && m_images->load(key, &image, &format)) {
        convert(image, format, target, pixels, alpha, isAllocated);
    } else {
        *pixels = 0;
        *alpha = 0;
        *isAllocated = 0;
    }
    unlockMutex(&m_mutex);
}

int CGMapStyleArchive::textureFormat(unsigned key)
{
    int format = 0;
    CGMapStyleImage image;
    if (m_images) {
        lockMutex(&m_mutex);
        m_images->load(key, &image, &format);
        int result = glFormat(format);
        unlockMutex(&m_mutex);
        return result;
    }
    return 5;
}

unsigned CGMapStyleArchive::size() const
{
    return m_data ? m_size : 0;
}

int CGMapStyleArchive::open()
{
    int isOpen = 0;
    lockMutex(&m_mutex);
    if (m_data) {
        if (!m_isParsed) {
            parse((const SGMapStyleArchiveHeader *)m_data);
            m_isParsed = 1;
            if (!m_images && m_resources)
                m_images = new CGMapStyleImages(m_resources);
        }
        isOpen = 1;
    }
    unlockMutex(&m_mutex);
    return isOpen;
}

int CGMapStyleArchive::readSection(unsigned tag, const void *data)
{
    switch (tag) {
    case 0x64336778:
        return readArchive3d(data);
    case 0x20465058:
        return readFontFile(data);
    case 0x747466:
        return readTexts(data);
    case 0x786674:
        return readFonts(data);
    case 0x787264:
        return readResources(data);
    case 0x787064:
        return readProperties(data);
    case 0x58565032:
    case 0x58565033:
        if (m_fontCount < 10) {
            m_fonts[m_fontCount] = loadFont(data);
            m_fontCount++;
        }
        return 1;
    default:
        hbAssertFailed(1070, s_09831e7c);
        return 0;
    }
}

const unsigned *CGMapStyleArchive::text(unsigned index, unsigned *size) const
{
    if (int isValid = m_texts && index) {
        index--;
        if (index < m_textCount) {
            *size = m_texts[index].m_size;
            return m_texts[index].m_data;
        }
    }
    return 0;
}

int CGMapStyleArchive::readFonts(const void *data)
{
    const SGMapStyleTextTable *table = (const SGMapStyleTextTable *)data;
    if (table) {
        m_textCount = table->m_count;
        if (m_textCount) {
            m_texts = new SGMapStyleText[m_textCount];
            if (m_texts) {
                for (unsigned i = 0; i < m_textCount; i++) {
                    m_texts[i].m_data = (const unsigned *)table + table->m_entries[i].m_offset / 4;
                    m_texts[i].m_size = table->m_entries[i].m_size;
                }
            } else {
                m_textCount = 0;
            }
        }
    }
    return 1;
}

int CGMapStyleArchive::parse(const SGMapStyleArchiveHeader *header)
{
    int isValid = 0;
    lockMutex(&m_mutex);
    if (!header) {
        hbAssertFailed(1131, s_09831e7c);
    } else {
        isValid = 1;
        const unsigned *section = header->m_sections;
        int count = sectionCount();
        for (unsigned i = 0; i < (unsigned)count; i++) {
            unsigned offset = *section;
            if (!m_data) {
                hbAssertFailed(1149, s_09831e7c);
                isValid = 0;
            } else if (offset) {
                const unsigned *data = m_data + offset;
                isValid = isValid && readSection(*data, data);
            } else {
                isValid = 0;
            }
            section++;
        }
    }
    unlockMutex(&m_mutex);
    return isValid;
}

bool CGMapStyleArchive::readResources(const void *data)
{
    CHBTrace trace(&traceStyleResources);
    m_resources = (const SGMapStyleHeader *)data;
    bool isSet = true;
    if (!data)
        isSet = false;
    return isSet;
}

bool CGMapStyleArchive::readProperties(const void *data)
{
    CHBTrace trace(&traceStyleProperties);
    m_properties = data;
    bool isSet = true;
    if (!data)
        isSet = false;
    return isSet;
}
