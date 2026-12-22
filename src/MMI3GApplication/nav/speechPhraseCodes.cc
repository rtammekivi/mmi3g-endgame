/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 */

class CSpeechPhrase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void setValue(int value);
    virtual void setCount(int count);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void setUnit(int unit);
};

class CSpeechDistance {
public:
    int isSet() const __asm__("FUN_082f7f7c");
    int unit() const __asm__("FUN_082f7f6c");
    int fraction() const __asm__("FUN_082f369a");
};

extern "C" unsigned strlen(const char *text);
extern const char noText[] __asm__("s_0947f534");
extern char spelledText[] __asm__("d_09cd89f8");

int characterCount(const char *text) __asm__("FUN_08e7e2a4");
int isMotorway(int road) __asm__("FUN_08edbf6c");
int isExpressway(int road) __asm__("FUN_08edbfe4");
int isFederalRoad(int road) __asm__("FUN_08edbfcc");
int isCountryRoad(int road) __asm__("FUN_08edbfb4");
int isLocalRoad(int road) __asm__("FUN_08edbf9c");
int isConnection(int road) __asm__("FUN_08edbf84");
int isFerry(int road) __asm__("FUN_08edbf54");

int laneFromSide(int side) __asm__("FUN_082f7f90");
int phraseFromRoad(int road) __asm__("FUN_082f7fc0");
int gongFromDistance(unsigned distance) __asm__("FUN_082f8080");
int phraseFromManeuver(int maneuver) __asm__("FUN_082f80fc");
int genderCode(int gender) __asm__("FUN_082f8154");
int sideFromTurn(unsigned turn) __asm__("FUN_082f81a8");
int turnFromManeuver(int maneuver) __asm__("FUN_082f81d4");
void applyDistance(CSpeechPhrase *phrase, const CSpeechDistance *distance) __asm__("FUN_082f820c");
const char *spelled(const char *text) __asm__("FUN_082f82dc");

int laneFromSide(int side)
{
    switch (side) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 3;
    default:
        return -1;
    }
}

int phraseFromRoad(int road)
{
    if (road == 38)
        return 7;
    if (road == 68)
        return 10;
    if (isMotorway(road))
        return 4;
    if (isExpressway(road))
        return 5;
    if (isFederalRoad(road))
        return 0;
    if (isCountryRoad(road))
        return road == 56 ? 3 : 2;
    if (isLocalRoad(road))
        return 8;
    if (isConnection(road)) {
        switch (road) {
        case 8:
        case 11:
            return 9;
        case 9:
        case 10:
            return 10;
        default:
            return 1;
        }
    }
    if (isFerry(road))
        return 6;
    return 1;
}

int gongFromDistance(unsigned distance)
{
    switch (distance) {
    case 0:
        return -1;
    case 1:
        return 0;
    case 2:
        return 4;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return -1;
    case 6:
        return 3;
    default:
        return -1;
    }
}

int phraseFromManeuver(int maneuver)
{
    switch (maneuver) {
    case 55:
        return 13;
    case 56:
        return 14;
    case 59:
        return 11;
    case 65:
        return 10;
    case 60:
        return 12;
    case 63:
        return 4;
    case 66:
        return 8;
    case 51:
        return 7;
    case 62:
        return 9;
    default:
        return -1;
    }
}

int turnFromManeuver(int maneuver)
{
    switch (maneuver) {
    case 3:
    case 7:
        return 0;
    case 4:
    case 8:
        return 2;
    case 5:
    case 9:
        return 1;
    case 6:
    case 10:
        return 3;
    default:
        return -1;
    }
}

int genderCode(int gender)
{
    switch (gender) {
    case 1:
        return -2;
    case 2:
        return -3;
    default:
        return -1;
    }
}

int sideFromTurn(unsigned turn)
{
    switch (turn) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        return 0;
    case 2:
    case 7:
    case 8:
    case 9:
    case 10:
        return 1;
    default:
        return -1;
    }
}

void applyDistance(CSpeechPhrase *phrase, const CSpeechDistance *distance)
{
    if (!distance->isSet())
        return;
    if (distance->unit() == 5) {
        phrase->setUnit(3);
        switch (distance->fraction()) {
        case 1:
            phrase->setCount(-2);
            break;
        case 2:
            phrase->setCount(-3);
            break;
        case 3:
            phrase->setCount(-4);
            break;
        default:
            phrase->setCount(-1);
            break;
        }
    } else {
        phrase->setUnit(gongFromDistance(distance->unit()));
        phrase->setValue(distance->fraction());
    }
}

const char *spelled(const char *text)
{
    int length = 0;
    if (text)
        length = strlen(text);
    int isEmpty = !text | !length;
    if (isEmpty)
        return noText;
    if (length == 1)
        return text;
    int i;
    int count = characterCount(text);
    if (count == 1) {
        for (i = 0; i <= 6; i += 2) {
            spelledText[i] = *text++;
            spelledText[i + 1] = ' ';
            if (!*text) {
                spelledText[i + 1] = 0;
                return spelledText;
            }
        }
    } else {
        for (i = 0; i < count; i++)
            spelledText[i] = *text++;
        spelledText[i] = 0;
        return spelledText;
    }
    spelledText[7] = 0;
    return spelledText;
}
