/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "tmcJobs.h"
#include "tmcLocations.h"

extern const char s_coordinates[] __asm__("s_0942e064");
extern const char s_noCoordinates[] __asm__("s_0942e088");
extern const char s_getPositionError[] __asm__("s_0942e0cc");

enum { TMC_JOB_POSITION = 0x148e, TMC_POSITION_POINTS = 16, TMC_POSITION_LOCATIONS = 32 };

typedef struct TmcPositionJob {
    int m_request;
    int m_type;
    int m_messageId;
    int m_reserved;
    int m_count;
    int m_x[TMC_POSITION_POINTS];
    int m_y[TMC_POSITION_POINTS];
    int m_data[34];
} TmcPositionJob;

typedef struct TmcLocationDecoder {
    int m_data;
    TmcJobQueue *m_queue;
} TmcLocationDecoder;

int tmcConvertCoordinates(int from, int x, int y, int to, int *convertedX, int *convertedY) __asm__("FUN_08e81000");
int tmcGetPosition(TmcLocationDecoder *decoder, const TmcMessage *message, int type, int request, int messageId)
    __asm__("FUN_0825dfc8");

static __inline__ int isRoad(const TmcMessage *const message, const unsigned short *const locations, const int index,
                             TmcLocation *const data)
{
    if (tmcReadLocation(message->m_countryCode, message->m_tableNumber, locations[index], data))
        return 1;
    return tmcIsRoad(data->m_type);
}

static __inline__ int isArea(const TmcMessage *const message, const unsigned short *const locations, const int index,
                             TmcLocation *const data)
{
    if (tmcReadLocation(message->m_countryCode, message->m_tableNumber, locations[index], data))
        return 1;
    return tmcIsArea(data->m_type);
}

int tmcGetPosition(TmcLocationDecoder *const decoder, const TmcMessage *const message, int type, int request, int messageId)
{
    unsigned short locations[TMC_POSITION_LOCATIONS];
    unsigned short flags[TMC_POSITION_LOCATIONS];
    TmcPositionJob job;
    TmcCoordinates first;
    TmcCoordinates second;
    TmcLocation location;
    TmcCoordinates *coordinates;
    int count;
    int i;
    int sent;
    int *x;
    int *y;
    int reverse = 0;
    int result = tmcAffectedLocations(message, 1, locations, flags, TMC_POSITION_LOCATIONS, reverse);
    if (result <= 0) {
        result -= 20;
    } else {
        memset(&job, 0, sizeof(job));
        job.m_request = request;
        job.m_type = TMC_JOB_POSITION;
        job.m_messageId = messageId;
        job.m_reserved = reverse;
        count = 0;
        x = job.m_x;
        y = job.m_y;
        for (i = result - 1; i >= 0; i--) {
            coordinates = &first;
            if (!tmcReadCoordinates(message->m_countryCode, message->m_tableNumber, locations[i], &first, &second)) {
                if (!(flags[i] & TMC_COORDINATE_FIRST)) {
                    if (flags[i] & TMC_COORDINATE_SECOND)
                        coordinates = &second;
                    else
                        coordinates = 0;
                }
                if (coordinates && (coordinates->m_x || coordinates->m_y)) {
                    if (count >= TMC_POSITION_POINTS)
                        break;
                    if (!tmcConvertCoordinates(3, coordinates->m_x, coordinates->m_y, 5, &x[count], &y[count])) {
                        tmcTrace(&tmcTraceDebug, s_coordinates, messageId, count + 1, coordinates->m_x, coordinates->m_y,
                                 x[count], y[count]);
                        count++;
                    }
                }
            }
        }
        if (count <= 0) {
            i++;
            if ((unsigned)i < TMC_POSITION_LOCATIONS &&
                (isRoad(message, locations, i, &location) || isArea(message, locations, i, &location))) {
                tmcTrace(&tmcTraceDebug, s_noCoordinates, messageId, locations[i]);
                count = 0;
            } else {
                result = -7;
                goto failed;
            }
        }
        job.m_count = count;
        sent = sendJob(decoder->m_queue, &job, 140, 1);
        result = sent;
        result -= 200;
        if (sent >= 0)
            result = 0;
    }
    if (result < 0) {
    failed:
        sendError(decoder->m_queue, request, type, -1, s_getPositionError, messageId, result);
    }
    return result == 0;
}
