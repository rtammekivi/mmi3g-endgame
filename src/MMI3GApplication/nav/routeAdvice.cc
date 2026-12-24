/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CNavRouteListD1Ev=0x0821e9f4 _ZN14CManeuverTextsC1Ev=0x0828b29c _ZN12CXacAdvFlagsC1Ev=0x08287284 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *to, int value, unsigned int size);

class CNavRouteList {
public:
    ~CNavRouteList();

private:
    int m_values[82];
};

class CManeuverTexts {
public:
    CManeuverTexts();
    CManeuverTexts &set(const int *place) __asm__("FUN_0828b14c");

private:
    int m_values[4];
    CNavRouteList m_routes;
};

struct CXacAdvFlags {
    CXacAdvFlags();

    char m_bits;
};

struct CXacAdvice {
    void prepare() __asm__("FUN_08287228");

    int m_id;
    char m_value;
    CXacAdvFlags m_flags;
};

struct CXacRouteState {
    int getSegment() __asm__("FUN_082870fc");

    int m_values[494];
    int m_way;
};

class CXacAdviceList {
public:
    void clear() __asm__("FUN_0828767c");
    void add(CXacAdvice *advice, int segment) __asm__("FUN_08287140");
    void addStart() __asm__("FUN_08287668");
    void addSide(int isRight) __asm__("FUN_08287a38");
    void addDirection(int direction) __asm__("FUN_08287aac");
    void addTurn(int isRight, int isFlagged) __asm__("FUN_082879a4");
    void addUTurn(int isRight, int isSmall) __asm__("FUN_08287298");
    void addExits(int isRight, int count) __asm__("FUN_082873c0");
    void addAngle(int id, int angle, int isShown) __asm__("FUN_082874b8");
    void addRoundabout(int angle) __asm__("FUN_08287558");
    void addSmallUTurn(int isRight, int count) __asm__("FUN_08287bec");
    void addRightExit() __asm__("FUN_08287750");
    void addLeftExit() __asm__("FUN_082876e8");
    void addFork(int isRight) __asm__("FUN_082878ac");
    void addRamp(int isRight) __asm__("FUN_08287928");
    void addStraight() __asm__("FUN_08287694");
    void addUnknown() __asm__("FUN_08287844");
};

struct CRouteStep {
    int m_values[2];
    unsigned int m_way;
    int m_value;
    int m_place[2];
    int m_state;
    int m_value2;
    int m_type;
};

class CRouteCalculator {
public:
    int isShown() const { return m_isShown; }

    int m_values[6];
    short m_length;
    int m_direction;
    int m_values2[8];
    int m_type;
    int m_values3[3];
    short m_exit;
    short m_values4[12];
    short m_turnAngle;
    short m_values5[6];
    short m_angle;
    short m_unused;
    short m_isRight;
    int m_values6[10];
    CRouteStep m_steps[3];
    int m_values7[308];
    unsigned int m_unused2 : 2;
    unsigned int m_isShown : 1;
    unsigned int m_unused3 : 29;
    int m_place[2];
};

int addAdvice(CRouteCalculator *calculator, CXacAdviceList *list) __asm__("FUN_08288c44");
void addNextAdvice(CRouteCalculator *calculator, CXacAdviceList *list) __asm__("FUN_08289138");

extern CXacRouteState adviceRoute __asm__("d_09c9aec4");

int addTurns(int isRight, const void *place, CXacAdviceList *list, int isEnd, int withOthers) __asm__("FUN_08288674");
void addRoundaboutExits(int isRight, const void *place, CXacAdviceList *list, int isEnd, int withExits)
    __asm__("FUN_0828880c");
void addSegment(CRouteCalculator *calculator, CXacAdviceList *list, int value) __asm__("FUN_082877b8");
void addAngledExit(CRouteCalculator *calculator, CXacAdviceList *list, int isRight, int angle) __asm__("FUN_08288994");

int addAdvice(CRouteCalculator *calculator, CXacAdviceList *list)
{
    adviceRoute.m_way = 0;
    const int type = calculator->m_type;
    int isRight = calculator->m_isRight;
    int turnAngle = calculator->m_turnAngle;
    const int direction = calculator->m_direction;
    int angle = calculator->m_angle;
    int exit = calculator->m_exit;
    int isSmall = 0;
    switch (type) {
    case 11:
        addAngledExit(calculator, list, 1, 0x20);
        break;
    case 10:
        addAngledExit(calculator, list, 1, 0x40);
        break;
    case 12:
        addAngledExit(calculator, list, 1, 0x60);
        break;
    case 34:
        addAngledExit(calculator, list, 1, 0x40);
        break;
    case 16:
        addAngledExit(calculator, list, 0, 0x20);
        break;
    case 15:
        addAngledExit(calculator, list, 0, 0x40);
        break;
    case 17:
        addAngledExit(calculator, list, 0, 0x60);
        break;
    case 35:
        addAngledExit(calculator, list, 0, 0x40);
        break;
    case 20:
        list->addRoundabout(0);
        break;
    case 5:
        list->addSide(1);
        break;
    case 6:
        list->addSide(0);
        break;
    case 7:
        list->addDirection(0);
        break;
    case 8:
        list->addDirection(2);
        break;
    case 9:
        list->addDirection(1);
        break;
    case 3:
    case 4:
    case 47:
        if (!addTurns(isRight == 1, calculator->m_place, list, type == 4, 1))
            addSegment(calculator, list, 0);
        break;
    case 45:
        addRoundaboutExits(isRight == 1, calculator->m_place, list, 0, 1);
        break;
    case 56:
        isSmall = 1;
    case 50:
        list->addUTurn(1, isSmall);
        break;
    case 57:
        isSmall = 1;
    case 51:
        list->addUTurn(0, isSmall);
        break;
    case 52:
        list->addSmallUTurn(1, 1);
        break;
    case 53:
        list->addSmallUTurn(0, 1);
        break;
    case 54:
        list->addSmallUTurn(1, 2);
        break;
    case 55:
        list->addSmallUTurn(0, 2);
        break;
    case 14:
        list->addSide(1);
        break;
    case 19:
        list->addSide(0);
        break;
    case 13:
        list->addExits(1, exit - 1);
        break;
    case 18:
        list->addExits(0, exit - 1);
        break;
    case 21:
        list->addRightExit();
        break;
    case 27:
        list->addRightExit();
        break;
    case 28:
        list->addLeftExit();
        break;
    case 22:
        list->addLeftExit();
        break;
    case 2:
        list->addTurn(isRight, calculator->m_length == -2);
        break;
    case 41:
        if (direction == 7) {
            list->addUnknown();
        } else {
            int value = angle;
            int id = 6;
            int isShown = 1;
            switch (direction) {
            case 1:
                id = 9;
                break;
            case 2:
                id = 8;
                break;
            case 7:
                id = 10;
                break;
            case 4:
                id = 7;
                break;
            case 3:
                id = 6;
                if (!calculator->isShown())
                    isShown = 0;
                break;
            case 8:
                id = 2;
                break;
            case 9:
                id = 4;
                break;
            case 6:
                id = 6;
                value = turnAngle;
                break;
            case 5:
                id = 6;
                break;
            }
            list->addAngle(id, value, isShown);
        }
        break;
    case 0:
        list->addStart();
        break;
    case 30:
    case 33:
    case 44:
        addSegment(calculator, list, 0);
        break;
    case 31:
    case 32:
        list->addStraight();
        break;
    case 42:
    case 46:
        addSegment(calculator, list, 0);
        break;
    case 1:
        if (direction == 7)
            list->addUnknown();
        else if (direction == 1)
            list->addAngle(9, angle, 1);
        else
            addSegment(calculator, list, 0);
        break;
    case 43:
        list->addRamp(isRight);
        break;
    case 23:
        list->addFork(isRight);
        break;
    case 24: {
        CXacAdvice advice;
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 31;
        if (isRight)
            advice.m_value = 0x40;
        else
            advice.m_value = 0xc0;
        advice.prepare();
        list->add(&advice, adviceRoute.getSegment());
        break;
    }
    case 25:
    case 26:
        addSegment(calculator, list, 0);
        break;
    }
    return 0;
}

static inline int isActive(const CRouteStep *steps, int index)
{
    if (steps[index].m_state == 1 || steps[index].m_state == 2)
        return 1;
    return 0;
}

static inline const CRouteStep *at(const CRouteStep *steps, int index, int stride)
{
    return (const CRouteStep *)((const char *)steps + index * stride);
}

void addNextAdvice(CRouteCalculator *calculator, CXacAdviceList *list)
{
    const CRouteStep *steps = calculator->m_steps;
    int isRight = calculator->m_isRight;
    int type = calculator->m_type;
    int error = addAdvice(calculator, list);
    int index = 1;
    if (type >= 50 && type <= 57 && type == steps[1].m_type)
        index = 2;
    if (((index <= 4) & (error == 0)) == 0)
        return;
    int stride;
    __asm__ ("" : "=r" (stride) : "0" (sizeof(CRouteStep)), "r" (index), "r" (index), "r" (index));
    if (!isActive(at(steps, index, stride), 0))
        return;
    const CRouteStep *step = at(steps, index, stride);
    adviceRoute.m_way = step->m_way & 0xffff7ffe;
    int isSmall = 0;
    switch (step->m_type) {
    case 11:
        list->clear();
        list->addRoundabout(0xe0);
        break;
    case 10:
    case 34:
        list->clear();
        list->addRoundabout(0xc0);
        break;
    case 12:
        list->clear();
        list->addRoundabout(0xa0);
        break;
    case 16:
        list->clear();
        list->addRoundabout(0x20);
        break;
    case 15:
    case 35:
        list->clear();
        list->addRoundabout(0x40);
        break;
    case 17:
        list->clear();
        list->addRoundabout(0x60);
        break;
    case 20:
        list->clear();
        list->addRoundabout(0);
        break;
    case 5:
    case 14:
        list->clear();
        list->addSide(1);
        break;
    case 6:
    case 19:
        list->clear();
        list->addSide(0);
        break;
    case 7:
        list->clear();
        list->addDirection(0);
        break;
    case 8:
        list->clear();
        list->addDirection(2);
        break;
    case 9:
        list->clear();
        list->addDirection(1);
        break;
    case 3:
    case 47: {
        list->clear();
        CManeuverTexts place;
        place.set(step->m_place);
        if (!addTurns(isRight == 1, &place, list, 0, 0))
            addSegment(calculator, list, 0);
        break;
    }
    case 45: {
        CManeuverTexts place;
        place.set(step->m_place);
        list->clear();
        addRoundaboutExits(isRight == 1, &place, list, 0, 0);
        break;
    }
    case 56:
        isSmall = 1;
    case 50:
        list->clear();
        list->addUTurn(1, isSmall);
        break;
    case 57:
        isSmall = 1;
    case 51:
        list->clear();
        list->addUTurn(0, isSmall);
        break;
    case 13:
    case 52:
    case 54:
        list->clear();
        list->addExits(1, 0);
        break;
    case 18:
    case 53:
    case 55:
        list->clear();
        list->addExits(0, 0);
        break;
    case 2:
        list->clear();
        list->addTurn(isRight, 0);
        break;
    case 21:
    case 27:
        list->clear();
        list->addRightExit();
        break;
    case 22:
    case 28:
        list->clear();
        list->addLeftExit();
        break;
    case 43:
        list->clear();
        list->addRamp(isRight);
        break;
    case 23:
        list->clear();
        list->addFork(isRight);
        break;
    case 24:
        list->clear();
        list->addTurn(isRight, calculator->m_length == -2);
        break;
    case 26:
        list->clear();
        addSegment(calculator, list, 0);
        break;
    case 25:
    case 30:
    case 31:
    case 32:
    case 33:
    case 44:
        list->clear();
        list->addStraight();
        break;
    }
    adviceRoute.m_way = 0;
}
