/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN23CLwtPoiSearchResultBaseC2Ev=0x08f16f68 _ZN23CLwtPoiSearchResultBaseD2Ev=0x08f264c0 _ZN11CLwtJobBaseC2Ev=0x08f0d8fc _ZN11CLwtJobBaseD2Ev=0x08f0d940 _ZTV18CLwtSDSGetListInfo=0x09920884 _ZN18CLwtSDSGetListInfoC1EP23CLwtPoiCategorieSpeller=0x08f18c8c _ZN18CLwtSDSGetListInfoD1Ev=0x08f18cf4 _ZN18CLwtSDSGetListInfoD0Ev=0x08f18d58 _ZThn6060_N18CLwtSDSGetListInfoD1Ev=0x08f18ce4 _ZThn6060_N18CLwtSDSGetListInfoD0Ev=0x08f18d48 _ZThn6060_N18CLwtSDSGetListInfo13handleRequestEP13CNavDataQueue=0x08f19ca8 _ZdlPv=0x0807e414 _ZN23CLwtSDSDataCollectorPoiC1EP13CISLitColumnsP16CISLitSearchPoolP22CISLitDatabaseIteratorP23CLwtPoiCategorieSpelleriiii=0x08f22224 _ZN23CLwtSDSDataCollectorPoiD1Ev=0x08f22318 _ZN13CLwtSDSFileIOC1Ev=0x08f238a4 _ZN13CLwtSDSFileIOD1Ev=0x08f23978 _ZN19CLwtSDSOptionStringC1EPKccci=0x08f204fc _ZN19CLwtSDSOptionStringD1Ev=0x08f2056c _ZN28CLwtSDSDataCollectorStrTilesC1ERK12SLwtPositionPKcii=0x08f20be0 _ZN28CLwtSDSDataCollectorStrTilesD1Ev=0x08f20cf0 _ZN13CLwtDirAccessC1Ev=0x08f1ffc0 _ZN13CLwtDirAccessD1Ev=0x08f20080 _ZN17CLwtSDSFileHeaderC1Ev=0x08f22e18 _ZN17CLwtSDSFileHeaderD1Ev=0x08f22e8c strncpy=0x0804b1ac _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN14CLwtTextResultC1Ev=0x08301d88 _ZN13CLwtTextQueryC1EPKcS1_P11ITextSource=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c strlen=0x0804cc08 strstr=0x0804ae2c memset=0x0804b7cc memcpy=0x08049910 */
#include "CLwtPoiSearchResult.h"
#include "CLwtDirAccess.h"
#include "CLwtSDSDataCollectorPoi.h"
#include "CLwtSDSDataCollectorStrTiles.h"
#include "CLwtSDSFileHeader.h"
#include "CLwtSDSGetListInfo.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
char *strncpy(char *target, const char *source, unsigned size);
char *strstr(const char *text, const char *part);
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
}

extern const char searchFinished[] __asm__("s_099208d0");
extern const char noPhonemes[] __asm__("s_0992091c");
extern const char noText[] __asm__("d_09920920");
extern const char resultSent[] __asm__("s_09920924");
extern const char resultNotAllocated[] __asm__("s_09920978");
extern const char languageMark[] __asm__("s_099209bc");
extern const char withPhonemes[] __asm__("s_099209c0");
extern const char tilesDirectory[] __asm__("s_099209c4");
extern const char directoryFormat[] __asm__("s_099209d0");
extern const char numberFormat[] __asm__("s_099209d8");
extern const char pathNotBuilt[] __asm__("s_099209dc");
extern const char languageFormat[] __asm__("s_09920a40");

CLwtSDSGetListInfo::CLwtSDSGetListInfo(CLwtPoiCategorieSpeller *speller)
    : m_speller(speller)
{
}

CLwtSDSGetListInfo::~CLwtSDSGetListInfo()
{
    m_speller = 0;
}

int CLwtSDSGetListInfo::getOption(const char *options, const char *name, char separator, char *value, unsigned size)
{
    int isFound = 0;
    if (isSet(options) & isSet(name)) {
        unsigned length = strlen(name);
        const char *position = strstr(options, name);
        if (position) {
            char end = position[length];
            if ((isEqual(end, 0) | isEqual(end, separator)) || end == '=')
                isFound = 1;
            if (isSet(value) & isEqual(end, '=')) {
                unsigned i = 0;
                position += length + 1;
                while (i < size - 1 && *position != separator && *position) {
                    value[i] = *position;
                    i++;
                    position++;
                }
                value[i] = 0;
            }
        }
    }
    return isFound;
}

int CLwtSDSGetListInfo::handleResult(const CLwtPoiResultHandle &handle)
{
    SLwtSDSTranslateResult *result;
    int isHandled = 0;
    if (handle.getState() != CLwtPoiResultHandle::StateSearching) {
        const SLwtPoiRequest &request = m_request;
        result = (SLwtSDSTranslateResult *)getResultMsg(request, 4112, -1);
        if (result) {
            lwtTrace(lwtTraceInfo, searchFinished);
            switch (handle.getState()) {
            case CLwtPoiResultHandle::StateFailed:
                result->m_error = 1;
                break;
            case CLwtPoiResultHandle::StateCancelled:
                result->m_error = 2;
                break;
            case CLwtPoiResultHandle::StateFinished: {
                const char *amountName = CLwtSDSFileIO::getOptionName(0);
                const char *languageName = CLwtSDSFileIO::getOptionName(1);
                const char *formatName = CLwtSDSFileIO::getOptionName(2);
                const char *phonemesName = CLwtSDSFileIO::getOptionName(6);
                int hasAmount = getOption(request.m_selection, amountName, OptionSeparator, 0, 0);
                int hasFormat = getOption(request.m_selection, formatName, OptionSeparator, 0, 0);
                int hasLanguage = getOption(request.m_selection, languageName, OptionSeparator, 0, 0);
                int hasPhonemes = getOption(request.m_selection, phonemesName, OptionSeparator, 0, 0);
                CLwtSDSOptionString amount(amountName, OptionAssignment, OptionSeparator, 1);
                CLwtSDSOptionString format(formatName, OptionAssignment, OptionSeparator, 1);
                CLwtSDSOptionString language(languageName, OptionAssignment, OptionSeparator, 1);
                CLwtSDSOptionString phonemes(phonemesName, OptionAssignment, OptionSeparator, 1);
                amount.append(handle.getList()->getAmount());
                language.append(CLwtSDSFileHeader::getLanguageName(request.m_country));
                format.append(CLwtSDSFileIO::getFormatName(0));
                phonemes.append(noPhonemes);
                unsigned length = 0;
                result->m_amount = 0;
                CLwtSDSOptionString info(noText, 1, 0, 0);
                if (hasAmount) {
                    info.append(amount.getText());
                    length += strlen(amount.getText()) + 1;
                    result->m_amount++;
                }
                if (hasFormat) {
                    info.append(format.getText());
                    length += strlen(format.getText()) + 1;
                    result->m_amount++;
                }
                if (hasLanguage) {
                    info.append(language.getText());
                    length += strlen(language.getText()) + 1;
                    result->m_amount++;
                }
                if (hasPhonemes) {
                    info.append(phonemes.getText());
                    length += strlen(phonemes.getText()) + 1;
                    result->m_amount++;
                }
                memset(result->m_name, 0, sizeof result->m_name);
                memcpy(result->m_name, info.getText(), length > sizeof result->m_name ? sizeof result->m_name : length);
                break;
            }
            }
            sendMessage(request, 4112);
            lwtTrace(lwtTraceInfo, resultSent, result->m_job, result->m_handle, result->m_type, request.getQueue());
        } else {
            lwtTrace(lwtTraceInfo, resultNotAllocated);
        }
    }
    return isHandled;
}

void CLwtSDSGetListInfo::getPoiInfo(SLwtSDSListRequest *const request, CLwtSDSOptionString &amount, CLwtSDSOptionString &format,
                                    CLwtSDSOptionString &language, int hasPhonemes, CLwtSDSOptionString &phonemes)
{
    int count = 0;
    if (request->hasListFlag(SLwtSDSListRequest::FlagCategory)) {
        CLwtSDSDataCollectorPoi collector(&request->m_columns, m_pool, m_iterator, m_speller,
                                          CLwtSDSDataCollectorPoi::KindCategories, 0, request->m_isComplete, 1);
        if (collector.moveToFirst())
            count = 1;
        while (collector.moveToNext())
            count++;
    } else if (m_pool && m_pool->prepare(&request->m_columns, 1)) {
        count = m_pool->getResultAmount();
    }
    if (hasPhonemes)
        phonemes.append(noPhonemes);
    amount.append(count);
    format.append(CLwtSDSFileIO::getFormatName(0));
    language.append(CLwtSDSFileHeader::getLanguageName(request->m_columns.m_number));
}

int CLwtSDSGetListInfo::getLanguage(const char *name, char *language)
{
    int isFound = 0;
    if (isSet(name) & isSet(language)) {
        const char *position = strstr(name, languageMark);
        if (position) {
            char *target = language;
            position += 3;
            while (target - language < 5 && *position && *position != '-' && *position != '.')
                *target++ = *position++;
            if (target - language <= 5) {
                *target = 0;
                isFound = 1;
            } else {
                *language = 0;
            }
        }
    }
    return isFound;
}

void CLwtSDSGetListInfo::getStreetInfo(CISLitColumns *, const SLwtPosition *position, CLwtSDSOptionString &amount, CLwtSDSOptionString &format,
                                       CLwtSDSOptionString &language, CLwtSDSOptionString &size, int hasPhonemes, CLwtSDSOptionString &phonemes, int radius,
                                       int maximumSize)
{
    CLwtSDSFileHeader header;
    if (hasPhonemes)
        phonemes.append(withPhonemes);
    char name[12];
    char text[LanguageSize];
    char firstLanguage[LanguageSize];
    bool hasText = false;
    bool hasPhoneme = false;
    strncpy(name, languageMark, 3);
    CLwtDirAccess directory;
    CLwtSDSOptionString path(m_file.getDirectory(), 1, 1, 0);
    path.append(tilesDirectory);
    directory.setPath(path.getText());
    *firstLanguage = 0;
    if (directory.openDir()) {
        const char *item = directory.getFirstDirectory();
        while (item) {
            const char *end = item + strlen(item);
            while (end > item && end[-1] != '/' && end[-1] != '\\')
                end--;
            strncpy(name + 3, end, 6);
            if (getLanguage(name, text)) {
                CLwtSDSDataCollectorStrTiles collector(*position, text, radius, maximumSize);
                if (collector.isAvailable()) {
                    language.append(text);
                    copyLitText(firstLanguage, text, sizeof firstLanguage);
                }
                if (!hasText || !hasPhoneme) {
                    char subPath[256];
                    CLwtDirAccess subDirectory;
                    subPath[navPrint(subPath, sizeof subPath, directoryFormat, directory.getPath(), text)] = 0;
                    subDirectory.setPath(subPath);
                    if (subDirectory.openDir()) {
                        if (subDirectory.hasDirectory()) {
                            const char *tiles = subDirectory.getFirstDirectory();
                            if (tiles) {
                                CLwtDirAccess tileDirectory;
                                tileDirectory.setPath(tiles);
                                if (tileDirectory.openDir()) {
                                    const char *file = tileDirectory.getFirstFile();
                                    while ((!hasText || !hasPhoneme) && file) {
                                        hasText = hasText || strstr(file, CLwtSDSFileIO::getFileExtension(2));
                                        hasPhoneme = hasPhoneme || strstr(file, CLwtSDSFileIO::getFileExtension(3));
                                        file = tileDirectory.getNextFile();
                                    }
                                    tileDirectory.closeDir();
                                }
                            }
                        }
                        subDirectory.closeDir();
                    }
                }
            }
            item = directory.getNextDirectory();
        }
        directory.closeDir();
        if (hasPhoneme)
            format.append(CLwtSDSFileIO::getFormatName(9));
        if (hasText) {
            format.append(CLwtSDSFileIO::getFormatName(8));
            format.append(CLwtSDSFileIO::getFormatName(7));
        }
    }
    CLwtSDSDataCollectorStrTiles collector(*position, firstLanguage, radius, maximumSize);
    amount.append(collector.getTotalSize());
    size.append((int)collector.getEstimatedSize());
}

int CLwtSDSGetListInfo::hasPhonemes(CISLitColumns *columns)
{
    int hasPhonemes = 0;
    if (m_pool->prepare(columns, 1)) {
        char prefix[1024];
        CISLitSearch *search = m_pool->getSearch();
        *prefix = 0;
        const char *text = search->getFirstText(0, sizeof prefix, prefix, 0, 0, 0);
        while (text && !*prefix)
            text = search->getNextText(0, sizeof prefix, prefix, 0, 0, 0);
        if (*prefix)
            hasPhonemes = 1;
    }
    return hasPhonemes;
}

void CLwtSDSGetListInfo::readDirectory(CISLitColumns *columns, CLwtSDSOptionString &format, CLwtSDSOptionString &language, int &hasPhonemes)
{
    int type;
    hasPhonemes = 0;
    if (m_file.setLocation(*columns, 0, 0, 0) && (type = m_file.getType())) {
        char name[LanguageSize];
        char number[16];
        navPrint(number, sizeof number, numberFormat, type);
        const char *file = m_file.getFirstFilename();
        while (file) {
            if (!compareLitText(file, number, strlen(number))) {
                if (strstr(file, CLwtSDSFileIO::getFileExtension(2)))
                    format.append(CLwtSDSFileIO::getFormatName(2));
                if (strstr(file, CLwtSDSFileIO::getFileExtension(3)) && getLanguage(file, name)) {
                    format.append(CLwtSDSFileIO::getFormatName(3));
                    language.append(name);
                    hasPhonemes = 1;
                }
                if (strstr(file, CLwtSDSFileIO::getFileExtension(0)) && getLanguage(file, name)) {
                    format.append(CLwtSDSFileIO::getFormatName(0));
                    language.append(name);
                }
                if (strstr(file, CLwtSDSFileIO::getFileExtension(6)) && getLanguage(file, name)) {
                    format.append(CLwtSDSFileIO::getFormatName(6));
                    language.append(name);
                }
            }
            file = m_file.getNextFilename();
        }
    } else {
        lwtTrace(lwtTraceInfo, pathNotBuilt);
    }
}

void CLwtSDSGetListInfo::addLanguage(const char *country, CLwtSDSOptionString &language)
{
    CLwtColumns columns;
    CLwtTextResult results[1];
    CLwtTextQuery query(languageFormat, (const char *)CLwtTextQuery::LanguageSchema, (ITextSource *)CLwtJobBase::m_4);
    columns.reset();
    columns.m_type = 1;
    columns.m_number = 0;
    copyLitText(columns.m_columns[1].m_text, country, sizeof columns.m_columns[1].m_text);
    if (m_pool && m_pool->prepare(&columns, 1)) {
        int isMore;
        if (m_pool->find(0, 0, 0, 0, (CISLitSearchMatch *)results, &isMore, (CISLitCodeTable *)&query, 0)) {
            const char *text = results[0].m_text;
            while (*text != '|')
                text++;
            text++;
            if (isDifferent(*text, 0) & isDifferent(*text, ' '))
                language.append(text);
        }
    }
}

void CLwtSDSGetListInfo::getListInfo(CISLitColumns *columns, CLwtSDSOptionString &amount, CLwtSDSOptionString &format, CLwtSDSOptionString &language,
                                     int hasPhonemes, CLwtSDSOptionString &phonemes)
{
    if (m_pool && m_pool->prepareTexts(columns, 1)) {
        amount.append(m_pool->getResultAmount());
        int isPhonemeList = 0;
        readDirectory(columns, format, language, isPhonemeList);
        if (hasPhonemes) {
            if (isPhonemeList || this->hasPhonemes(columns))
                phonemes.append(withPhonemes);
            else
                phonemes.append(noPhonemes);
        }
        format.append(CLwtSDSFileIO::getFormatName(0));
        format.append(CLwtSDSFileIO::getFormatName(4));
        if (!language.getAmount())
            addLanguage(columns->m_columns[1].m_text, language);
    } else {
        amount.append(0);
        format.append(CLwtSDSFileIO::getFormatName(0));
    }
}

