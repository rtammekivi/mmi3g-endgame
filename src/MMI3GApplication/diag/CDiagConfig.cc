/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV11CDiagConfig=0x0996fad4 _ZN11CDiagConfigC1EPKcS1_=0x08fd9874 _ZN11CDiagConfigD1Ev=0x08fd9770 _ZN11CDiagConfigD0Ev=0x08fd96e4 _ZN15CDiagConfigBaseD2Ev=0x08fd90d4 _ZN16CDiagConfigEntryC1EPKcP14CDiagConfigMapi=0x08fdae48 _ZN16CDiagConfigEntryD1Ev=0x08fdae98 _ZN14CDiagConfigMapC1Ev=0x08fd9860 _ZN14CDiagConfigMapD1Ev=0x08fd96cc _ZN14CDiagParametersD1Ev=0x086f1f08 _ZN15CDiagParametersD1Ev=0x086f1f08 _ZN11CDiagConfig7requestEP12CDiagRequestP15CDiagParametersh=0x08fd9240 _ZN11CDiagConfig6notifyEP12CDiagRequestP15CDiagParametersh=0x08fd918c _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CDiagConfig.h"
#include "diagConfigFile.h"

extern "C" {
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
FILE *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
int fclose(FILE *file) __asm__("FUN_0804b98c");
char *strstr(const char *text, const char *part) __asm__("FUN_0804ae2c");
char *strpbrk(const char *text, const char *characters) __asm__("FUN_0804d20c");
size_t strspn(const char *text, const char *characters) __asm__("FUN_0804cb7c");
}

static const int MAX_DATA_SIZE = 4095;

enum {
    ENTRY_NONE = 0,
    ENTRY_FOLLOWS = 1
};

enum {
    OPEN_FALLBACK = 1,
    OPEN_FAILED = 2
};

enum {
    READ_NO_TYPE = 1,
    READ_NO_VALUE = 2,
    READ_NO_ENTRY = 3
};

extern unsigned char isFallbackUsed __asm__("d_09a5cba4");
extern unsigned char openError __asm__("d_09a5cbae");
extern unsigned char readError __asm__("d_09a5cbaf");
extern unsigned char mainEntryError __asm__("d_09a5cbb0");
extern unsigned char invalidEntry __asm__("d_09a5cbb1");
extern unsigned char failedEntry __asm__("d_09a5cbb2");
extern unsigned char notifyData[] __asm__("d_09d7ab28");
extern unsigned char notifyHeader[] __asm__("d_09d7bb28");
extern unsigned char requestData[] __asm__("d_09d7bb8c");
extern unsigned char requestHeader[] __asm__("d_09d7cb8c");

extern const char sRb[] __asm__("d_0996fb28");
extern const char sCannotOpenConfigFile[] __asm__("s_0996fb2c");
extern const char sCantReadStringDiagnosisCpp1[] __asm__("s_0996fb4c");
extern const char sEntry[] __asm__("s_0996fb70");
extern const char sText[] __asm__("d_0996fb78");
extern const char sText2[] __asm__("d_0996fb7c");
extern const char sCantReadStringDiagnosisCpp2[] __asm__("s_0996fb80");
extern const char sCantReadDiagnosisCpp3[] __asm__("s_0996fba4");

int CDiagConfig::notify(CDiagRequest *request, CDiagParameters *parameters, unsigned char channel)
{
    if (!request)
        return 0;
    CDiagParameters header = request->parameters();
    if (m_listener) {
        int size = 0;
        if (parameters && parameters->CDiagParameters::size()) {
            size = (unsigned short)parameters->CDiagParameters::size();
            if (size <= MAX_DATA_SIZE)
                parameters->serialize(notifyData);
            else
                size = 0;
        }
        header.serialize(notifyHeader);
        m_listener->onExternData(size, notifyData, 1, notifyHeader, channel);
        return 1;
    }
    return 0;
}

int CDiagConfig::request(CDiagRequest *request, CDiagParameters *parameters, unsigned char channel)
{
    if (!request)
        return 0;
    CDiagParameters header = request->parameters();
    if (m_listener) {
        int size = 0;
        if (parameters && parameters->CDiagParameters::size()) {
            size = (unsigned short)parameters->CDiagParameters::size();
            if (size <= MAX_DATA_SIZE)
                parameters->serialize(requestData);
            else
                size = 0;
        }
        header.serialize(requestHeader);
        m_listener->onExternData(size, requestData, 0, requestHeader, channel);
        return 1;
    }
    return 0;
}

int CDiagConfig::isValid()
{
    int isValid = 1;
    if (!m_items)
        return 0;
    for (unsigned short i = 0; i != m_items->count(); i++) {
        if (!m_items->at(i).m_entry->isValid()) {
            invalidEntry = i;
            isValid = 0;
            break;
        }
    }
    if (!m_isLoaded)
        return 0;
    return isValid ? m_listener != 0 : 0;
}

int CDiagConfig::start()
{
    if (!isValid())
        return 0;
    for (unsigned short i = 0; i != m_items->count(); i++) {
        if (!m_items->at(i).m_entry->start()) {
            failedEntry = i;
            return 0;
        }
    }
    return 1;
}

CDiagConfig::~CDiagConfig()
{
    m_mainEntry = 0;
    for (unsigned short i = 0; i != m_items->count(); i++)
        delete m_items->at(i).m_entry;
    delete m_items;
}

CDiagConfig::CDiagConfig(const char *name, const char *fallbackName)
    : m_isLoaded(0), m_listener(0), m_items(0), m_mainEntry(0)
{
    FILE *file = fopen(name, sRb);
    if (!file) {
        file = fopen(fallbackName, sRb);
    } else {
        isFallbackUsed = 1;
        openError = OPEN_FALLBACK;
    }
    if (!file) {
        hbPrintf(sCannotOpenConfigFile, name);
        openError = OPEN_FAILED;
        return;
    }
    char *text = 0;
    char *mainName = 0;
    unsigned short type;
    for (;;) {
        if (!diagReadShort(&type, file)) {
            m_isLoaded = 0;
            readError = READ_NO_TYPE;
            return;
        }
        if (type != ENTRY_NONE)
            break;
        if (!diagReadString(&text, file))
            hbPrintf(sCantReadStringDiagnosisCpp1);
        if (strstr(text, sEntry)) {
            mainName = strpbrk(text, sText);
            if (!mainName) {
                m_isLoaded = 0;
                readError = READ_NO_VALUE;
                return;
            }
            mainName++;
            mainName += strspn(mainName, sText2);
        }
    }
    char *entryName;
    unsigned char flags;
    m_items = new CDiagConfigMap;
    entryName = 0;
    flags = 0;
    for (;;) {
        if (type != ENTRY_FOLLOWS)
            break;
        if (!diagReadString(&entryName, file))
            hbPrintf(sCantReadStringDiagnosisCpp2);
        if (!fread(&flags, 1, 1, file))
            hbPrintf(sCantReadDiagnosisCpp3);
        m_items->insert(CHBString(entryName), new CDiagConfigEntry(entryName, m_items, flags != 0));
        if (!diagReadShort(&type, file)) {
            m_isLoaded = 0;
            readError = READ_NO_ENTRY;
            return;
        }
    }
    for (unsigned short i = 0; i != m_items->count(); i++)
        m_items->at(i).m_entry->load(file);
    m_mainEntry = m_items->find(CHBString(mainName));
    if (!m_mainEntry) {
        m_isLoaded = 0;
        mainEntryError = 1;
        return;
    }
    fclose(file);
    m_isLoaded = 1;
}
