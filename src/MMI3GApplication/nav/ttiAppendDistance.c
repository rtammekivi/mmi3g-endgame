/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

enum { TTI_WAY_NAME = 1, TTI_NEARBY_NAME = 3, TTI_NEARBY = 0x2002, TTI_TEXT = 0x3000 };
enum { TTI_MODE_JUNCTIONS = 1, TTI_LARGEST_TURN_COUNT = 2 };

typedef struct STtiItemList STtiItemList;

typedef struct {
    char m_id[10];
    char m_name[38];
    char m_otherName[224];
    int m_heading;
} STtiPlace;

typedef struct {
    int m_0[2];
    int m_mode;
} SVehicleSettings;

int ttiAppendText(STtiItemList *items, int kind, const char *text) __asm__("FUN_08e9e688");
int ttiAppend(STtiItemList *items, int kind) __asm__("FUN_08e9e750");
const char *wayText(const char *name) __asm__("FUN_08289e1c");
const char *plainText(const char *name) __asm__("FUN_08289e2c");
int isHeadingValid(const int *heading) __asm__("FUN_08289a7c");
int isMotorwayTurn(const int *heading) __asm__("FUN_0828b01c");
int isJunctionTurn(const int *heading) __asm__("FUN_0828b000");
unsigned turnCount(const int *heading) __asm__("FUN_08289a96");
void rgTrace(void *channel, const char *format, ...) __asm__("FUN_08e832b0");
void ttiAppendDistance(STtiPlace *place, int text, unsigned nearbyCount, STtiItemList *items) __asm__("FUN_08289e3c");

extern char g_traceInfo[] __asm__("d_09cb7b44");
extern const char s_nearby[] __asm__("s_0945ba04");
extern const char s_nearbyName[] __asm__("s_0945ba18");
extern SVehicleSettings *const g_vehicleSettings __asm__("d_09874968");

static inline void appendNearby(STtiPlace *place, STtiItemList *items)
{
    ttiAppendText(items, TTI_WAY_NAME, wayText(place->m_name));
    ttiAppend(items, TTI_NEARBY);
    rgTrace(g_traceInfo, s_nearby, place->m_id, TTI_NEARBY, wayText(place->m_name));
    ttiAppend(items, TTI_TEXT);
}

static inline const char *shownName(STtiPlace *place)
{
    if (!place->m_otherName[0])
        return wayText(place->m_name);
    return plainText(place->m_otherName);
}

void ttiAppendDistance(STtiPlace *place, int text, unsigned nearbyCount, STtiItemList *items)
{
    if (!place->m_name[0])
        return;
    if (g_vehicleSettings->m_mode == TTI_MODE_JUNCTIONS) {
        int isTextless;
        if (text)
            isTextless = 0;
        else
            isTextless = 1;
        if ((isTextless && !nearbyCount) && isHeadingValid(&place->m_heading)
            && (isMotorwayTurn(&place->m_heading) || isJunctionTurn(&place->m_heading)))
            appendNearby(place, items);
    } else {
        if ((!text & !nearbyCount) && isHeadingValid(&place->m_heading)
            && (isMotorwayTurn(&place->m_heading) || turnCount(&place->m_heading) <= TTI_LARGEST_TURN_COUNT))
            appendNearby(place, items);
        if (!nearbyCount && isHeadingValid(&place->m_heading)
            && (isMotorwayTurn(&place->m_heading) || turnCount(&place->m_heading) <= TTI_LARGEST_TURN_COUNT)) {
            const char *name = shownName(place);
            ttiAppendText(items, TTI_NEARBY_NAME, name);
            rgTrace(g_traceInfo, s_nearbyName, place->m_id, name);
        }
    }
}
