/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *to, int value, unsigned int size);

struct SPoint {
    int m_x;
    int m_y;
    int m_8;
};

struct STurnInfo {
    short m_angle;
    short m_turn;
    int m_distance;
    SPoint m_point;
    int m_isValid;
};

struct SGuidancePoints {
    int m_0;
    int m_4;
    int m_8;
    short m_timer;
    int m_10;
    char m_14[988];
};


void clearPoint(SPoint *point) __asm__("FUN_082c30d4");
int createTimer(int kind) __asm__("FUN_08e854cc");

int turnOf(const STurnInfo *const info) __asm__("FUN_082d2094");
void clearTurnInfo(STurnInfo *const info) __asm__("FUN_082d20c0");
void readTurnInfo(const STurnInfo *const info, short *turn, int *distance) __asm__("FUN_082d21b4");
void initGuidancePoints(SGuidancePoints *points) __asm__("FUN_082d2cd8");

int turnOf(const STurnInfo *const info)
{
    int turn = -1;
    if (info->m_isValid)
        turn = info->m_turn;
    return turn;
}

void clearTurnInfo(STurnInfo *const info)
{
    info->m_angle = 0;
    info->m_turn = 0;
    info->m_distance = 0;
    clearPoint(&info->m_point);
    info->m_isValid = 0;
}

void readTurnInfo(const STurnInfo *const info, short *turn, int *distance)
{
    if (info->m_isValid) {
        *distance = info->m_distance;
        *turn = info->m_turn;
    } else
        *distance = -1;
}

void initGuidancePoints(SGuidancePoints *points)
{
    points->m_0 = -1;
    points->m_4 = -1;
    points->m_8 = -1;
    points->m_timer = createTimer(2);
    points->m_10 = 0;
    memset(points->m_14, 0, 988);
}
