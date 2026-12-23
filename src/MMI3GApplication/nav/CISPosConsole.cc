/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN10CTextInputC1EPKcii=0x08e7d8d0 __fpscr_values=0x09a61230 */
#include "CISPosPath.h"

enum { ReplySize = 200 };

struct SCalibration {
    int m_values[10];
};

struct SStartPlace {
    int m_id;
    const char *m_name;
    CISPosGeo m_position;
};

class CTextInput {
public:
    CTextInput(const char *text, int, int);
    int match(const char *word) __asm__("FUN_08e7de38");
    int isValid() const __asm__("FUN_08e78818");
    UInt32 readUnsigned() __asm__("FUN_08e7883c");
    int readInteger() __asm__("FUN_08e78850");
    float readFloat() __asm__("FUN_08e78890");
    int readCoordinate() __asm__("FUN_08ee88c8");
    int readFlag() __asm__("FUN_08ee88dc");
    UInt16 readShort() __asm__("FUN_08ee88f0");

private:
    int m_values[8];
};

class CISPosModule {
public:
    virtual void run0();
    virtual void run4();
    virtual void run8();
    virtual void run12();
    virtual void run16();
    virtual void start();
};

class CISPosMapFactory {
public:
    virtual IPathMap *create();
};

extern CISPosModule *posModule __asm__("d_09a5c008");
extern IPathMap *posMap __asm__("d_09a5c00c");
extern int savedX __asm__("d_09a5c010");
extern int savedY __asm__("d_09a5c014");
extern SPosTrace consoleTrace __asm__("d_09a5b684");
extern char reply[ReplySize] __asm__("d_09d2e50c");
extern const unsigned short *characterTypes __asm__("d_09a610f0");

extern const char s_size[] __asm__("s_09917a88");
extern const char s_setMmp[] __asm__("s_09917b08");
extern const char s_wordMeter[] __asm__("s_09917b18");
extern const char s_meter[] __asm__("s_09917b20");
extern const char s_wordDelay[] __asm__("s_09917b2c");
extern const char s_delay[] __asm__("s_09917b34");
extern const char s_wordPosition[] __asm__("s_09917b40");
extern const char s_position[] __asm__("s_09917b44");
extern const char s_wordX[] __asm__("s_09917b58");
extern const char s_savedX[] __asm__("s_09917b5c");
extern const char s_wordY[] __asm__("s_09917b68");
extern const char s_savedY[] __asm__("s_09917b6c");
extern const char s_wordRaw[] __asm__("s_09917b78");
extern const char s_raw[] __asm__("s_09917b80");
extern const char s_rawUsage[] __asm__("s_09917b98");
extern const char s_wordDirection[] __asm__("s_09917bc0");
extern const char s_wordVector[] __asm__("s_09917bc4");
extern const char s_unknownVector[] __asm__("s_09917bc8");
extern const char s_wordMmp[] __asm__("s_09917be0");
extern const char s_unknown[] __asm__("s_09917be4");
extern const char s_defaultStart[] __asm__("s_09917c00");
extern const char s_start[] __asm__("s_09917c10");
extern const char s_unknownStart[] __asm__("s_09917c1c");
extern const char s_detour[] __asm__("s_09917c40");
extern const char s_factor[] __asm__("s_09917c48");
extern const char s_period[] __asm__("s_09917c58");
extern const char s_demoOn[] __asm__("s_09917c6c");
extern const char s_demoOff[] __asm__("s_09917c78");

int format(char *buffer, int size, const char *text, ...) __asm__("FUN_08e85840");
int toInteger(const char *text) __asm__("FUN_0804c9d8");
int toLong(const char *text) __asm__("FUN_080493ec");
CISPosModule *createModule() __asm__("FUN_08ee86cc");
CISPosMapFactory *getMapFactory() __asm__("FUN_08ea9b94");
int calibrate(const SCalibration *calibration, int distance) __asm__("FUN_08ee08a8");
int setStartPosition(const CISPosGeo *position, short direction) __asm__("FUN_08ee0aec");
int getStartPlace(int index, SStartPlace *place) __asm__("FUN_08edb370");
void clearPosition(CISPosGeo *position) __asm__("FUN_0827c2cc");
void setPosition(CISPosGeo *position, int x, int y) __asm__("FUN_0827c3b8");
int fromDegrees(int x, int y, CISPosGeo *position) __asm__("FUN_0827cc58");
int readLink(int vid, int isForward, SXacLink *link) __asm__("FUN_082731d4");
void getPointOnLink(const CISPosGeo *start, const CISPosGeo *end, int length, int offset, CISPosGeo *point) __asm__("FUN_0827c844");

int createPosition(CISPosModule *module) __asm__("FUN_08ee8710");
int createMap() __asm__("FUN_08ee8824");
const char *calibrationCommand(const char *text) __asm__("FUN_08ee8974");
const char *positionCommand(const char *text) __asm__("FUN_08ee8a04");
const char *startCommand(const char *text) __asm__("FUN_08ee8f74");
const char *demoCommand(const char *text) __asm__("FUN_08ee9058");

inline int isDigit(int character) { return characterTypes[character] & 32; }

inline short toCompass(float heading)
{
    short result = static_cast<short>(90.0f - heading + 0.5f);
    if (result < 0)
        result += 360;
    return result;
}

int createPosition(CISPosModule *module)
{
    navTrace(&consoleTrace, s_size, 14688);
    int isWanted = !posModule || module;
    if (isWanted) {
        if (module)
            posModule = module;
        else
            posModule = createModule();
    }
    if (posModule)
        posModule->start();
    return posModule != 0;
}

int createMap()
{
    if (!posMap)
        posMap = getMapFactory()->create();
    return posMap != 0;
}

int CISPosDemo::setPeriod(UInt32 period)
{
    if (static_cast<UInt16>(period - 10) > 1990)
        return 0;
    m_period = period / 10;
    return 1;
}

const char *calibrationCommand(const char *text)
{
    if (text) {
        text += 7;
        while (*text && !isDigit(*text))
            text++;
        int distance = toLong(text);
        if (distance > 0) {
            SCalibration calibration;
            memset(&calibration, 0, sizeof(calibration));
            if (!calibrate(&calibration, distance))
                format(reply, ReplySize, s_setMmp, distance);
        }
    }
    return reply;
}

const char *positionCommand(const char *text)
{
    if (text) {
        CTextInput input(text, 0, 0);
        if (input.match(s_wordMeter)) {
            format(reply, ReplySize, s_meter, getPosition()->getCar()->getWay());
        } else if (input.match(s_wordDelay)) {
            getKernel()->m_delay = input.readInteger();
            format(reply, ReplySize, s_delay, getKernel()->m_delay);
        } else if (input.match(s_wordPosition)) {
            CISPosGeo position;
            float x;
            float y;
            float heading;
            float first = input.readFloat();
            float second = input.readFloat();
            float third = input.readFloat();
            float fourth = input.readFloat();
            float fifth = input.readFloat();
            if (input.isValid()) {
                x = first + second / 60.0f;
                y = third + fourth / 60.0f;
                heading = fifth;
            } else {
                x = first;
                y = second;
                heading = third;
            }
            savedX = static_cast<int>(x * 100000.0f);
            savedY = static_cast<int>(y * 100000.0f);
            fromDegrees(savedX, savedY, &position);
            setStartPosition(&position, toCompass(heading));
            format(reply, ReplySize, s_position, savedX, savedY, static_cast<int>(heading));
        } else if (input.match(s_wordX)) {
            float x;
            float degrees = input.readFloat();
            float minutes = input.readFloat();
            if (input.isValid())
                x = degrees + minutes / 60.0f;
            else
                x = degrees;
            savedX = static_cast<int>(x * 100000.0f);
            format(reply, ReplySize, s_savedX, savedX);
        } else if (input.match(s_wordY)) {
            float y;
            float degrees = input.readFloat();
            float minutes = input.readFloat();
            if (input.isValid())
                y = degrees + minutes / 60.0f;
            else
                y = degrees;
            savedY = static_cast<int>(y * 100000.0f);
            format(reply, ReplySize, s_savedY, savedY);
        } else if (input.match(s_wordRaw)) {
            int x = input.readCoordinate();
            int y = input.readCoordinate();
            int heading = input.readInteger();
            if (input.isValid()) {
                CISPosGeo position;
                setPosition(&position, x, y);
                setStartPosition(&position, heading);
                format(reply, ReplySize, s_raw, position.m_x, position.m_y, heading);
            } else {
                format(reply, ReplySize, s_rawUsage);
            }
        } else if (input.match(s_wordDirection)) {
            CISPosGeo position;
            float heading = input.readFloat();
            fromDegrees(savedX, savedY, &position);
            setStartPosition(&position, toCompass(heading));
            format(reply, ReplySize, s_position, savedX, savedY, static_cast<int>(heading));
        } else if (input.match(s_wordVector)) {
            UInt32 vid = input.readUnsigned();
            int isForward = 0;
            if (input.isValid()) {
                int flag = input.readFlag();
                if (input.isValid())
                    isForward = flag != 0;
            }
            CISPosGeo position;
            SXacLink link;
            if (readLink(vid, isForward, &link)) {
                format(reply, ReplySize, s_unknownVector, vid, isForward);
            } else {
                getPointOnLink(&link.m_start, &link.m_road.m_end, link.m_road.m_length, link.m_road.m_length / 2, &position);
                setStartPosition(&position, link.m_road.m_direction);
                format(reply, ReplySize, s_raw, position.m_x, position.m_y, link.m_road.m_direction);
            }
        } else if (input.match(s_wordMmp)) {
            int distance = input.readInteger();
            if (distance > 0) {
                SCalibration calibration;
                memset(&calibration, 0, sizeof(calibration));
                if (!calibrate(&calibration, distance))
                    format(reply, ReplySize, s_setMmp, distance);
            }
        } else {
            format(reply, ReplySize, s_unknown);
        }
    }
    return reply;
}

const char *startCommand(const char *text)
{
    if (!text)
        return 0;
    SStartPlace place;
    int index = toInteger(text + 3);
    if (!index) {
        clearPosition(&place.m_position);
        if (setStartPosition(&place.m_position, 0)) {
            format(reply, ReplySize, s_defaultStart);
            return reply;
        }
    }
    if (!getStartPlace(index, &place)) {
        if (setStartPosition(&place.m_position, 0)) {
            format(reply, ReplySize, s_start, place.m_name);
            return reply;
        }
    }
    return s_unknownStart;
}

const char *demoCommand(const char *text)
{
    if (!text)
        return 0;
    const char *mode = text + 3;
    if (*mode == '0') {
        getPosition()->getDemo()->m_isActive = 0;
        getPosition()->restart();
    } else if (*mode == '1') {
        getPosition()->getDemo()->setActive(1);
        getPosition()->restart();
    } else if (*mode == '2') {
        getPosition()->getDemo()->setActive(getPosition()->getDemo()->isActive() ^ 1);
        getPosition()->restart();
    } else if (*mode == '3' && getPosition()->getDemo()->isActive()) {
        getPosition()->getDemo()->connect();
        format(reply, ReplySize, s_detour);
        return reply;
    } else if (*mode == '4') {
        CTextInput input(text + 4, 0, 0);
        float factor = input.readFloat();
        if (input.isValid() && getPosition()->getDemo()->setFactor(factor)) {
            format(reply, ReplySize, s_factor, factor);
            return reply;
        }
    } else if (*mode == '5') {
        CTextInput input(text + 4, 0, 0);
        UInt16 period = input.readShort();
        if (input.isValid() && getPosition()->getDemo()->setPeriod(period)) {
            format(reply, ReplySize, s_period, period);
            return reply;
        }
    }
    if (getPosition()->getDemo()->isActive())
        format(reply, ReplySize, s_demoOn);
    else
        format(reply, ReplySize, s_demoOff);
    return reply;
}
