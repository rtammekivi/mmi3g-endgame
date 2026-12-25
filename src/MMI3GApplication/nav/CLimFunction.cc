/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimLocationC1Ev=0x08ccdc4c sscanf=0x0804b4d8 sprintf=0x0804bf58 strncpy=0x0804b1ac memcpy=0x08049910 */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" char *strncpy(char *target, const char *source, unsigned size);

inline void *operator new(unsigned, void *memory) throw() { return memory; }

extern const char s_convertError[] __asm__("s_0991d590");
extern const char s_useCenter[] __asm__("s_0991d5d0");
extern const char s_position[] __asm__("s_0991d634");
extern const char s_number[] __asm__("s_0991d63c");
extern const char s_skipRoute[] __asm__("s_0991d640");
extern const char s_filterValue[] __asm__("s_0991d650");
extern const char litSeparator __asm__("d_09a5c14c");

class CLimPathReader;

class CLimLocation : public CISLitColumns {
public:
    CLimLocation();
};

int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
void copyLitTextRotated(const char *source, char *target, int size, int separator) __asm__("FUN_08cd0238");
int guidanceLanguage() __asm__("FUN_08edb268");
void clearSearch(SLimSearch *search) __asm__("FUN_08f06468");
void setJob(SLimSearch *search, const SLimJob *job) __asm__("FUN_08f03ef0");
void readPoiFlags(SLimSearch *search, const SLimJob *job) __asm__("FUN_08f06490");
CLimPathReader *getPathReader() __asm__("FUN_08efcf20");
int readPath(CLimPathReader *reader, const CLimFilter *filter) __asm__("FUN_08efd000");
int hasTypeSearch(const CLimPoiSearcher *searcher) __asm__("FUN_08f03f04");

static inline int isNameCharacter(int character)
{
    return character && character != '\t';
}

static inline const char *findTab(const char *text)
{
    while (isNameCharacter(*text))
        text++;
    return text;
}

int CLimFunction::createRequest(SLimJob *job)
{
    job->m_data = (SLimLwtData *)navQueue_reserve(m_writer, 5124);
    if (job->m_data) {
        job->m_request = (SLimLwtRequest *)job->m_data;
        job->m_requestSize = 5124;
        job->m_request->m_kind = 0;
        new (job->m_data->getColumns()) CLimLocation;
    }
    return job->m_data != 0;
}

int CLimFunction::run(SLimMostRequest *request, CLimFilter *filter)
{
    int result = -1;
    SLimJob *job = m_jobs->takeFree();
    if (((m_24 ^ 1) & 1) || createRequest(job)) {
        int isRead = (unsigned)m_24 >> 1 & 1;
        if (job->setFilter(filter, isRead, isEmptyAllowed())) {
            if (job->m_isContinued) {
                CISLitColumns columns = *job->m_data->getColumns();
                releaseRequest();
                result = startContinuedJob(request, job, &columns);
            } else {
                result = startJob(request, job);
            }
        } else {
            navTrace(&limTrace, 0, s_convertError);
            job->m_state = 0;
        }
        int isDone = result == 1 || result == -1;
        if (isDone)
            releaseRequest();
    }
    return result;
}

int CLimFunction::writeEntries(const CISLitColumns *columns, SLimEntry *entries, int hasCountry, int isFull, int isCenterAllowed)
{
    SLimEntries *list = (SLimEntries *)entries;
    int lastKind = 0;
    unsigned short amount;
    for (amount = 0; amount < 8; amount++) {
        list->m_entries[amount].m_kind = 0;
        list->m_entries[amount].m_text[0] = 0;
        list->m_entries[amount].m_value = 0;
    }
    amount = 0;
    if (hasCountry && columns->m_columns[1].m_text[0]) {
        list->m_entries[amount].m_kind = 1;
        lastKind = 1;
        copyLitText(list->m_entries[amount].m_text, columns->m_columns[1].m_text, sizeof(list->m_entries[0].m_text));
        list->m_entries[amount].m_value = 0;
        amount++;
    }
    const CISLitArea *area = columns->getArea(34);
    if (area) {
        int longitude = area->m_position.m_x;
        int latitude = area->m_position.m_y;
        if (!longitude && !latitude) {
            if (isCenterAllowed) {
                longitude = (area->m_lower.m_x + area->m_upper.m_x) / 2;
                latitude = (area->m_lower.m_y + area->m_upper.m_y) / 2;
                navTrace(&limTrace, 1, s_useCenter, longitude, latitude);
            }
        }
        int x, y;
        if (!convertCoordinates(3, longitude, latitude, 5, &x, &y) && (x || y)) {
            list->m_entries[amount].m_kind = 124;
            lastKind = 124;
            sprintf(list->m_entries[amount].m_text, s_position, x, y);
            list->m_entries[amount].m_value = 0;
            amount++;
        }
    }
    if (isFull) {
        if (columns->m_columns[3].m_text[0]) {
            list->m_entries[amount].m_kind = 2;
            lastKind = 2;
            copyLitTextRotated(columns->m_columns[3].m_text, list->m_entries[amount].m_text, sizeof(entries->m_text), litSeparator);
            list->m_entries[amount].m_value = 0;
            amount++;
        }
        if (columns->m_columns[6].m_text[0]) {
            list->m_entries[amount].m_kind = 16;
            lastKind = 16;
            copyLitTextRotated(columns->m_columns[6].m_text, list->m_entries[amount].m_text, sizeof(entries->m_text), litSeparator);
            list->m_entries[amount].m_value = 0;
            amount++;
        }
    }
    if (columns->m_columns[24].m_text[0]) {
        list->m_entries[amount].m_kind = 3;
        lastKind = 3;
        copyLitTextRotated(columns->m_columns[24].m_text, list->m_entries[amount].m_text, sizeof(entries->m_text), litSeparator);
        list->m_entries[amount].m_value = 0;
        amount++;
    }
    if (columns->m_columns[26].m_text[0]) {
        list->m_entries[amount].m_kind = 4;
        lastKind = 4;
        copyLitTextRotated(columns->m_columns[26].m_text, list->m_entries[amount].m_text, sizeof(entries->m_text), litSeparator);
        list->m_entries[amount].m_value = 0;
        amount++;
    }
    if (columns->m_columns[27].m_text[0]) {
        list->m_entries[amount].m_kind = 5;
        lastKind = 5;
        copyLitTextRotated(columns->m_columns[27].m_text, list->m_entries[amount].m_text, sizeof(entries->m_text), litSeparator);
        list->m_entries[amount].m_value = 0;
        amount++;
    }
    return lastKind;
}

void CLimFunction::readEntries(CLimFilter *filter, SLimEntry *entries)
{
    unsigned char i = 0;
    filter->rewind();
    do {
        if (!filter->next(&entries->m_kind, entries->m_text, sizeof(entries->m_text)))
            break;
        entries++;
        i++;
    } while (i < 8);
    if (i < 8)
        entries->m_kind = 0;
}

int CLimFunction::cutNumber(char *text)
{
    int number = 0;
    if (text) {
        while (isNameCharacter(*text))
            text++;
        if (*text++ == '\t' && *text++ == '#') {
            if (sscanf(text, s_number, &number) != 1)
                number = 0;
            text -= 2;
            *text = 0;
        }
    }
    return number;
}

int CLimFunction::updateState(SLimSearch *search, const char *text)
{
    int result;
    int isFinal = search->m_5252[1] == 4 || !text;
    if (isFinal)
        result = 0;
    else {
        result = !*text;
        text = findTab(text);
        if (*text++ == '\t' && *text++ == '#') {
            int type;
            result = 0;
            if (sscanf(text, s_number, &type) == 1) {
                switch (type) {
                case 20:
                    if (!search->m_5252[1])
                        search->m_5252[1] = 1;
                    result = 1;
                    break;
                case 2:
                    if ((unsigned)search->m_5252[1] < 2)
                        search->m_5252[1] = 2;
                    result = 1;
                    break;
                case 1:
                    if (search->m_5252[1] == 2 || search->m_5252[1] == 3) {
                        search->m_5252[1] = 4;
                        result = 1;
                    }
                    break;
                default:
                    if (isLitTextAttribute(type) && search->m_5252[1] == 2) {
                        search->m_5252[1] = 3;
                        result = 1;
                    }
                    break;
                }
            }
        }
    }
    return result;
}

int CLimFunction::readFilter(const SLimJob *job, SLimSearch *search)
{
    clearSearch(search);
    CLimFilter *filter = (CLimFilter *)&job->m_filter;
    if (!filter->getPosition(&search->m_x, &search->m_y, 124, 0))
        return 0;
    search->m_kind = filter->getState();
    setJob(search, job);
    search->m_8 = guidanceLanguage();
    readPoiFlags(search, job);
    search->m_1156 = 0;
    char text[120];
    char value[256];
    int number;
    int kind;
    if (filter->getText(123, text, sizeof(text)) && sscanf(text, s_number, &number) == 1)
        search->m_area = number * 10;
    if (filter->getText(198, text, sizeof(text)) && sscanf(text, s_number, &number) == 1)
        search->m_limit = number * 10;
    if (filter->findNumber(s_skipRoute, &search->m_skipRoute))
        search->m_skipRoute *= 10;
    else
        search->m_skipRoute = 0;
    if (!filter->findNumber(s_filterValue, &search->m_filterValue))
        search->m_filterValue = 0;
    kind = 0;
    value[0] = 0;
    filter->rewind();
    while (filter->next(&kind, value, sizeof(value))) {
        if (value[0] && (kind == 4096 || kind == 4097))
            strncpy(search->m_text[0], value, sizeof(search->m_text[0]));
    }
    filter->getText(515, search->m_names[1], sizeof(search->m_names[1]));
    filter->getText(513, search->m_names[2], sizeof(search->m_names[2]));
    if (filter->isList())
        return readList(job, search);
    search->m_first = filter->readName(search->m_names[0], sizeof(search->m_names[0]), 0);
    search->m_last = filter->readName(search->m_names[0], sizeof(search->m_names[0]), 1);
    return 1;
}

int CLimFunction::readNearFilter(const SLimJob *job, SLimSearch *search, const CISLitColumns *columns)
{
    int result = 0;
    if (job->m_data) {
        clearSearch(search);
        const CLimFilter *filter = &job->m_filter;
        setJob(search, job);
        search->m_8 = guidanceLanguage();
        readPoiFlags(search, job);
        memcpy(search->m_columns, columns->m_columns, sizeof(search->m_columns));
        int x = 0;
        int y = 0;
        if (filter->getPosition(&x, &y, 383, 1) == 1) {
            search->m_x = x;
            search->m_y = y;
            if (job->m_lastColumn) {
                copyLitText(search->m_names[0], columns->m_columns[job->m_lastColumn].m_text, sizeof(search->m_names[0]));
                search->m_columns[job->m_lastColumn][0] = 0;
                short i;
                for (i = job->m_lastColumn - 1; i > 6; i--) {
                    const char *text = findTab(search->m_columns[i]);
                    if (*text++ == '\t' && *text++ == '#')
                        copyLitText(search->m_columns[i], text, sizeof(search->m_columns[i]));
                }
                if (job->m_isNear || job->m_childState) {
                    switch (job->m_childState) {
                    case 0:
                        search->m_isNear = 1;
                        break;
                    case 1:
                        search->m_isNear = 2;
                        copyLitText(search->m_916[1], columns->m_columns[22].m_text, sizeof(search->m_916[1]));
                        break;
                    case 2:
                        search->m_isNear = 3;
                        copyLitText(search->m_916[0], columns->m_columns[22].m_text, sizeof(search->m_916[0]));
                        break;
                    case 3:
                        search->m_isNear = 4;
                        copyLitText(search->m_916[0], columns->m_columns[22].m_text, sizeof(search->m_916[0]));
                        copyLitText(search->m_916[1], columns->m_columns[23].m_text, sizeof(search->m_916[1]));
                        break;
                    case 4:
                        search->m_isNear = 5;
                        break;
                    }
                    for (i = job->m_lastColumn + 1; i < 34; i++)
                        search->m_columns[i][0] = 0;
                }
            }
            search->m_kind = filter->getState();
            filter->getText(515, search->m_names[1], sizeof(search->m_names[1]));
            filter->getText(513, search->m_names[2], sizeof(search->m_names[2]));
            char text[120];
            int number;
            if (filter->getText(123, text, sizeof(text)) && sscanf(text, s_number, &number) == 1)
                search->m_nearArea = number * 10;
            if (filter->getText(198, text, sizeof(text)) && sscanf(text, s_number, &number) == 1)
                search->m_nearLimit = number * 10;
            if (filter->findNumber(s_skipRoute, &search->m_nearSkipRoute))
                search->m_nearSkipRoute *= 10;
            else
                search->m_nearSkipRoute = 0;
            result = 0;
            if (search->m_kind != 5 || (search->m_nearLimit && search->m_nearArea))
                result = 1;
        }
    }
    return result;
}

int CLimFunction::accepts(const CLimFilter *filter)
{
    int result = 1;
    int kind;
    ((CLimFilter *)filter)->rewind();
    while (result && ((CLimFilter *)filter)->next(&kind, 0, 0)) {
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 16:
        case 123:
        case 124:
        case 127:
        case 198:
        case 271:
        case 383:
        case 515:
        case 517:
        case 523:
        case 1280:
        case 4096:
        case 4097:
            break;
        default:
            result = 0;
            if (filter->isCategory(kind) || acceptsKind(kind))
                result = 1;
            break;
        }
    }
    return result;
}

int CLimFunction::getKind(int index)
{
    int kind = 0;
    switch (index) {
    case 0:
        kind = 271;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
    case 29:
        kind = 6;
        break;
    case 3:
    case 30:
        kind = 2;
        break;
    case 4:
        kind = 517;
        break;
    case 24:
        kind = 3;
        break;
    case 26:
    case 32:
        kind = 4;
        break;
    case 27:
    case 33:
        kind = 5;
        break;
    case 6:
        kind = 16;
        break;
    case 19:
        kind = 1280;
        break;
    case 7:
        kind = 4096;
        break;
    case 5:
    case 25:
    case 28:
    case 31:
        kind = 127;
        break;
    }
    return kind;
}

int CLimFunction::readList(const SLimJob *job, SLimSearch *search)
{
    CLimFilter *filter = (CLimFilter *)&job->m_filter;
    int result = 1;
    char text[120];
    int kind;
    search->m_isExact = 1;
    filter->rewind();
    while (filter->next(&kind, text, sizeof(text))) {
        if (kind == 4096)
            break;
        if (kind == 4097)
            result = 0;
    }
    if (result) {
        int hasName = 0;
        int hasLast = 0;
        int hasType = 0;
        int isRunning = 1;
        do {
            switch (kind) {
            case 4096:
                if (search->m_5252[1] == 4) {
                    if (readPath(getPathReader(), &job->m_filter) < 0)
                        result = 0;
                    isRunning = 0;
                    hasName = 0;
                    search->m_5252[0] = 0;
                } else {
                    result = search->m_5252[0] ? 0 : updateState(search, text);
                    if (result) {
                        search->m_5252[0] = 1;
                        hasName = *text != 0;
                    }
                    search->m_names[0][0] = 0;
                }
                break;
            case 4097:
                result = search->m_5252[0];
                if (result) {
                    search->m_5252[0] = 0;
                    if (search->m_5252[1] == 4)
                        copyLitTextRotated(text, search->m_names[0], sizeof(search->m_names[0]), litSeparator);
                    else
                        copyLitText(search->m_names[0], text, sizeof(search->m_names[0]));
                    if (search->m_5252[1] == 1) {
                        search->m_type = cutNumber(search->m_names[0]);
                        hasType = 1;
                    } else if (search->m_5252[1] == 2) {
                        search->m_first = cutNumber(search->m_names[0]);
                    } else if (search->m_5252[1] == 3) {
                        search->m_last = cutNumber(search->m_names[0]);
                        hasLast = 1;
                    }
                }
                break;
            }
        } while (((CLimFilter *)&job->m_filter)->next(&kind, text, sizeof(text)) && isRunning);
        if (result) {
            result = 0;
            if (!hasType || hasTypeSearch(m_searcher)) {
                result = 1;
                if (search->m_5252[0]) {
                    if (hasName) {
                        switch (search->m_5252[1]) {
                        case 1:
                            search->m_5252[1] = 0;
                            break;
                        case 2:
                            search->m_5252[1] = hasType;
                            break;
                        case 3:
                            search->m_5252[1] = 2;
                            break;
                        case 4:
                            search->m_5252[1] = hasLast ? 3 : 2;
                            break;
                        }
                    }
                }
            }
        }
    }
    return result;
}
