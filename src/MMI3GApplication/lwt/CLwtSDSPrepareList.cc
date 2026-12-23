/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN23CLwtPoiSearchResultBaseC2Ev=0x08f16f68 _ZN23CLwtPoiSearchResultBaseD2Ev=0x08f264c0 _ZN11CLwtJobBaseC2Ev=0x08f0d8fc _ZN11CLwtJobBaseD2Ev=0x08f0d940 _ZTV18CLwtSDSPrepareList=0x09920078 _ZN18CLwtSDSPrepareListC1EP20CLwtPoiSearchManagerP23CLwtPoiCategorieSpeller=0x08f170c8 _ZN18CLwtSDSPrepareListD1Ev=0x08f17130 _ZN18CLwtSDSPrepareListD0Ev=0x08f17184 _ZThn6060_N18CLwtSDSPrepareListD1Ev=0x08f17120 _ZThn6060_N18CLwtSDSPrepareListD0Ev=0x08f17174 _ZdlPv=0x0807e414 _ZN14CLwtSDSRowDataC1ER17CLwtSDSFileHeaderR20ILwtSDSDataCollector=0x08f22cb8 _ZN14CLwtSDSRowDataD1Ev=0x08f22db0 _ZN30CLwtSDSDataCollectorSpellcharsC1EP13CISLitColumnsii=0x08f20810 _ZN30CLwtSDSDataCollectorSpellcharsD1Ev=0x08f208a8 _ZN23CLwtSDSDataCollectorPoiC1EP13CISLitColumnsP16CISLitSearchPoolP22CISLitDatabaseIteratorP23CLwtPoiCategorieSpelleriiii=0x08f22224 _ZN23CLwtSDSDataCollectorPoiD1Ev=0x08f22318 _ZN26CLwtSDSDataCollectorSearchC1EP12CISLitSearchPKci=0x08f22988 _ZN26CLwtSDSDataCollectorSearchD1Ev=0x08f229f0 _ZN28CLwtSDSDataCollectorStrTilesC1ERK12SLwtPositionPKcii=0x08f20be0 _ZN28CLwtSDSDataCollectorStrTilesD1Ev=0x08f20cf0 _ZN16CLwtLanguageListC1Ev=0x08f17070 _ZN16CLwtLanguageListD1Ev=0x08f170a8 _ZN13CLwtSDSFileIOC1Ev=0x08f238a4 _ZN13CLwtSDSFileIOD1Ev=0x08f23978 _ZN17CLwtSDSFileHeaderC1Ev=0x08f22e18 _ZN17CLwtSDSFileHeaderD1Ev=0x08f22e8c _ZN19CLwtPoiSearchResultC1EP17CLwtPoiResultList=0x08f181ac _ZN19CLwtPoiSearchResultD1Ev=0x08f181f0 _ZN29CLwtSDSDataCollectorPoiSearchC1EP19CLwtPoiSearchResultisii=0x08f2214c _ZN29CLwtSDSDataCollectorPoiSearchD1Ev=0x08f21d40 strlen=0x0804cc08 strstr=0x0804ae2c memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtPoiSearchResult.h"
#include "CLwtSDSDataCollectorPoi.h"
#include "CLwtSDSDataCollectorPoiSearch.h"
#include "CLwtSDSDataCollectorSearch.h"
#include "CLwtSDSDataCollectorSpellchars.h"
#include "CLwtSDSDataCollectorStrTiles.h"
#include "CLwtSDSPrepareList.h"
#include "CLwtSDSRowData.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
char *strstr(const char *text, const char *part);
}
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

struct SLwtConfiguration {
    int m_reserved[7];
    int m_iconSource;
};

class CLwtLanguageList {
public:
    CLwtLanguageList();
    ~CLwtLanguageList();
    void load(const char *text, CISLitSearchPool *pool, void *source) __asm__("FUN_09389d00");
    unsigned getAmount() const __asm__("FUN_09389cd0");
    const char *getLanguage(unsigned index) const __asm__("FUN_09389ce0");

private:
    int m_values[14];
};

extern const SLwtConfiguration lwtConfiguration __asm__("d_098749ac");
extern const char fileNotClosed[] __asm__("s_09920144");
extern const char fileNotWritten[] __asm__("s_09920184");
extern const char spellCharsLanguageNotSet[] __asm__("s_099201ac");
extern const char spellCharsFormatNotSupported[] __asm__("s_09920200");
extern const char streetListStarted[] __asm__("s_09920254");
extern const char streetListWithoutLanguage[] __asm__("s_09920284");
extern const char streetFormatNotSupported[] __asm__("s_099202d0");
extern const char streetListNotWritten[] __asm__("s_09920324");
extern const char poiListStarted[] __asm__("s_09920384");
extern const char poiLanguageNotSet[] __asm__("s_099203a8");
extern const char poiFormatNotSupported[] __asm__("s_099203f4");
extern const char poiListNotWritten[] __asm__("s_09920444");
extern const char listLanguageNotSet[] __asm__("s_09920498");
extern const char noText[] __asm__("d_099204e0");
extern const char listFormatNotWritten[] __asm__("s_099204e4");
extern const char listVersion[] __asm__("s_09920524");
extern const char listEncoding[] __asm__("s_09920528");
extern const char radiusOption[] __asm__("s_09920530");
extern const char numberFormat[] __asm__("s_09920538");
extern const char sizeOption[] __asm__("s_0992053c");
extern const char requestTypeUnknown[] __asm__("s_09920544");
extern const char requestMissing[] __asm__("s_09920590");
extern const char resultMissing[] __asm__("s_099205d0");

int SLwtPoiRequest::hasNames() const
{
    int hasNames = 0;
    if (m_names[0][0] || m_names[1][0]) {
        if (m_names[24][0])
            hasNames = 1;
    }
    return hasNames;
}

CLwtSDSPrepareList::CLwtSDSPrepareList(CLwtPoiSearchManager *manager, CLwtPoiCategorieSpeller *speller)
    : m_manager(manager), m_speller(speller), m_isLatin1(1)
{
}

CLwtSDSPrepareList::~CLwtSDSPrepareList()
{
    m_manager = 0;
    m_speller = 0;
}

int CLwtSDSPrepareList::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    if ((unsigned)m_pool->getLowestValue(0) >> 28 & 1)
        m_isLatin1 = 0;
    return isOpen;
}

int CLwtSDSPrepareList::getOption(const char *options, const char *name, char separator, char *value, unsigned size)
{
    int isFound = 0;
    if ((isSet(options) & isSet(name)) && value) {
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

int CLwtSDSPrepareList::writeFile(CLwtSDSFileIO &file, CLwtSDSFileHeader &header, ILwtSDSDataCollector &collector)
{
    int isWritten = 0;
    if (file.openFile()) {
        isWritten = 1;
        if (file.write((CLwtSDSFilePart &)header) && collector.moveToFirst()) {
            do {
                CLwtSDSRowData row(header, collector);
                isWritten = file.write(row);
            } while (isWritten && collector.moveToNext());
        }
        if (!file.closeFile()) {
            lwtTrace(lwtTraceInfo, fileNotClosed);
            isWritten = 0;
        }
    }
    if (!isWritten)
        lwtTrace(lwtTraceInfo, fileNotWritten);
    return isWritten;
}

int CLwtSDSPrepareList::createListSpellChars(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header)
{
    int isCreated = 0;
    if (!header.getLanguage()) {
        if (!header.setLanguage(&request->m_columns))
            lwtTrace(lwtTraceInfo, spellCharsLanguageNotSet);
    }
    switch (header.getFormat()) {
    case -1:
        header.setFormat(CLwtSDSFileIO::getFormatName(0));
    case 0:
        header.addColumn(CLwtSDSDataCollectorBase::ColumnText, 0);
        isCreated = 1;
        header.addColumn(CLwtSDSDataCollectorBase::ColumnStatistics, 1);
        break;
    default:
        lwtTrace(lwtTraceInfo, spellCharsFormatNotSupported, CLwtSDSFileIO::getFormatName(header.getFormat()));
        break;
    }
    char mode[ModeSize];
    int isFirst = 0;
    if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(8), OptionSeparator, mode, sizeof mode))
        isFirst = 1;
    if (isCreated) {
        CLwtSDSDataCollectorSpellchars collector(&request->m_columns, request->hasSpellFlag(SLwtSDSListRequest::FlagStatistics), isFirst);
        isCreated = writeFile(file, header, collector);
    }
    return isCreated;
}

int CLwtSDSPrepareList::createListStrFirst(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header, int radius, int maximumSize, int *size)
{
    CLwtLanguageList languages;
    const char *language = header.getLanguage();
    lwtTrace(lwtTraceInfo, streetListStarted);
    int isCreated = 1;
    switch (header.getFormat()) {
    case -1:
    case 7:
        header.setFormat(CLwtSDSFileIO::getFormatName(8));
    case 8: {
        const char *text = request->m_columns.m_columns[1].m_text ? request->m_columns.m_columns[1].m_text : request->m_columns.m_columns[0].m_text;
        languages.load(text, getLwtLitAccess()->getPool(), getLwtLitAccess()->getSource());
        for (unsigned i = 0; i < languages.getAmount(); i++) {
            CLwtSDSDataCollectorStrTiles collector(request->m_position, languages.getLanguage(i), radius, maximumSize);
            if (collector.isAvailable()) {
                language = languages.getLanguage(i);
                break;
            }
        }
        header.addColumn(CLwtSDSDataCollectorBase::ColumnOrthographicTile, 0);
        header.setFormat(CLwtSDSFileIO::getFormatName(7));
        break;
    }
    case 9:
        if (language) {
            header.addColumn(CLwtSDSDataCollectorBase::ColumnPhonemeTile, 0);
            header.setFormat(CLwtSDSFileIO::getFormatName(7));
        } else {
            isCreated = 0;
            lwtTrace(lwtTraceInfo, streetListWithoutLanguage);
        }
        break;
    default:
        isCreated = 0;
        lwtTrace(lwtTraceInfo, streetFormatNotSupported, CLwtSDSFileIO::getFormatName(header.getFormat()));
        break;
    }
    if (isCreated) {
        CLwtSDSDataCollectorStrTiles collector(request->m_position, language, radius, maximumSize);
        isCreated = writeFile(file, header, collector);
        if (isCreated)
            *size = collector.getEstimatedSize();
        else
            lwtTrace(lwtTraceInfo, streetListNotWritten);
    }
    return isCreated;
}

int CLwtSDSPrepareList::createListPoi(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header)
{
    int isCreated = 0;
    if (m_pool && m_pool->prepareTexts(&request->m_columns, 1)) {
        CISLitColumns columns = request->m_columns;
        int kind;
        lwtTrace(lwtTraceInfo, poiListStarted);
        if (!header.getLanguage()) {
            if (!header.setLanguage(request->m_columns.m_number))
                lwtTrace(lwtTraceInfo, poiLanguageNotSet);
        }
        columns.m_number = header.getCountry();
        isCreated = 1;
        switch (header.getFormat()) {
        case -1:
            header.setFormat(CLwtSDSFileIO::getFormatName(0));
        case 0:
            header.addColumn(CLwtSDSDataCollectorBase::ColumnText, 0);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnPhoneme, 1);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnPoiIdentifier, 0);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnDirection, 1);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnDistance, 1);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnPosition, 1);
            if (lwtConfiguration.m_iconSource == 1)
                header.addColumn(CLwtSDSDataCollectorBase::ColumnCategory, 1);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnIcon, 1);
            break;
        case 4:
            header.addColumn(CLwtSDSDataCollectorBase::ColumnIdentifier, 1);
            header.addColumn(CLwtSDSDataCollectorBase::ColumnPhoneme, 1);
            break;
        default:
            lwtTrace(lwtTraceInfo, poiFormatNotSupported, CLwtSDSFileIO::getFormatName(header.getFormat()));
            isCreated = 0;
            break;
        }
        if (isCreated) {
            if (request->hasListFlag(SLwtSDSListRequest::FlagPhone)) {
                header.setSortColumn(0);
                header.setContent(4);
                header.setOrder(0);
                kind = CLwtSDSDataCollectorPoi::KindList;
            } else {
                kind = CLwtSDSDataCollectorPoi::KindCategories;
                if (header.getOrder() && header.getOrder() != 2)
                    header.setOrder(0);
                header.setSortColumn(0);
                if (request->hasListFlag(SLwtSDSListRequest::FlagCategory) && request->hasListFlag(SLwtSDSListRequest::FlagSubcategory)) {
                    header.setContent(5);
                    kind = CLwtSDSDataCollectorPoi::KindSubcategories;
                } else if (request->hasListFlag(SLwtSDSListRequest::FlagNearby)) {
                    header.setContent(1);
                } else if (request->hasListFlag(SLwtSDSListRequest::FlagBrand)) {
                    header.setContent(3);
                } else if (request->hasListFlag(SLwtSDSListRequest::FlagCategory)) {
                    header.setContent(2);
                } else {
                    header.setContent(0);
                    header.setSortColumn(0);
                    header.setOrder(0);
                    kind = CLwtSDSDataCollectorPoi::KindSearch;
                }
            }
            CLwtSDSDataCollectorPoi collector(&columns, m_pool, m_iterator, m_speller, kind, header.getOrder(), request->m_isComplete, m_isLatin1);
            isCreated = writeFile(file, header, collector);
            if (!isCreated)
                lwtTrace(lwtTraceInfo, poiListNotWritten, kind);
        }
    }
    return isCreated;
}

int CLwtSDSPrepareList::createList(CISLitColumns *source, CLwtSDSFileIO &file, CLwtSDSFileHeader &header)
{
    int isCreated = 0;
    CISLitColumns columns = *source;
    if (!header.getLanguage() && !header.setLanguage(&columns) && !header.setLanguage(columns.m_number))
        lwtTrace(lwtTraceInfo, listLanguageNotSet);
    else
        columns.m_number = header.getCountry();
    if (m_pool && m_pool->prepareTexts(source, 1)) {
        isCreated = 1;
        if (header.getFormat() == 2)
            header.setLanguage(noText);
        if (file.setLocation(*source, header.getFileExtension(), header.getLanguage(), header.getFormat() == 6 ? 3 : 0) && file.isExisting()) {
            file.buildFileName();
            isCreated = 1;
        } else {
            int isSupported = 1;
            switch (header.getFormat()) {
            case 1:
            case 2:
            case 3:
            case 6:
                isSupported = 0;
                break;
            case 0:
                header.addColumn(CLwtSDSDataCollectorBase::ColumnText, 0);
                header.addColumn(CLwtSDSDataCollectorBase::ColumnPhoneme, 1);
                header.addColumn(CLwtSDSDataCollectorBase::ColumnIdentifier, 0);
                break;
            case 4:
                header.addColumn(CLwtSDSDataCollectorBase::ColumnIdentifier, 0);
                header.addColumn(CLwtSDSDataCollectorBase::ColumnPhoneme, 1);
                break;
            default:
                header.addColumn(CLwtSDSDataCollectorBase::ColumnText, 0);
                header.setFormat(CLwtSDSFileIO::getFormatName(0));
                break;
            }
            CLwtSDSDataCollectorSearch collector(m_pool->getSearch(), header.getLanguage(), m_isLatin1);
            if (isSupported)
                isCreated = writeFile(file, header, collector);
            else
                lwtTrace(lwtTraceInfo, listFormatNotWritten, header.getFormat());
        }
    }
    return isCreated;
}

int CLwtSDSPrepareList::handleRequest(CNavDataQueue *queue)
{
    int isHandled = 0;
    SLwtSDSListRequest *request = (SLwtSDSListRequest *)getRequest(queue);
    SLwtSDSNameResult *result = (SLwtSDSNameResult *)getResultMessage(request, sizeof *result, ResultType);
    if (isSet(request) & isSet(result)) {
        char *resultName = result->m_name;
        *resultName = 0;
        CLwtSDSFileIO file;
        CLwtSDSFileHeader header;
        char option[TextSize];
        if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(7), OptionSeparator, option, sizeof option)) {
            const char *name = file.findFile(option);
            if (name)
                copyLitText(resultName, name, SLwtSDSNameResult::NameSize);
        } else {
            file.setFileName(noText);
            header.setVersion(listVersion);
            header.setEncoding(listEncoding);
            header.setUtf8(m_isLatin1 ^ 1);
            header.setSeparator(OptionSeparator);
            header.setFormat(CLwtSDSFileIO::getFormatName(-1));
            if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(1), OptionSeparator, option, sizeof option))
                header.setLanguage(option);
            if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(2), OptionSeparator, option, sizeof option))
                header.setFormat(option);
            else
                header.setFormat(CLwtSDSFileIO::getFormatName(0));
            if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(3), OptionSeparator, option, sizeof option)
                || getOption(request->m_options, CLwtSDSFileIO::getOptionName(4), OptionSeparator, option, sizeof option))
                file.setFileName(option);
            if (getOption(request->m_options, CLwtSDSFileIO::getOptionName(5), OptionSeparator, option, sizeof option))
                header.setOrder(option);
            int *size = request->m_size;
            int radius = 0;
            int maximumSize = 0;
            *resultName = 0;
            int isCreated;
            switch (getListType(request)) {
            case 1:
                isCreated = createList(&request->m_columns, file, header);
                break;
            case 2:
                header.setSelection(request->m_selection);
                isCreated = createListPoi(request, file, header);
                break;
            case 3:
                if (getOption(request->m_options, radiusOption, OptionSeparator, option, sizeof option))
                    scanText(option, numberFormat, &radius);
                if (getOption(request->m_options, sizeOption, OptionSeparator, option, sizeof option))
                    scanText(option, numberFormat, &maximumSize);
                isCreated = createListStrFirst(request, file, header, radius, maximumSize, (int *)&size);
                break;
            case 5:
                isCreated = createListSpellChars(request, file, header);
                break;
            default:
                lwtTrace(lwtTraceInfo, requestTypeUnknown);
                isCreated = 0;
                break;
            }
            if (isCreated)
                copyLitText(resultName, file.getFileName(), SLwtSDSNameResult::NameSize);
        }
        releaseResultMessage(request, sizeof *result);
        isHandled = 1;
    } else {
        if (!request)
            lwtTrace(lwtTraceInfo, requestMissing);
        if (!result)
            lwtTrace(lwtTraceInfo, resultMissing);
    }
    return isHandled;
}

