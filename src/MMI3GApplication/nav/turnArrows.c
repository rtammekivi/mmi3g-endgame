/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct STurn {
    short m_angle;
    char m_isRight;
    int m_isMain;
};

struct SShape {
    int m_0[7];
    int m_kind;
    int m_32[3];
    short m_count;
};

struct SManeuver {
    char m_0[36];
    struct SShape m_shape;
    char m_84[1444];
    char m_turns[4];
};

struct SFlagWord {
    unsigned short m_value;
};

int turnCount(const void *list) __asm__("FUN_0828f8c0");
const struct STurn *turnAt(const void *list, int index) __asm__("FUN_0828c7e2");
void addArrow(unsigned int *arrows, int side, int direction, int size) __asm__("FUN_082c08b2");
int absValue(int value) __asm__("FUN_0804cdac");
void turnArrows(const struct SManeuver *maneuver, unsigned int *arrows, unsigned int *mainArrows, short *mode,
                struct SFlagWord options) __asm__("FUN_082c09dc");

void turnArrows(const struct SManeuver *maneuver, unsigned int *arrows, unsigned int *mainArrows, short *mode,
                struct SFlagWord options)
{
    unsigned short flags = options.m_value;
    const struct SShape *shape;
    int side;
    int kind = 0;
    short nearCount, farCount, nearMain, farMain;
    int farAngle;
    int nearAngle;
    int i;
    int direction;
    *arrows = 0;
    *mainArrows = 0;
    *mode = 0;
    if (!maneuver)
        return;
    shape = &maneuver->m_shape;
    switch (shape->m_kind) {
    case 11:
        side = kind = 1;
        break;
    case 10:
        side = 1;
        kind = 2;
        break;
    case 12:
        side = 1;
        kind = 3;
        break;
    case 16:
        side = 0;
        kind = 1;
        break;
    case 15:
        side = 0;
        kind = 2;
        break;
    case 17:
        side = 0;
        kind = 3;
        break;
    default:
        return;
    }
    nearCount = 0;
    farCount = 0;
    nearMain = 0;
    farMain = 0;
    farAngle = 0;
    if ((flags & 1) ^ 1) {
        for (i = 0; i < turnCount(maneuver->m_turns); i++) {
            if (side) {
                if (turnAt(maneuver->m_turns, i)->m_isRight) {
                    farCount++;
                    if (turnAt(maneuver->m_turns, i)->m_isMain)
                        farMain++;
                    farAngle = turnAt(maneuver->m_turns, i)->m_angle;
                } else if (turnAt(maneuver->m_turns, i)->m_angle < -20) {
                    nearCount++;
                    if (turnAt(maneuver->m_turns, i)->m_isMain)
                        nearMain++;
                    nearAngle = turnAt(maneuver->m_turns, i)->m_angle;
                }
            } else {
                if (!turnAt(maneuver->m_turns, i)->m_isRight) {
                    farCount++;
                    if (turnAt(maneuver->m_turns, i)->m_isMain)
                        farMain++;
                    farAngle = turnAt(maneuver->m_turns, i)->m_angle;
                } else if (turnAt(maneuver->m_turns, i)->m_angle > 20) {
                    nearCount++;
                    if (turnAt(maneuver->m_turns, i)->m_isMain)
                        nearMain++;
                    nearAngle = turnAt(maneuver->m_turns, i)->m_angle;
                }
            }
        }
        if (kind == 1) {
            if (farCount > 1) {
                addArrow(arrows, side, 64, 5);
                addArrow(arrows, side, 96, 5);
                if (farMain == farCount) {
                    addArrow(mainArrows, side, 96, 5);
                    addArrow(mainArrows, side, 64, 5);
                }
            } else if (farCount == 1) {
                direction = 96;
                if (absValue(farAngle) <= 112)
                    direction = 64;
                addArrow(arrows, side, direction, 5);
                if (farMain)
                    addArrow(mainArrows, side, direction, 5);
            }
        }
        if (kind == 2 && farCount) {
            addArrow(arrows, side, 96, 5);
            if (farMain)
                addArrow(mainArrows, side, 96, 5);
        }
        if (kind == 3) {
            if (nearCount > 1) {
                addArrow(arrows, side, 32, 5);
                addArrow(arrows, side, 64, 5);
                if (nearMain == nearCount) {
                    addArrow(mainArrows, side, 32, 5);
                    addArrow(mainArrows, side, 64, 5);
                }
            }
            if (nearCount == 1) {
                direction = 64;
                if (absValue(farAngle) <= 67)
                    direction = 32;
                addArrow(arrows, side, direction, 5);
                if (nearMain)
                    addArrow(mainArrows, side, direction, 5);
            }
        }
    }
    if ((((flags >> 2) & 1) || kind != 3) && (((flags >> 1) & 1) || kind != 1) && (((flags >> 3) & 1) || kind != 2 || !farCount)) {
        if (shape->m_count - 1 > 1)
            *mode = 2;
        if (shape->m_count == 2)
            *mode = 1;
    }
}
