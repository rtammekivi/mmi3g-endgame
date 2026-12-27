/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: .rodata=0x09a2029c __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c memcpy=0x08049910 memset=0x0804b7cc strcpy=0x08048cd0 strlen=0x0804cc08 */
#include "mmiMostOrder.h"

enum { TEXT_SIZE = 100, DEFAULT_DISTANCE = -3280, RESULT_KIND = 7, HOT_FLAG = 4 };
enum { VERSION_ADDRESS = 192, IS_DIGIT = 32 };

typedef struct SMostStoredTarget {
    int m_kind;
    STmcPosition m_center;
    int m_count;
    int m_capacity;
    const unsigned *m_ways;
    STmcPosition m_position;
    int m_40[10];
} SMostStoredTarget;

typedef struct SMostWayInfo {
    STmcPosition m_position;
    int m_12[14];
} SMostWayInfo;

typedef struct SMostTemperatureScale {
    int m_factor;
    int m_offset;
    int m_minimum;
    int m_maximum;
} SMostTemperatureScale;

typedef struct SCalibration {
    short m_width;
    char m_rim;
    char m_ratio;
    char m_pulses;
    char m_isReduced;
    char m_6[10];
    short m_yaw;
    short m_pitch;
    char m_20[20];
} SCalibration;

typedef const char *(*FMostKeyHandler)(int key);

extern FMostKeyHandler keyHandler __asm__("d_09a60510");
extern char pendingKey __asm__("d_09a60514");
extern char answer[] __asm__("d_09da0bd8");
extern int hasSpellMatcher __asm__("d_09da0bd4");
extern const short *_Ctype __asm__("d_09a610f0");

char *copyText(char *target, const char *source) __asm__("strcpy");
unsigned strlen(const char *text);
int stricmp(const char *first, const char *second) __asm__("FUN_0804a764");
int strnicmp(const char *first, const char *second, unsigned size) __asm__("FUN_0804c2bc");
int toInteger(const char *text) __asm__("FUN_0804c9d8");
int toLong(const char *text) __asm__("FUN_080493ec");
int parseNumber(const char *text, char **end, int base) __asm__("FUN_08049dfc");
int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int printText(char *to, const char *format, ...) __asm__("FUN_08e85900");
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
const char *mostVersion(void) __asm__("FUN_093927e0");
const char *mostDate(void) __asm__("FUN_093927f4");
const char *mostSetDemoMode(int key) __asm__("FUN_093952b4");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int mostGetRouteStart(int *segment, STmcPosition *position) __asm__("FUN_08ef7138");
int readTarget(int number, SMostStoredTarget *target) __asm__("FUN_08ecb728");
int readScoutWay(int way, int segment, SMostWayInfo *info) __asm__("FUN_082731a4");
int setLevelOffset(int id, short offset) __asm__("FUN_08e85570");
void setTimeOffset(short hours, short minutes) __asm__("FUN_08e84a4c");
void getTimeOffset(short *hours, short *minutes) __asm__("FUN_08e84ccc");
void setTemperatures(const short *temperatures) __asm__("FUN_08e84af4");
void getTemperatures(short *temperatures) __asm__("FUN_08e84dac");
int calibrateSelf(void) __asm__("FUN_08ee0a78");
int calibrateDistance(const SCalibration *calibration, int distance) __asm__("FUN_08ee08a8");
int calibrateQuickly(const SCalibration *calibration) __asm__("FUN_08ee09d8");
int calibrate(const SCalibration *calibration) __asm__("FUN_08ee0938");
void logEvent(const char *text) __asm__("FUN_08ec9310");
void showPage(SMostOwner *owner, int page, const char *name, int kind) __asm__("FUN_0938d5b8");
void mostStoreVersions(void) __asm__("FUN_09399488");

const char *mostHandleLine(const char *line, int key) __asm__("FUN_09395338");

static inline int isDigit(char character)
{
    return _Ctype[(int)character] & IS_DIGIT;
}

static inline int readNumber(const char *text, int *value)
{
    int result = 0;
    if (text && *text) {
        char *end;
        int number = parseNumber(text, &end, 16);
        if (end != text)
            *value = number;
        else
            result = -1;
    }
    return result;
}

static inline int countWords(const char *text)
{
int words=0; for (int i = 1; i < (int)strlen(text); i++) if (text[i] != ' ' && text[i-1]==' ') words++; return words;}

static inline short scaleTemperature(const SMostTemperatureScale *scale, int value, int rounding)
{
    int temperature = ((scale->m_factor * (scale->m_offset + value) << 8) + rounding) / 10000;
    if (temperature < scale->m_minimum)
        temperature = scale->m_minimum;
    if (temperature > scale->m_maximum)
        temperature = scale->m_maximum;
    return temperature;
}

const char *mostHandleLine(const char *line, int key)
{
    if (line) {
        keyHandler = 0;
        pendingKey = 0;
        if (stricmp(line, "mmi") == 0)
            return "Gruess Dich!";
        if (strnicmp(line, "mver", 4) == 0) {
            line += 4;
            switch (*line) {
            case 'R':
            case 'r': {
                unsigned version = *(const unsigned *)VERSION_ADDRESS;
                formatText(answer, TEXT_SIZE, "RBOLO %X.%X (%X)", version >> 16 & 0xff, (version & 0xff00) >> 8, version & 0xff);
                break;
            }
            default:
                formatText(answer, TEXT_SIZE, "Ver %s vom %s", mostVersion(), mostDate());
                break;
            }
            return answer;
        }
        if (strnicmp(line, "mdm", 3) == 0) {
            line += 3;
            keyHandler = mostSetDemoMode;
            return mostSetDemoMode(*line);
        }
        if (strnicmp(line, "msp", 3) == 0) {
            STmcPosition position = tmcNoPosition;
            const char *arguments = line + 4;
            int number;
            SMostStoredTarget target;
            SMostWayInfo info;
            mostGlobals.m_owner->m_context->m_startPosition = tmcNoPosition;
            mostGlobals.m_owner->m_context->m_startSegment = 0;
            mostGlobals.m_owner->m_context->m_isTracked = 0;
            switch (line[3]) {
            case 'x':
                if (scanText(arguments, "%ld%ld", &position.m_x, &position.m_y) == 2 ||
                    scanText(arguments, "%ld.%ld", &position.m_x, &position.m_y) == 2)
                    mostGlobals.m_owner->m_context->m_startPosition = position;
                else
                    navTrace(&mostWarning, "can't scan start position of acline command %s", line);
                break;
            case 'm':
                if (scanText(arguments, "%ld%ld", &position.m_x, &position.m_y) == 2 ||
                    scanText(arguments, "%ld.%ld", &position.m_x, &position.m_y) == 2)
                    convertCoordinates(5, position.m_x, position.m_y, 3, &mostGlobals.m_owner->m_context->m_startPosition.m_x,
                        &mostGlobals.m_owner->m_context->m_startPosition.m_y);
                else
                    navTrace(&mostWarning, "can't scan start position of acline command %s", line);
                break;
            case 'd':
                number = *arguments && isDigit(*arguments) ? toLong(arguments) : 0;
                goto useTarget;
            case 0:
                number = 0;
            useTarget:
                if (number >= 0 && number <= mostGlobals.m_memory->m_trips[0].m_amount) {
                    int destination = mostGlobals.m_memory->m_trips[0].m_entries[number].m_destination;
                    if (destination != -1 && readTarget(destination, &target) == 0) {
                        if (target.m_position.m_x || target.m_position.m_y) {
                            mostGlobals.m_owner->m_context->m_startPosition = target.m_position;
                        } else if (target.m_count > 0) {
                            if (readScoutWay(*target.m_ways & 0xffff7ffe, *target.m_ways & 1, &info) == 0)
                                mostGlobals.m_owner->m_context->m_startPosition = info.m_position;
                        }
                    }
                }
                if (!mostGlobals.m_owner->m_context->m_startPosition.m_x && !mostGlobals.m_owner->m_context->m_startPosition.m_y)
                    navTrace(&mostWarning, "can't set start using destination-id %d", number);
                break;
            case 'p':
                if (mostGetRouteStart(&mostGlobals.m_owner->m_context->m_startSegment,
                        &mostGlobals.m_owner->m_context->m_startPosition) != 3) {
                    navTrace(&mostWarning, "can't set start using predefined route");
                    mostGlobals.m_owner->m_context->m_startSegment = 0;
                    mostGlobals.m_owner->m_context->m_startPosition = tmcNoPosition;
                }
                if (!mostGlobals.m_owner->m_context->m_startPosition.m_x && !mostGlobals.m_owner->m_context->m_startPosition.m_y)
                    navTrace(&mostWarning, "can't set start using predefined route");
                break;
            default:
                navTrace(&mostWarning, "unknown acline command %s", line);
                break;
            }
            printText(answer, "new demo position (%ld.%ld) (0x%lX)", mostGlobals.m_owner->m_context->m_startPosition.m_x,
                mostGlobals.m_owner->m_context->m_startPosition.m_y, mostGlobals.m_owner->m_context->m_startSegment);
            return answer;
        }
        if (strnicmp(line, "mdp", 3) == 0) {
            const char *arguments = line + 3;
 int result = 0;
 if (arguments && *arguments) { char *end; int number = parseNumber(arguments, &end, 16); if (end != arguments) mostGlobals.m_36 = number; else result = -1; }
            formatText(answer, TEXT_SIZE, "Dump-Flags = %ld%s", mostGlobals.m_36, result ? " (error)" : "");
            if (mostGlobals.m_36)
                setLevelOffset(5, 2);
            else
                setLevelOffset(5, 0);
            return answer;
        }
        if (strnicmp(line, "mpr", 3) == 0) {
            mostGlobals.m_44 = toLong(line + 3);
            return 0;
        }
        if (strnicmp(line, "mcf", 3) == 0) {
            const char *arguments = line + 3;
 int result = 0;
 if (arguments && *arguments) { char *end; int number = parseNumber(arguments, &end, 16); if (end != arguments) mostGlobals.m_12[5] = number; else result = -1; }
            formatText(answer, TEXT_SIZE, "Conf-Flags = %ld%s", mostGlobals.m_12[5], result ? " (error)" : "");
            return answer;
        }
        if (strnicmp(line, "mrimc", 3) == 0) {
            const char *arguments = line + 5;
 int result = 0;
 if (arguments && *arguments) { char *end; int number = parseNumber(arguments, &end, 16); if (end != arguments) mostGlobals.m_40 = number; else result = -1; }
            formatText(answer, TEXT_SIZE, "RIMaxCount = %lX%s", mostGlobals.m_40, result ? " (error)" : "");
            return answer;
        }
        if (strnicmp(line, "mtz", 3) == 0) {
            const char *arguments = line + 3;
            short hours;
            short minutes;
            if (arguments && *arguments) {
                int offset = toInteger(arguments);
                setTimeOffset(offset >> 1, (offset - (offset >> 1) * 2) * 30);
            }
            getTimeOffset(&hours, &minutes);
            formatText(answer, TEXT_SIZE, "UTC-Offset %dh %dmin", hours, minutes);
            return answer;
        }
        if (strnicmp(line, "mte", 3) == 0) {
            const SMostTemperatureScale scales[4] = {
                {100, 0, -255, 2560}, {100, 0, -255, 2560}, {100, 0, -255, 2560}, {100, 0, -255, 2560},
            };
            short temperatures[4];
            line += 3;
            if (line && *line) {
                int value = toInteger(line);
                if (value >= 1 && value <= 1000) {
                    value -= 100;
                    int rounding = -5000; int temperature;
                    if (value >= 0)
                        rounding = 5000;
                    temperature = ((scales[0].m_factor * (scales[0].m_offset + value) << 8) + rounding) / 10000;
 if (temperature < scales[0].m_minimum) temperature = scales[0].m_minimum;
 if (temperature > scales[0].m_maximum) temperature = scales[0].m_maximum;
 temperatures[0] = temperature;
                    temperature = ((scales[1].m_factor * (scales[1].m_offset + value) << 8) + rounding) / 10000;
 if (temperature < scales[1].m_minimum) temperature = scales[1].m_minimum;
 if (temperature > scales[1].m_maximum) temperature = scales[1].m_maximum;
 temperatures[1] = temperature;
                    temperature = ((scales[2].m_factor * (scales[2].m_offset + value) << 8) + rounding) / 10000;
 if (temperature < scales[2].m_minimum) temperature = scales[2].m_minimum;
 if (temperature > scales[2].m_maximum) temperature = scales[2].m_maximum;
 temperatures[2] = temperature;
                    temperature = ((scales[3].m_factor * (scales[3].m_offset + value) << 8) + rounding) / 10000;
 if (temperature < scales[3].m_minimum) temperature = scales[3].m_minimum;
 if (temperature > scales[3].m_maximum) temperature = scales[3].m_maximum;
 temperatures[3] = temperature;
                    setTemperatures(temperatures);
                }
            }
            getTemperatures(temperatures);
            formatText(answer, TEXT_SIZE, "MTE%d",
                temperatures[0] * 10000 / (scales[0].m_factor << 8) - scales[0].m_offset + 100);
            return answer;
        }
        if (strnicmp(line, "msm", 3) == 0) {
            line += 3;
            if (*line)
                return "SpellMatcher not available";
            return "msm: missing arguments";
        }
        if (strnicmp(line, "msk", 3) == 0) {
            SCalibration calibration = {210, 15, 40, 0, 1};
            char function[50] = "";
            const char *arguments = line + 3;
            int values[7];
            int words;
 int i;
            int result;
            formatText(answer, TEXT_SIZE, "msk: %s", "???");
            i = 1; words = 0; for (;i < (int)strlen(arguments); i++) if (arguments[i] != ' ' && line[i + 2] == ' ') words++;
            switch (words) {
            case 0:
                result = calibrateSelf();
                copyText(function, "sokal99_new_selbstkalibrierung()");
                break;
            case 1: {
                int distance = DEFAULT_DISTANCE;
                scanText(arguments, "%ld", &distance);
                result = calibrateDistance(&calibration, distance);
                copyText(function, "sokal99_new_sofortkalibrierung2(&mmiRadInfo, mmp16)");
                break;
            }
            case 2: {
                short *const pitch = &calibration.m_pitch;
                scanText(arguments, "%d %d", &values[0], &values[1]);
                calibration.m_yaw = values[0];
                *pitch = values[1];
                result = calibrateQuickly(&calibration);
                copyText(function, "sokal99_new_schnelle_selbstkalibrierung(&mmiRadInfo)");
                break;
            }
            case 3:
            case 4:
            case 5:
            case 6:
            case 7: {
                scanText(arguments, "%d %d %d %d %d %d %d", &values[0], &values[1], &values[2], &values[3], &values[4], &values[5],
                    &values[6]);
                calibration.m_width = values[0];
                calibration.m_rim = values[1];
                calibration.m_ratio = values[2];
                calibration.m_pulses = values[3];
                calibration.m_isReduced = values[4];
                calibration.m_yaw = values[5];
                calibration.m_pitch = values[6];
                result = calibrate(&calibration);
                copyText(function, "sokal99_new_sofortkalibrierung(&mmiRadInfo)");
                break;
            }
            default:
                formatText(answer, TEXT_SIZE, "msk: %s", "Invalid parameters");
                result = -1;
                break;
            }
            switch (result) {
            case 0:
                formatText(answer, TEXT_SIZE, "msk: %s", "Calibration OK");
                navTrace(&mostDebug, "Calibration OK: function %s called.", function);
                break;
            case 1:
                formatText(answer, TEXT_SIZE, "msk: %s", "Calibration OK, rebooting ...");
                navTrace(&mostDebug, "Calibration OK: function %s called.", function);
                logEvent("nonfatal: Calibration OK, reboot necessary !");
                break;
            default:
                formatText(answer, TEXT_SIZE, "msk: %s", "Calibration error !");
                navTrace(&mostWarning, "Calibration error in function %s", function);
                break;
            }
            return answer;
        }
        if (strnicmp(line, "mpoi", 4) == 0) {
            const char *arguments = line + 4;
            if (!*arguments) {
                formatText(answer, TEXT_SIZE, "No valid parameters.");
            } else switch (*arguments) {
            case 'D':
            case 'd':
                switch (arguments[1]) {
                case '0':
                case 'N':
                case 'n':
                    mostGlobals.m_memory->m_434648 = 0;
                    break;
                case '1':
                case 'H':
                case 'h':
                    mostGlobals.m_memory->m_434648 = 1;
                    break;
                case 'L':
                case 'l':
                    mostGlobals.m_memory->m_434648 = 10000;
                    break;
                }
                formatText(answer, TEXT_SIZE, "PoiAtPos - dbm distance: %d", mostGlobals.m_memory->m_434648);
                break;
            case 'U':
            case 'u':
                if (!isDigit(arguments[1])) {
                    formatText(answer, TEXT_SIZE, "No valid distance '%s', valid: (100..10000) = (1-100 km)", arguments + 1);
                } else {
                    mostGlobals.m_memory->m_434652 = toInteger(arguments + 1);
                    if (mostGlobals.m_memory->m_434652 > 100000)
                        mostGlobals.m_memory->m_434652 = 100000;
                    else if (mostGlobals.m_memory->m_434652 < 1000)
                        mostGlobals.m_memory->m_434652 = 1000;
                    formatText(answer, TEXT_SIZE, "PoiAtPos - unit distance (100..10000) = (1-100 km) set to: %d", mostGlobals.m_memory->m_434652);
                }
                break;
            case 'J':
            case 'j':
                if (!isDigit(arguments[1])) {
                    formatText(answer, TEXT_SIZE, "No valid max of DBM jobs '%s', valid: 1..100", arguments + 1);
                } else {
                    mostGlobals.m_memory->m_434656 = toInteger(arguments + 1);
                    if (mostGlobals.m_memory->m_434656 > 100)
                        mostGlobals.m_memory->m_434656 = 100;
                    else if (mostGlobals.m_memory->m_434656 < 1)
                        mostGlobals.m_memory->m_434656 = 1;
                    formatText(answer, TEXT_SIZE, "PoiAtPos-max of DBM jobs (1..100) set to: %d", mostGlobals.m_memory->m_434656);
                }
                break;
            default:
                formatText(answer, TEXT_SIZE, "Unknown poi parameter.");
                break;
            }
            return answer;
        }
        if (strnicmp(line, "mupdate", 7) == 0) {
            const char *arguments = line + 7;
            if (*arguments) {
                formatText(answer, TEXT_SIZE, "Update not possible, unkown command %s", arguments);
            } else {
                formatText(answer, TEXT_SIZE, "Start Update");
                showPage(mostGlobals.m_owner, mostGlobals.m_owner->m_page, "PAGESWUP", 0);
            }
            return answer;
        }
        if (strnicmp(line, "mvi", 3) == 0) {
            const char *arguments = line + 3;
            const char *name = "ERROR";
            SMostVersion *target = 0;
            SMostVersion version;
            if (*arguments) switch (*arguments) {
            case 'N':
            case 'n':
                name = "NAV";
                target = &mostGlobals.m_owner->m_context->m_oldNavigation;
                version.m_type = 2;
                break;
            case 'M':
            case 'm':
                name = "MAP";
                target = &mostGlobals.m_owner->m_context->m_oldMap;
                version.m_type = 1;
                break;
            case 'U':
            case 'u':
                arguments++;
                switch (*arguments) {
                case 'N':
                case 'n':
                    name = "UPDNAV";
                    target = &mostGlobals.m_owner->m_context->m_oldUpdate;
                    version.m_type = 2;
                    break;
                case 'M':
                case 'm':
                    name = "UPDMAP";
                    target = &mostGlobals.m_owner->m_context->m_oldUpdateMap;
                    version.m_type = 1;
                    break;
                }
                break;
            }
            if (target && scanText(arguments + 1, "%s%s0x%lX", version.m_major, version.m_full, &version.m_flags) == 3)
                *target = version;
            formatText(answer, TEXT_SIZE, "%s: %s %s %d 0x%X", name, target->m_major, target->m_full, target->m_type, target->m_flags);
            mostStoreVersions();
            return answer;
        }
        if (strnicmp(line, "mlit", 4) == 0) {
            if (hasSpellMatcher)
                formatText(answer, TEXT_SIZE, "mmiOnLITSpellmMatch returns %d", -1);
            else
                formatText(answer, TEXT_SIZE, "mmiAclineMLIT: NO NDC");
            return answer;
        }
        if (strnicmp(line, "mhot", 4) == 0) {
            SMostOrder *result = mostOpenResult(mostGlobals.m_owner);
            if (!result) {
                navTrace(&mostError, "file Q:\\\\platform\\mostdev\\collect\\navsubsystem\\src\\NavCore\\mmi_most\\private\\mmi_most_acline.cpp, line %d, arg. 0x%X", 1179, 0);
                return "Ringspeicher voll!!!";
            }
            result->m_id = 0;
            result->m_type = RESULT_KIND;
            line += 4;
            result->m_state.m_value = mostGlobals.m_owner->m_context->m_diskState;
            if (*line == '0') {
                result->m_state.m_state = mostGlobals.m_owner->m_context->m_diskValue & ~HOT_FLAG;
                mostSendResult(mostGlobals.m_owner);
                return "coooool";
            }
            result->m_state.m_state = mostGlobals.m_owner->m_context->m_diskValue | HOT_FLAG;
            mostSendResult(mostGlobals.m_owner);
            return "hothothot";
        }
        return "<mmi-nix>";
    }
    return keyHandler ? keyHandler(key) : 0;
}
