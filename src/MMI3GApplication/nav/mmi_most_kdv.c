/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "mmiMostOrder.h"

typedef struct SRouteOption {
    char m_0[3];
    char m_flags;
    char m_mode;
    char m_isShort;
    char m_weight;
    char m_criteria[8];
    char m_toll;
    char m_16;
    char m_vehicle;
    char m_traffic;
    char m_19[5];
} SRouteOption;

typedef struct SMostRouteOptions {
    int m_trip;
    int m_amount;
    int m_options[32];
} SMostRouteOptions;

typedef struct SMostTripOrder {
    int m_0[2];
    int m_trip;
    int m_segment;
    char m_16[128];
    int m_amount;
    int m_options[32];
    int m_extension;
} SMostTripOrder;

typedef struct SKdvSegment {
    int m_target;
    int m_viaList;
    int m_option;
    int m_value;
} SKdvSegment;

typedef struct SKdvTrip {
    int m_amount;
    int m_4[5];
    SKdvSegment m_segments[60];
    int m_revision;
} SKdvTrip;

typedef struct SKdvCorner {
    int m_x;
    int m_y;
} SKdvCorner;

typedef struct SKdvVia {
    STmcPosition m_position;
    SKdvCorner m_first;
    SKdvCorner m_second;
    char m_28;
    char m_29;
    char m_name[32];
} SKdvVia;

typedef struct SKdvPoint {
    SKdvVia m_via;
    int m_type;
    int m_68;
    int m_radius;
} SKdvPoint;

typedef struct SKdvAreaVia {
    int m_0[12];
    SKdvVia m_via;
    int m_112[4];
} SKdvAreaVia;

enum { MAX_OPTIONS = 32, OPTIONS_RESULT = 136, DEFAULT_RADIUS = 10 };
enum EMostViaKind { VIA_UNKNOWN, VIA_1, VIA_CORNERS, VIA_RADIUS, VIA_POSITION, VIA_POINT };

extern const char s_kdvLine[] __asm__("s_09a1f840");
extern const char s_option[] __asm__("s_09a1f8b4");
extern const char s_unsupported[] __asm__("s_09a1f8c8");
extern const char s_reserved[] __asm__("s_09a1f8e8");
extern const char s_unsupportedAvoid[] __asm__("s_09a1f8f4");
extern const char s_slopes[] __asm__("s_09a1f918");
extern const char s_turns[] __asm__("s_09a1f920");
extern const char s_unknown[] __asm__("s_09a1f930");
extern const char s_tooMany[] __asm__("s_09a1f948");
extern const char s_extended[] __asm__("s_09a1f964");
extern const char s_kdvText[] __asm__("s_09a1f994");
extern const char s_full[] __asm__("s_09a1f9f8");
extern const char s_undefinedVia[] __asm__("s_09a1fa10");
extern const char s_unknownVia[] __asm__("s_09a1fa28");
extern const char s_description[] __asm__("s_09a1fa38");
extern const char s_kdvFile[] __asm__("s_09a1fa40");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
int initScale(STmcPosition *position) __asm__("FUN_0827c314");
int movePosition(STmcPosition *position, int x, int y) __asm__("FUN_0827c5a4");
int clearViaList(int list) __asm__("FUN_08ed086c");
int addKdvPoint(int list, const SKdvPoint *point) __asm__("FUN_08ed088c");
int addKdvVia(int list, const SKdvVia *via) __asm__("FUN_08ed089c");
int countVias(int list) __asm__("FUN_08ed08bc");
int readTrip(int trip, SKdvTrip *definition) __asm__("FUN_08ed0c8c");
int isTripValid(int trip) __asm__("FUN_08ed12e8");
int fillAreaVia(const STmcPosition *first, const STmcPosition *second, const char *name, SKdvAreaVia *via)
    __asm__("FUN_09397d98");

void initNavOption(SRouteOption *option) __asm__("FUN_08ed34a8");
int writeNavOption(int number, const SRouteOption *option) __asm__("FUN_08ed35b8");

int mostViaType(int type) __asm__("FUN_09393388");
int mostReadRouteOptions(SRouteOption *option, const int *values, int amount) __asm__("FUN_093933e4");
int mostSetRouteOptions(const SMostRouteOptions *options, int trip) __asm__("FUN_0939383c");
int mostSetTripOptions(SMostOwner *owner) __asm__("FUN_093938fc");
void mostAddAreaVia(int list, STmcPosition position, int width, int height) __asm__("FUN_09393b50");
int mostSetVias(const SMostAreas *areas, int list) __asm__("FUN_09393c00");

int mostViaType(int type)
{
    int result;
    switch (type) {
    case 0:
        result = 0;
        break;
    case 2:
        result = 1;
        break;
    case 1:
        result = 2;
        break;
    case 128:
        result = 3;
        break;
    case 129:
        result = 4;
        break;
    case 130:
        result = 1;
        break;
    case 131:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int mostReadRouteOptions(SRouteOption *option, const int *values, int amount)
{
    int i;
    int vias;
    if (!values) {
        navTrace(&mostError, s_kdvLine, 98, -1);
        return -1;
    }
    initNavOption(option);
    option->m_flags = 0;
    for (i = 0; i < amount; i++) {
        navTrace(&mostInfo, s_option, i, values[i]);
        switch (values[i]) {
        case 0:
            navTrace(&mostNotice, s_unsupported, s_reserved, 0);
            break;
        case 1:
            option->m_isShort = 0;
            break;
        case 2:
            option->m_isShort = 1;
            break;
        case 128:
            option->m_mode = 2;
            break;
        case 3:
            option->m_vehicle = 3;
            break;
        case 4:
            option->m_criteria[0] = 2;
            break;
        case 10:
            option->m_criteria[0] = 1;
            break;
        case 5:
            option->m_criteria[1] = 2;
            break;
        case 11:
            option->m_criteria[1] = 1;
            break;
        case 6:
            option->m_criteria[2] = 2;
            break;
        case 12:
            option->m_criteria[2] = 1;
            break;
        case 7:
            option->m_criteria[3] = 2;
            break;
        case 13:
            option->m_criteria[3] = 1;
            break;
        case 131:
            option->m_criteria[4] = 2;
            break;
        case 147:
            option->m_criteria[4] = 1;
            break;
        case 132:
            option->m_toll = 4;
            break;
        case 148:
            option->m_toll = 4;
            break;
        case 130:
            option->m_criteria[5] = 2;
            break;
        case 146:
            option->m_criteria[5] = 1;
            break;
        case 133:
            option->m_criteria[6] = 2;
            break;
        case 149:
            option->m_criteria[6] = 1;
            break;
        case 134:
            option->m_criteria[7] = 2;
            break;
        case 150:
            option->m_criteria[7] = 1;
            break;
        case 9:
        case 15:
            navTrace(&mostNotice, s_unsupportedAvoid, s_slopes, values[i]);
            break;
        case 8:
        case 14:
            navTrace(&mostNotice, s_unsupportedAvoid, s_turns, values[i]);
            break;
        case 240:
            option->m_flags |= 1;
            break;
        case 241:
            option->m_traffic = 1;
            break;
        case 242:
            option->m_traffic = 2;
            break;
        case 243:
            option->m_traffic = 3;
            break;
        case 244:
            option->m_traffic = 4;
            break;
        case 176:
            option->m_criteria[0] = 3;
            break;
        case 177:
            option->m_criteria[1] = 3;
            break;
        case 178:
            option->m_criteria[2] = 3;
            break;
        case 179:
            option->m_criteria[3] = 3;
            break;
        case 183:
            option->m_criteria[4] = 3;
            break;
        case 184:
            option->m_toll = 5;
            break;
        case 182:
            option->m_criteria[5] = 3;
            break;
        case 185:
            option->m_criteria[6] = 3;
            break;
        case 186:
            option->m_criteria[7] = 3;
            break;
        case 181:
            navTrace(&mostNotice, s_unsupportedAvoid, s_slopes, values[i]);
            break;
        case 180:
            navTrace(&mostNotice, s_unsupportedAvoid, s_turns, values[i]);
            break;
        case 247:
            option->m_isShort = 3;
            option->m_weight = 127;
            break;
        default:
            navTrace(&mostWarning, s_unknown, values[i]);
            break;
        }
    }
    return i;
}

int mostSetRouteOptions(const SMostRouteOptions *options, int trip)
{
    int result = 0;
    SRouteOption option;
    if (!options) {
        navTrace(&mostError, s_kdvLine, 227, 0);
        return -1;
    }
    if (trip == -1) {
        navTrace(&mostError, s_kdvLine, 228, -1);
        return -1;
    }
    const int *values = options->m_options;
    int amount = options->m_amount;
    if (amount > MAX_OPTIONS) {
        navTrace(&mostWarning, s_tooMany, amount);
        amount = MAX_OPTIONS;
    }
    if (mostReadRouteOptions(&option, values, amount) < 0) {
        navTrace(&mostWarning, s_kdvLine, 239, -1);
        result = -1;
    }
    if (writeNavOption(trip, &option)) {
        navTrace(&mostWarning, s_kdvLine, 240, -2);
        result -= 2;
    }
    return result;
}

int mostSetTripOptions(SMostOwner *owner)
{
    SRouteOption option;
    SKdvTrip definition;
    int i;
    int vias;
    if (!owner) {
        navTrace(&mostError, s_kdvLine, 248, -1);
        return -4;
    }
    SMostOrder *request = owner->m_context->m_order;
    const SMostTripOrder *order = (const SMostTripOrder *)request->m_data;
    if (order->m_extension)
        navTrace(&mostNotice, s_extended, order->m_extension);
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_kdvText, 262, s_full);
        return -4;
    }
    result->m_type = OPTIONS_RESULT;
    result->m_id = request->m_id;
    result->m_state = *(const SMostState *)order->m_0;
    result->m_values[2] = 0;
    int trip = order->m_trip & 0xff;
    if (trip <= 0) {
        navTrace(&mostWarning, s_kdvLine, 272, -1);
        mostSendResult(owner);
        return 0;
    }
    int number = trip - 1;
    int segment = order->m_segment - 1;
    if (!isTripValid(number)) {
        navTrace(&mostWarning, s_kdvLine, 279, -2);
        mostSendResult(owner);
        return 0;
    }
    if (segment < 0) {
        navTrace(&mostWarning, s_kdvLine, 282, -4);
        mostSendResult(owner);
        return 0;
    }
    if (readTrip(number, &definition)) {
        navTrace(&mostWarning, s_kdvLine, 288, -3);
        mostSendResult(owner);
        return 0;
    }
    for (i = 0, vias = 0; i < definition.m_amount; i++) {
        int amount = countVias(definition.m_segments[i].m_viaList);
        if (amount > 0)
            vias += amount;
        if (i + vias >= segment)
            break;
    }
    if (i < 0 || i >= definition.m_amount) {
        navTrace(&mostWarning, s_kdvLine, 306, -4);
        mostSendResult(owner);
        return 0;
    }
    int target = definition.m_segments[i].m_option;
    if (mostReadRouteOptions(&option, order->m_options, order->m_amount) < 0) {
        navTrace(&mostWarning, s_kdvLine, 313, -1);
        mostSendResult(owner);
        return 0;
    }
    if (writeNavOption(target, &option)) {
        navTrace(&mostWarning, s_kdvLine, 317, -2);
        mostSendResult(owner);
        return 0;
    }
    result->m_values[2] = trip;
    mostSendResult(owner);
    return 0;
}

void mostAddAreaVia(int list, STmcPosition position, int width, int height)
{
    SKdvVia via;
    initScale(&position);
    via.m_position = position;
    movePosition(&position, -width, -height);
    via.m_first.m_x = position.m_x;
    via.m_first.m_y = position.m_y;
    movePosition(&position, width * 2, height * 2);
    via.m_second.m_x = position.m_x;
    via.m_second.m_y = position.m_y;
    via.m_name[0] = 0;
    via.m_28 = 0;
    if (addKdvVia(list, &via))
        navTrace(&mostWarning, s_kdvLine, 345, -1);
}

static inline void addPointVia(int list, const char *description, STmcPosition position, int radius)
{
    SKdvPoint point;
    STmcPosition corner;
    if (!description)
        assertFailed(s_description, s_kdvFile, 0, 352);
    memset(&point, 0, sizeof(point));
    initScale(&position);
    point.m_type = 5;
    if (radius < 0)
        point.m_radius = -1;
    else
        point.m_radius = (radius * 360 + 128) / 256;
    point.m_via.m_position = position;
    if (description[0] == 0 && description[1] == 'O' && description[2] == 'P' && description[3] == 'T' && description[4] == 0)
        memcpy(point.m_via.m_name, description, 5);
    else
        strncpy(point.m_via.m_name, description, sizeof(point.m_via.m_name));
    point.m_via.m_name[31] = 0;
    corner = position;
    movePosition(&corner, 100, 100);
    point.m_via.m_second.m_x = corner.m_x;
    point.m_via.m_second.m_y = corner.m_y;
    movePosition(&corner, -200, -200);
    point.m_via.m_first.m_x = corner.m_x;
    point.m_via.m_first.m_y = corner.m_y;
    if (addKdvPoint(list, &point))
        navTrace(&mostWarning, s_kdvLine, 389, -1);
}

int mostSetVias(const SMostAreas *areas, int list)
{
    if (clearViaList(list)) {
        navTrace(&mostError, s_kdvLine, 412, -100);
        return -100;
    }
    for (int i = 0; i < areas->m_amount; i++) {
        switch (areas->m_areas[i].m_kind) {
        default:
            navTrace(&mostError, s_undefinedVia, areas->m_areas[i].m_kind);
            break;
        case VIA_UNKNOWN:
            navTrace(&mostError, s_unknownVia);
            break;
        case VIA_CORNERS: {
            const SMostArea *area = &areas->m_areas[i];
            if (areas->m_areas[i].m_id > 0) {
                STmcPosition first = area->m_first;
                STmcPosition second = area->m_second;
                SKdvAreaVia via;
                if (fillAreaVia(&first, &second, area->m_name, &via))
                    navTrace(&mostWarning, s_kdvLine, 398, -1);
                else if (addKdvVia(list, &via.m_via))
                    navTrace(&mostWarning, s_kdvLine, 399, -2);
            }
            break;
        }
        case VIA_RADIUS: {
            if (areas->m_areas[i].m_id > 0) {
                STmcPosition position = areas->m_areas[i].m_first;
                mostAddAreaVia(list, position, areas->m_areas[i].m_radius, areas->m_areas[i].m_radius);
            }
            break;
        }
        case VIA_POSITION: {
            const SMostArea *area = &areas->m_areas[i];
            int radius = area->m_radius;
            if (radius <= 0)
                radius = DEFAULT_RADIUS;
            STmcPosition position = area->m_first;
            mostAddAreaVia(list, position, radius, radius);
            break;
        }
        case VIA_POINT: {
            const SMostArea *area = &areas->m_areas[i];
            if (areas->m_areas[i].m_id > 0)
                addPointVia(list, area->m_name, area->m_first, area->m_radius);
            break;
        }
        }
    }
    return 0;
}
