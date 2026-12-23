/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c strcpy=0x08048cd0 strlen=0x0804cc08 sprintf=0x0804bf58 _ZN13CLimDetailGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f01584 _ZTV13CLimDetailGet=0x0991cd6c */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" unsigned strlen(const char *text);
extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_position[] __asm__("s_0991cdb0");
extern const char s_area[] __asm__("s_0991cdb8");
extern const char s_distance[] __asm__("s_0991cdc8");
extern const char s_angle[] __asm__("s_0991cdcc");
extern const char s_road[] __asm__("s_0991cdd0");
extern const char s_noDetails[] __asm__("s_0991cdd8");
extern const char s_errorSent[] __asm__("s_0991cdf0");
extern const char s_init[] __asm__("s_0991ce30");
extern const char s_noResult[] __asm__("s_0991cf2c");
extern char litSeparator __asm__("d_09a5c14c");

struct STmcPosition {
    int m_x;
    int m_y;
    int m_8;
};

struct SLimPosition {
    int m_x;
    int m_y;
};

struct SLimArea {
    int m_0[2];
    SLimPosition m_first;
    SLimPosition m_last;
};

struct SLimRoad {
    int m_0;
    unsigned short m_4;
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
};

struct SLimMostError {
    unsigned m_number;
};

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
                int x = area->m_values[0];
                int y = area->m_values[1];
                if (!x && !y) {
                    if ((job->m_kind == 2 || job->m_kind == 3 || job->m_kind == 5) != 0 || job->m_kind == 4) {
                        x = (area->m_values[2] + area->m_values[4]) / 2;
                        y = (area->m_values[3] + area->m_values[5]) / 2;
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
