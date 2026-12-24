/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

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

enum { MAX_OPTIONS = 32 };

extern const char s_kdvLine[] __asm__("s_09a1f840");
extern const char s_option[] __asm__("s_09a1f8b4");
extern const char s_unsupported[] __asm__("s_09a1f8c8");
extern const char s_reserved[] __asm__("s_09a1f8e8");
extern const char s_unsupportedAvoid[] __asm__("s_09a1f8f4");
extern const char s_slopes[] __asm__("s_09a1f918");
extern const char s_turns[] __asm__("s_09a1f920");
extern const char s_unknown[] __asm__("s_09a1f930");
extern const char s_tooMany[] __asm__("s_09a1f948");

void initNavOption(SRouteOption *option) __asm__("FUN_08ed34a8");
int writeNavOption(int number, const SRouteOption *option) __asm__("FUN_08ed35b8");

int mostViaType(int type) __asm__("FUN_09393388");
int mostReadRouteOptions(SRouteOption *option, const int *values, int amount) __asm__("FUN_093933e4");
int mostSetRouteOptions(const SMostRouteOptions *options, int trip) __asm__("FUN_0939383c");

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
