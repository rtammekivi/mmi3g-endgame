/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN22CGraIZManDescGeneratorC1EP12CGraIZServer=0x08f2dc14 _ZN10CGraIZAreaC1Ev=0x08f31844 _ZN15CGraIZCollectorC1EP15CGraIZPointListP16CGraIZVectorListP19CGraIZRouteExpander=0x08f30448 _ZN15CGraIZPointListC1Ejjj=0x08f332a0 _ZN16CGraIZVectorListC1Ejj=0x08f32738 _ZN19CGraIZMessageBufferC2Ev=0x08f3300a */
#include "CGraIZManDescGenerator.h"
#include "rgTrace.h"

struct SGraCallback {
    int m_request;
    int m_1;
    int m_2;
    int (*m_send)(int client, unsigned short id, int size, const char *data);
    int (*m_sendUpdate)(int client, unsigned short id, int size, const char *data);
};

struct SWayEnds {
    SNavPoint m_start;
    int m_12;
    SNavPoint m_end;
    int m_28[10];
};

extern STraceChannel graError __asm__("d_09d66a08");
extern STraceChannel graWarning __asm__("d_09d669f8");
extern SGraCallback lastCallback __asm__("d_09d694f0");
extern const char *errorText __asm__("d_09d66a28");
extern const char s_ok[] __asm__("s_09923558");
extern const char s_noMemory[] __asm__("s_0992355c");
extern const char s_dbError[] __asm__("s_09923568");
extern const char s_noRoute[] __asm__("s_09923574");
extern const char s_unknownManeuverid[] __asm__("s_09923580");
extern const char s_zfBasketIsEmpty[] __asm__("s_09923594");
extern const char s_maneuverpointSOutsideArea[] __asm__("s_099235a8");
extern const char s_fromtwidNotFound[] __asm__("s_099235cc");
extern const char s_totwidNotFound[] __asm__("s_099235e0");
extern const char s_descriptionIsIncomplete[] __asm__("s_099235f4");
extern const char s_tooManyManeuversShould[] __asm__("s_09923614");
extern const char s_logicalErrorDuringGeneration[] __asm__("s_0992363c");
extern const char s_errorStateUndefined[] __asm__("s_09923670");
extern const char s_startTwid[] __asm__("s_09923688");
extern const char s_foundPoint[] __asm__("s_09923698");
extern const char s_routeEndMissing[] __asm__("s_099236ac");
extern const char s_nmdForManidNumdescr[] __asm__("s_099236f8");
extern const char s_x[] __asm__("s_09923718");
extern const char s_descriptionGeneratedPointsVectors[] __asm__("s_09923728");
extern const char s_tsManidCombFrom[] __asm__("s_09923784");
extern const char s_tsManidCombFrom2[] __asm__("s_099237f0");
extern const char s_errorOccuredAfterMs[] __asm__("s_09923834");
extern const char s_panicCouldnTSend[] __asm__("s_09923860");
extern const char s_finishedAfterMs[] __asm__("s_09923890");

int readWayEnds(unsigned int way, int isReverse, SWayEnds *ends) __asm__("FUN_082731a4");
int navTime() __asm__("FUN_08e882c4");

CGraIZManDescGenerator::CGraIZManDescGenerator(CGraIZServer *server)
    : m_server(server), m_expander(server->expander()), m_points(1024, 337, 5120), m_vectors(1024, 337),
      m_collector(&m_points, &m_vectors, m_expander)
{
    m_id = 0;
    m_count = 0;
    m_1215 = 0;
    m_1216 = 0;
    m_error = NoError;
    m_isUpdate = 0;
    m_lastId = 0;
    create();
    int isCreated = m_points.create();
    isCreated &= m_vectors.create();
}

const char *CGraIZManDescGenerator::errorText()
{
    switch (m_error) {
    case 0:
        ::errorText = s_ok;
        break;
    case 1:
        ::errorText = s_noMemory;
        break;
    case 6:
        ::errorText = s_dbError;
        break;
    case 2:
        ::errorText = s_noRoute;
        break;
    case 3:
        ::errorText = s_unknownManeuverid;
        break;
    case 4:
        ::errorText = s_zfBasketIsEmpty;
        break;
    case 5:
        ::errorText = s_maneuverpointSOutsideArea;
        break;
    case 7:
        ::errorText = s_fromtwidNotFound;
        break;
    case 8:
        ::errorText = s_totwidNotFound;
        break;
    case 9:
        ::errorText = s_descriptionIsIncomplete;
        break;
    case 10:
        ::errorText = s_tooManyManeuversShould;
        break;
    case 11:
        ::errorText = s_logicalErrorDuringGeneration;
        break;
    default:
        ::errorText = s_errorStateUndefined;
        break;
    }
    return ::errorText;
}

int CGraIZManDescGenerator::expandRoute()
{
    int from;
    int to;
    if (!m_server->findWays(m_id, m_count, &from, &to)) {
        m_error = UnknownManeuver;
        return 0;
    }
    if (!copyWays(m_server, from, to, m_count, m_collector.maneuvers())) {
        m_error = UnknownManeuver;
        return 0;
    }
    m_collector.setManeuverCount(m_count);
    m_error = m_expander->expand(&m_route, &m_area, from, to);
    return m_error == NoError;
}

int CGraIZManDescGenerator::buildHeader(unsigned short chunks)
{
    SNavPoint position;
    putShort(HeaderChunk);
    putLong(12);
    int isBuilt = putShort((short)m_error);
    isBuilt = (isBuilt | putShort((short)chunks)) != 0;
    if (chunks) {
        m_server->position(m_id, &position);
    } else {
        position.m_y = 0;
        position.m_x = 0;
    }
    isBuilt = (isBuilt | putLong(position.m_x)) != 0;
    isBuilt = (isBuilt | putLong(position.m_y)) != 0;
    return isBuilt;
}

int CGraIZManDescGenerator::sendError(int client)
{
    int isSent = 0;
    if (m_error == LogicalError)
        m_error = 6;
    if (begin(18) && buildHeader(0)) {
        if (m_isUpdate)
            lastCallback.m_sendUpdate(client, m_id, size(), data());
        else
            lastCallback.m_send(client, m_id, size(), data());
        isSent = 1;
    }
    return isSent;
}

unsigned int CGraIZManDescGenerator::vectorAttributes(const CGraIZVector *vector)
{
    unsigned int kind = 0;
    unsigned int first;
    if (vector->hasFlag(32))
        first = 1;
    else
        first = 0;
    unsigned int result = first;
    if (vector->hasFlag(16))
        result = first | 2;
    unsigned int way = vector->m_way;
    result |= way >> 1 & 12;
    result |= (way >> 10 & 7) << 4;
    result |= (way & 7) << 8;
    if (way & 0x300)
        result |= 0x800;
    if (vector->hasFlag(2)) {
        if (vector->direction() & 1)
            result |= 0x2000;
        else
            result |= 0x3000;
    } else if (vector->hasFlag(4)) {
        result |= 0x1000;
    }
    unsigned int attributes = vector->m_length;
    if (flagsOf(attributes, 0x1000000))
        kind = 1;
    else if (flagsOf(attributes, 0x800000))
        kind = 2;
    else if (flagsOf(attributes, 0x400000))
        kind = 3;
    else if (flagsOf(attributes, 0x200000))
        kind = 4;
    result |= kind << 14;
    if (vector->hasFlag(8))
        result |= 0x20000;
    if (flagsOf(attributes, 0x2000))
        kind = 1;
    else if (flagsOf(attributes, 16))
        kind = 2;
    else if (flagsOf(attributes, 8))
        kind = 3;
    else if (flagsOf(attributes, 64))
        kind = 4;
    else if (flagsOf(attributes, 32))
        kind = 5;
    else if (flagsOf(attributes, 0x40000))
        kind = 6;
    else
        kind = 0;
    result |= kind << 18;
    result |= (attributes >> 27 & 1) << 21;
    result |= (attributes >> 26 & 1) << 22;
    result |= (attributes >> 12 & 1) << 23;
    result |= (attributes >> 11 & 1) << 24;
    result |= (attributes >> 14 & 1) << 25;
    result |= (attributes >> 19 & 1) << 26;
    if (vector->hasFlag(512))
        result |= 0x20000000;
    return result;
}

unsigned int CGraIZManDescGenerator::laneAttributes(unsigned int lane)
{
    unsigned int result = lane >> 18 & 3;
    result |= (lane & 0xfff) << 2;
    result |= (lane >> 20 & 15) << 12;
    result |= (lane >> 24 & 15) << 15;
    result |= (lane >> 28 & 1) << 18;
    result |= (lane >> 29 & 1) << 19;
    result |= lane >> 30 << 20;
    return result;
}

static inline int isDifferent(int a, int b) { return a != b; }

int CGraIZManDescGenerator::buildPointChunk()
{
    SNavPoint position;
    int count = m_points.count();
    const CGraIZPoint *points = m_points.items();
    int size = count * 5 + 2;
    m_server->position(m_id, &position);
    putShort(PointChunk);
    putLong(size);
    unsigned int i = 0;
    int isBuilt = putShort((short)count);
    if (isBuilt) {
        while (i < count) {
            short x = points->m_x - position.m_x;
            short y = points->m_y - position.m_y;
            putShort(x);
            putShort(y);
            isBuilt = putByte(points->m_layer);
            points++;
            i++;
            if (!isBuilt)
                break;
        }
    }
    return isBuilt;
}

int CGraIZManDescGenerator::buildVectorChunk()
{
    SGraIZManeuverPoint points[MaxManeuvers];
    unsigned int count;
    unsigned int i;
    int isBuilt = 0;
    const CGraIZVector *vector = m_vectors.items();
    const CGraIZPoint *items = m_points.items();
    unsigned short begun = 0;
    unsigned short reached = 0;
    count = m_vectors.count();
    int size = count * 20 + 2;
    if (!m_server->points(m_id, points, m_count)) {
        points[0].m_point.m_y = 0;
        points[0].m_point.m_x = 0;
    }
    putShort(VectorChunk);
    putLong(size);
    isBuilt = putShort((short)count);
    int isRoundabout = points[0].m_kind == 2 || points[0].m_kind == 3;
    int start = -1;
    i = 0;
    if (isBuilt) {
        while (i < count) {
            putShort((short)vector->m_from);
            putShort((short)vector->m_to);
            putShort(0);
            putLong(vector->m_id);
            unsigned int attributes = vectorAttributes(vector);
            if (vector->hasFlag(2)) {
                if (((start == -1) & (begun < MaxManeuvers)) != 0 && vector->hasFlag(256)) {
                    if (isRoundabout)
                        attributes |= 0x10000000;
                    start = i;
                    rgTrace(&graWarning, s_startTwid, vector->m_id | (vector->direction() == 1));
                    begun++;
                }
                if (start >= 0 && (isRoundabout ^ 1 | isDifferent(start, i)) && reached < MaxManeuvers) {
                    if (points[reached].m_point.m_x == items[vector->direction() == 1 ? vector->m_to : vector->m_from].m_x
                        && points[reached].m_point.m_y == items[vector->direction() == 1 ? vector->m_to : vector->m_from].m_y) {
                        start = -1;
                        attributes |= 0x8000000;
                        rgTrace(&graWarning, s_foundPoint, points[reached].m_point.m_x, points[reached].m_point.m_y);
                        reached++;
                        if (reached < MaxManeuvers)
                            isRoundabout = points[reached].m_kind == 2 || points[reached].m_kind == 3;
                    }
                }
            }
            putLong(attributes);
            putShort((short)vector->m_fromNext);
            putShort((short)vector->m_toNext);
            isBuilt = putShort(0);
            i++;
            vector++;
            if (!isBuilt)
                break;
        }
    }
    if (!isBuilt) {
        m_error = BufferTooSmall;
    } else if (reached != m_count) {
        rgTrace(&graError, s_routeEndMissing);
        m_error = LogicalError;
        isBuilt = 0;
    }
    return isBuilt;
}

int CGraIZManDescGenerator::buildDescriptionChunk()
{
    unsigned short size;
    unsigned short id;
    int chunkSize = 0;
    putShort(DescriptionChunk);
    int start = position();
    int isBuilt = putLong(0);
    id = m_id;
    const unsigned char *description = m_server->firstDescription(id, &size);
    for (unsigned short i = 0; isBuilt && ((i < m_count) & (i < MaxManeuvers)); i++) {
        size /= 3;
        if (description && size) {
            putShort((short)id);
            chunkSize += 2;
            putShort((short)size);
            chunkSize += 2;
            rgTrace(&graWarning, s_nmdForManidNumdescr, id, size);
            for (unsigned short j = 0; j < size; j++)
                rgTrace(&graWarning, s_x, description[j * 3], description[j * 3 + 1], description[j * 3 + 2]);
            size *= 3;
            isBuilt = putBytes(description, size);
            chunkSize += size;
        }
        description = m_server->nextDescription(&size, &id);
    }
    if (isBuilt)
        putLongAt(chunkSize, start);
    return isBuilt;
}

int CGraIZManDescGenerator::build()
{
    unsigned short lanes = m_vectors.sentCount();
    int size = m_points.count() * 5 + m_vectors.count() * 20 + m_count * 261 + 34;
    if (lanes)
        size += lanes * 70 + 8;
    if (begin(size)) {
        int isBuilt = buildHeader(lanes ? 4 : 3);
        if (isBuilt)
            isBuilt = buildPointChunk();
        if (isBuilt)
            isBuilt = buildVectorChunk();
        if (isBuilt) {
            if (lanes)
                isBuilt = buildLaneChunk();
            if (isBuilt)
                isBuilt = buildDescriptionChunk();
        }
        if (isBuilt) {
            rgTrace(&graWarning, s_descriptionGeneratedPointsVectors,
                m_points.count(), m_vectors.count(), m_vectors.sentCount(), this->size());
        } else if (m_error != LogicalError) {
            m_error = BufferTooSmall;
        }
    }
    return m_error == NoError;
}

int CGraIZManDescGenerator::send(int client)
{
    int isSent = 0;
    if (build()) {
        if (m_isUpdate)
            lastCallback.m_sendUpdate(client, m_id, size(), data());
        else
            lastCallback.m_send(client, m_id, size(), data());
        isSent = 1;
    }
    return isSent;
}

int CGraIZManDescGenerator::generate(const SGraIZRequest *request)
{
    SWayEnds from;
    SWayEnds to;
    unsigned int toWay;
    unsigned int fromWay;
    int time = navTime();
    fromWay = 0;
    toWay = 0;
    m_server->findWays(request->m_id, request->m_count, (int *)&fromWay, (int *)&toWay);
    if (!readWayEnds(fromWay & 0xffff7ffe, fromWay & 1, &from) && !readWayEnds(toWay & 0xffff7ffe, toWay & 1, &to))
        rgTrace(&graWarning,
            s_tsManidCombFrom,
            time, request->m_id, request->m_count, fromWay, toWay, from.m_start.m_x, from.m_start.m_y, from.m_end.m_x,
            from.m_end.m_y, to.m_start.m_x, to.m_start.m_y, to.m_end.m_x, to.m_end.m_y);
    else
        rgTrace(&graWarning, s_tsManidCombFrom2, time, request->m_id,
            request->m_count, fromWay, toWay);
    if (request->m_count <= MaxManeuvers) {
        m_route.open();
        if (!m_route.isInvalid()) {
            m_error = NoError;
            m_id = request->m_id;
            m_count = request->m_count;
            m_1215 = request->m_7;
            m_1216 = request->m_8;
            m_isUpdate = request->m_isUpdate != 0;
            m_area.create(request->m_corners);
            m_area.intersect();
            if (expandRoute()) {
                m_error = m_collector.collect(&m_area);
                m_lastId = m_id;
                int isFinished = m_error == NoError;
                isFinished |= m_error == IncompleteDescription;
                if (isFinished)
                    send(request->m_client);
            }
        } else {
            m_error = NoRoute;
        }
    } else {
        m_error = TooManyManeuvers;
    }
    time = (navTime() - time) * 10;
    int isFailed = m_error != NoError && m_error != IncompleteDescription;
    if (isFailed) {
        rgTrace(&graWarning, s_errorOccuredAfterMs, time, errorText());
        if (!sendError(request->m_client))
            rgTrace(&graWarning, s_panicCouldnTSend);
    } else {
        rgTrace(&graWarning, s_finishedAfterMs, time, errorText());
    }
    return m_error;
}
