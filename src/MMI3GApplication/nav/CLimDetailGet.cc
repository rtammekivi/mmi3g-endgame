/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c strcpy=0x08048cd0 memset=0x0804b7cc sscanf=0x0804b4d8 __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 sprintf=0x0804bf58 _ZN13CLimDetailGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f01584 _ZTV13CLimDetailGet=0x0991cd6c */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" unsigned strlen(const char *text);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" void *memset(void *target, int value, unsigned size);

extern const char s_position[] __asm__("s_0991cdb0");
extern const char s_area[] __asm__("s_0991cdb8");
extern const char s_distance[] __asm__("s_0991cdc8");
extern const char s_angle[] __asm__("s_0991cdcc");
extern const char s_road[] __asm__("s_0991cdd0");
extern const char s_noDetails[] __asm__("s_0991cdd8");
extern const char s_errorSent[] __asm__("s_0991cdf0");
extern const char s_init[] __asm__("s_0991ce30");
extern const char s_noResult[] __asm__("s_0991cf2c");
extern const char s_poiSendError[] __asm__("s_0991ce6c");
extern const char s_noPoiResult[] __asm__("s_0991cea8");
extern const char s_houseRange[] __asm__("s_0991cee4");
extern const char s_noSpecialResult[] __asm__("s_0991ceec");
extern const char s_noText[] __asm__("s_0991cf68");
extern const char s_areaFormat[] __asm__("s_0991cfe8");
extern const char s_empty[] __asm__("s_0991cff4");
extern const char s_navIdSendError[] __asm__("s_0991cff8");
extern const char s_noNavIdResult[] __asm__("s_0991d030");
extern const char s_requestError[] __asm__("s_0991d068");
extern char litSeparator __asm__("d_09a5c14c");

struct STmcPosition {
    int m_x;
    int m_y;
    int m_8;
};

struct SLimArea {
    int m_0[2];
    SLimPosition m_first;
    SLimPosition m_last;
};

struct SLimNames {
    int m_0[4];
    char m_names[34][120];

    const char *getName(int index) const { return m_names[index]; }
};

struct SLimPlaceMessage {
    SLwtMessage m_header;
    int m_error;
    CISLitColumns m_columns;
};

struct SLimPart {
    short m_0;
    unsigned short m_next;
    char m_name[120];
    char m_text[120];
};

struct SLimEntryMessage {
    SLwtMessage m_header;
    int m_error;
    int m_isValid;
    union {
        char m_text[256];
        struct {
            char m_from[16];
            char m_to[16];
        };
        struct {
            char m_country[120];
            char m_town[120];
            char m_code[16];
            char m_secondCode[16];
            char m_district[16];
            char m_house[16];
            char m_name[256];
            char m_secondName[1536];
            SLimArea m_area;
        };
        char m_names[2][256];
    };
};

struct SLimMostError {
    unsigned m_number;
};

extern const STmcPosition tmcNoPosition __asm__("d_0943586c");

int readNoteText(char *text, int size, unsigned short kind, const SLimPosition *position, const char *name, int fifth, int sixth,
                 int seventh, int eighth, int ninth) __asm__("FUN_08eddfa4");
void writePositionNote(char *text, int kind, const STmcPosition *position, const char *name, int fifth, int sixth, int seventh,
                      int eighth, int ninth) __asm__("FUN_08eddb34");
int convertNote(const char *note, char *text, int size) __asm__("FUN_08eddc3c");
int updatePosition(STmcPosition *position) __asm__("FUN_0827c314");
unsigned getUsed(const CLimDescriptions *builder) __asm__("FUN_08f014f4");
unsigned getSpace(const CLimDescriptions *builder) __asm__("FUN_08f014e0");
unsigned getLength(const SLimPart *part) __asm__("FUN_08f01534");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
void clearPhone(SLimSearch *search) __asm__("FUN_08f01568");
const SLimPart *getNextPart(const SLimPart *part) __asm__("FUN_08f01514");
int writeColumnNote(const CISLitColumns *columns, char *target, int size, int x, int y, char separator, int column)
    __asm__("FUN_08f061fc");

class CLimDetailGet : public CLimFunction {
public:
    CLimDetailGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    void roundDistance(int *distance) __asm__("FUN_08f01480");
    void roundAngle(short *angle) __asm__("FUN_08f014a8");
    void addPosition(const SLimPosition *position) __asm__("FUN_08f0163c");
    void addArea(const SLimArea *area) __asm__("FUN_08f016c4");
    void addPoint(int x, int y) __asm__("FUN_08f01784");
    void addDirection(int distance, short angle) __asm__("FUN_08f017fc");
    void addRoad(const SLimRoad *road) __asm__("FUN_08f0188c");
    void addLines(const char *text, unsigned flags) __asm__("FUN_08f01924");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f01ab0");
    void addNames(const SLimNames *names) __asm__("FUN_08f01b24");
    int start(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f01b8c");
    int startNear(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08f01c4c");
    int initResult(unsigned number) __asm__("FUN_08f01cdc");
    int sendResult() __asm__("FUN_08f01e50");
    void handlePoi(SLimJob *job, const SLwtMessage *message) __asm__("FUN_08f01e94");
    void handleEntry(const SLwtMessage *message, SLimJob *job) __asm__("FUN_08f0217c");
    void addNumber(int kind, int number) __asm__("FUN_08f018dc");
    void sendNavId(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f02558");
    int handleRequest(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f02818");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f023a8");

private:
    CLimDescriptions m_builder;
    SLimList *m_result;
    int m_listSize;
};

void CLimDetailGet::roundDistance(int *distance)
{
    *distance = (*distance + 5) / 10;
}

void CLimDetailGet::roundAngle(short *angle)
{
    *angle = (unsigned char)((*angle * 256 + 69300) / 360);
}

const SLimPart *getNextPart(const SLimPart *part)
{
    return part->m_next ? (const SLimPart *)((const char *)part + part->m_next) : 0;
}

CLimDetailGet::CLimDetailGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_listSize = 912;
    m_result = 0;
}

void CLimDetailGet::addArea(const SLimArea *area)
{
    if (area->m_last.m_x || area->m_last.m_y || area->m_first.m_x || area->m_first.m_y) {
        char text[128];
        int x, y, lastX, lastY;
        convertCoordinates(3, area->m_first.m_x, area->m_first.m_y, 5, &x, &y);
        convertCoordinates(3, area->m_last.m_x, area->m_last.m_y, 5, &lastX, &lastY);
        sprintf(text, s_area, x, y, lastX, lastY);
        m_builder.add(text, 385, 0, 1);
    }
}

void CLimDetailGet::addPoint(int x, int y)
{
    int isSet = x && y;
    if (isSet) {
        char text[64];
        int targetX, targetY;
        convertCoordinates(3, x, y, 5, &targetX, &targetY);
        sprintf(text, s_position, targetX, targetY);
        m_builder.add(text, 124, 0, 1);
    }
}

void CLimDetailGet::addDirection(int distance, short angle)
{
    char text[32];
    roundDistance(&distance);
    roundAngle(&angle);
    sprintf(text, s_distance, distance);
    m_builder.add(text, 123, 0, 1);
    sprintf(text, s_angle, angle);
    m_builder.add(text, 259, 0, 1);
}

void CLimDetailGet::addRoad(const SLimRoad *road)
{
    char text[32];
    sprintf(text, s_road, road->m_0, road->m_4);
    m_builder.add(text, 283, 0, 1);
}

void CLimDetailGet::addLines(const char *text, unsigned flags)
{
    if (text) {
        unsigned short i = 0;
        unsigned short length = strlen(text);
        while (i < length) {
            char line[256];
            unsigned short size = 0;
            while (i < length && text[i] != '\n')
                line[size++] = text[i++];
            if (size > 255)
                continue;
            line[size] = 0;
            int kind = 0;
            switch (line[0]) {
            case '0':
                if (flags & 1)
                    kind = 6;
                break;
            case '1':
                if (flags >> 1 & 1)
                    kind = 2;
                break;
            case '2':
                if (flags >> 2 & 1)
                    kind = 3;
                break;
            case '3':
                if (flags >> 3 & 1)
                    kind = 5;
                break;
            case '4':
                if (flags >> 4 & 1)
                    kind = 8;
                break;
            case '5':
                if (flags >> 5 & 1)
                    kind = 257;
                break;
            case '6':
                if (flags >> 6 & 1)
                    kind = 258;
                break;
            case '7':
                if (flags >> 7 & 1)
                    kind = 23;
                break;
            case '8':
                if (flags >> 8 & 1)
                    kind = 1;
                break;
            case '9':
                if (flags >> 9 & 1)
                    kind = 127;
                break;
            }
            if (kind)
                m_builder.add(line + 1, kind, 0, 1);
            i++;
        }
    }
}

void CLimDetailGet::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 47;
        error->m_result = -1;
        strcpy(error->m_text, s_noDetails);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_errorSent, number);
    }
}

void CLimDetailGet::addNames(const SLimNames *names)
{
    for (unsigned short i = 0; i < 34; i++) {
        const char *name = names->getName(i);
        if (*name) {
            int kind = getKind(i);
            m_builder.add(name, kind, 0, 1);
        }
    }
}

int CLimDetailGet::start(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search) && search.m_names[0][0] && (!search.m_isExact || !search.m_5252[0])) {
        search.m_16 = 3;
        search.m_20 = 45;
        job->m_values[0] = 0;
        if (search.m_kind == 2) {
            char text[120];
            if (job->m_filter.getText(123, text, sizeof(text))) {
                int isEmpty = !*text || *text == '0';
                if (isEmpty)
                    clearPhone(&search);
            }
        }
        result = m_searcher->getPoiDetails(&search) ? 0 : -1;
    }
    return result;
}

int CLimDetailGet::startNear(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns)
{
    int result = -1;
    SLimSearch search;
    if (!job->m_isNear && readNearFilter(job, &search, columns) && ((!search.m_isNear && search.m_names[0][0]) || search.m_916[1][0])) {
        search.m_16 = 3;
        search.m_20 = 45;
        job->m_values[0] = 0;
        result = m_searcher->getPoiDetails(&search) ? 0 : -1;
    }
    return result;
}

int CLimDetailGet::initResult(unsigned number)
{
    SLimListResult *result = (SLimListResult *)reserveResult(sizeof(SLimListResult));
    if (result) {
        m_result = &result->m_list;
        m_result->m_4 = 0;
        m_result->m_amount = 0;
        m_builder.init(m_result->m_data, sizeof(m_result->m_data));
        result->m_number = number;
        result->m_type = 47;
    } else {
        m_result = 0;
    }
    navTrace(&limTrace, 3, s_init, number, result ? 'D' : 'F');
    return result != 0;
}

int CLimDetailGet::handleLwtResult(SLimJob *job)
{
    if (job->m_values[0]) {
        handleEntry(job->m_message, job);
    } else if (job->m_message->m_size == 5) {
        handlePoi(job, job->m_message);
    } else if (initResult(job->m_filter.getNumber())) {
        const CISLitColumns *columns = &((const SLimPlaceMessage *)job->m_message)->m_columns;
        if (columns->m_type != 36) {
            addNames((const SLimNames *)columns);
            const CISLitArea *area = columns->getArea(job->m_kind);
            if (area) {
                int x = area->m_position.m_x;
                int y = area->m_position.m_y;
                if (!x && !y) {
                    if ((job->m_kind == 2 || job->m_kind == 3 || job->m_kind == 5) != 0 || job->m_kind == 4) {
                        x = (area->m_lower.m_x + area->m_upper.m_x) / 2;
                        y = (area->m_lower.m_y + area->m_upper.m_y) / 2;
                    }
                }
                addPoint(x, y);
                char text[64];
                if (writeColumnNote(columns, text, sizeof(text), x, y, litSeparator, 34))
                    m_builder.add(text, 121, 0, 1);
                if (job->m_filter.has(385))
                    addArea((const SLimArea *)area);
            }
        }
        sendResult();
    } else {
        navTrace(&limTrace, 0, s_noResult);
        cancel(job->m_filter.getNumber());
    }
    return 1;
}

void CLimDetailGet::handlePoi(SLimJob *job, const SLwtMessage *lwtMessage)
{
    const SLimPoiMessage *message = (const SLimPoiMessage *)lwtMessage;
    if (initResult(job->m_filter.getNumber())) {
        if (message->m_isValid) {
            addPoint(message->m_position.m_x, message->m_position.m_y);
            addDirection(message->m_distance, message->m_angle);
            const char *street = message->m_street;
            const char *town = message->m_town;
            const char *house = message->m_house;
            const char *fullName = message->m_name;
            char name[120];
            copyLitText(name, fullName, sizeof(name));
            char *end = name;
            while ((*end && *end != '\t') != 0)
                end++;
            *end = 0;
            if (*town && *street && *house) {
                m_builder.add(street, 4096, 0, 1);
                m_builder.add(house, 4097, 0, 1);
                m_builder.add(town, 4096, 0, 1);
                if (job->m_filter.getState() == 4 || job->m_filter.getState() == 5)
                    m_builder.add(name, 4097, 0, 1);
                else
                    m_builder.add(fullName, 4097, 0, 1);
            }
            addRoad(&message->m_road);
            addNumber(282, message->m_region);
            addNumber(520, message->m_category);
            addLines(message->m_text, ~128);
            char note[64];
            readNoteText(note, sizeof(note), message->m_category + 1281, &message->m_position, name, 0, 0, 0, 0, 0);
            m_builder.add(note, 121, 0, 1);
            if (message->m_hasParts) {
                const SLimPart *part = (const SLimPart *)message->m_parts;
                unsigned used = getUsed(&m_builder) * 2 + 6;
                for (; part; part = getNextPart(part)) {
                    if (used + getLength(part) <= getSpace(&m_builder)) {
                        m_builder.add(part->m_name, 4096, 0, 1);
                        m_builder.add(part->m_text, 4097, 0, 1);
                    }
                }
            }
        }
        if (!sendResult()) {
            navTrace(&limTrace, 0, s_poiSendError);
            cancel(job->m_filter.getNumber());
        }
    } else {
        navTrace(&limTrace, 0, s_noPoiResult);
        cancel(job->m_filter.getNumber());
    }
}

void CLimDetailGet::handleEntry(const SLwtMessage *lwtMessage, SLimJob *job)
{
    const SLimEntryMessage *message = (const SLimEntryMessage *)lwtMessage;
    if (message->m_isValid && initResult(job->m_filter.getNumber())) {
        char text[100];
        switch (job->m_values[0]) {
        case 1:
            m_builder.add(message->m_country, 271, 0, 0);
            m_builder.add(message->m_town, 1, 0, 0);
            m_builder.add(message->m_code, 263, 0, 0);
            m_builder.add(message->m_secondCode, 262, 0, 0);
            m_builder.add(message->m_district, 279, 0, 0);
            m_builder.add(message->m_house, 8, 0, 0);
            addPosition((const SLimPosition *)&message->m_area);
            if (job->m_filter.has(385))
                addArea(&message->m_area);
            m_builder.add(message->m_name, 518, 0, 0);
            m_builder.add(message->m_secondName, 519, 0, 0);
            break;
        case 2:
            sprintf(text, s_houseRange, message->m_from, message->m_to);
            m_builder.add(text, 5, 0, 1);
            break;
        case 3:
            m_builder.add(message->m_text, 280, 0, 1);
            break;
        case 4:
            m_builder.add(message->m_text, 516, 0, 1);
            break;
        case 5:
            m_builder.add(message->m_text, 518, 0, 1);
            if (job->m_filter.has(519))
                m_builder.add(message->m_names[1], 519, 0, 1);
            break;
        }
        sendResult();
    } else {
        if (message->m_isValid)
            navTrace(&limTrace, 0, s_noSpecialResult);
        cancel(job->m_filter.getNumber());
    }
}

void CLimDetailGet::sendNavId(const SLimMostRequest *request, SLimJob *job)
{
    if (initResult(job->m_filter.getNumber())) {
        CISLitColumns *columns = job->m_data->getColumns();
        char text[128];
        SLimPosition corners[2];
        text[0] = *s_noText;
        memset(text + 1, 0, sizeof(text) - 1);
        if (job->m_filter.getText(385, text, sizeof(text))) {
            if (sscanf(text, s_areaFormat, &corners[0].m_x, &corners[0].m_y, &corners[1].m_x, &corners[1].m_y) == 4) {
                int x, y, lastX, lastY;
                convertCoordinates(5, corners[0].m_x, corners[0].m_y, 3, &x, &y);
                convertCoordinates(5, corners[1].m_x, corners[1].m_y, 3, &lastX, &lastY);
                columns->m_areas[2].m_lower.m_x = x;
                columns->m_areas[2].m_upper.m_x = lastX;
                columns->m_areas[2].m_lower.m_y = y;
                columns->m_areas[2].m_upper.m_y = lastY;
            }
        }
        STmcPosition position = tmcNoPosition;
        job->m_filter.getPosition(&position.m_x, &position.m_y, 124, 0);
        updatePosition(&position);
        int isFound;
        if (job->m_filter.getLastKind() == 124) {
            char note[64];
            writePositionNote(note, 124, &position, s_empty, 0, 0, 0, 0, 0);
            isFound = convertNote(note, text, sizeof(text)) > 0;
        } else {
            int column = 34;
            if (job->m_filter.hasEmpty(5))
                column = 27;
            else if (job->m_filter.hasEmpty(4))
                column = 26;
            isFound = writeColumnNote(columns, text, sizeof(text), position.m_x, position.m_y, litSeparator, column);
        }
        if (isFound)
            m_builder.add(text, 121, 0, 1);
        if (job->m_filter.getText(124, text, sizeof(text)))
            m_builder.add(text, 124, 0, 1);
        if (!sendResult()) {
            navTrace(&limTrace, 0, s_navIdSendError);
            cancel(job->m_filter.getNumber());
        }
    } else {
        navTrace(&limTrace, 0, s_noNavIdResult);
        cancel(job->m_filter.getNumber());
    }
}

void CLimDetailGet::addPosition(const SLimPosition *position)
{
    char text[128];
    int x, y;
    x = position->m_x;
    y = position->m_y;
    if (position->m_x || position->m_y) {
        convertCoordinates(3, x, y, 5, &x, &y);
        sprintf(text, s_position, position->m_x, position->m_y);
        m_builder.add(text, 124, 0, 1);
    }
}
