/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c strcpy=0x08048cd0 sprintf=0x0804bf58 _ZN13CLimDetailGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f01584 _ZTV13CLimDetailGet=0x0991cd6c */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_position[] __asm__("s_0991cdb0");
extern const char s_area[] __asm__("s_0991cdb8");
extern const char s_distance[] __asm__("s_0991cdc8");
extern const char s_angle[] __asm__("s_0991cdcc");
extern const char s_road[] __asm__("s_0991cdd0");
extern const char s_noDetails[] __asm__("s_0991cdd8");
extern const char s_errorSent[] __asm__("s_0991cdf0");
extern const char s_init[] __asm__("s_0991ce30");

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
    void sendErrorMessage(unsigned number) __asm__("FUN_08f01ab0");
    void addNames(const SLimNames *names) __asm__("FUN_08f01b24");
    int start(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f01b8c");
    int startNear(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08f01c4c");
    int initResult(unsigned number) __asm__("FUN_08f01cdc");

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
