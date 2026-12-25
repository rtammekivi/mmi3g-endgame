/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -DCHBSTRING_SIZED_CTOR -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "signTextBlocks.h"

extern const char s_empty[] __asm__("s_09838fcc");
extern const char s_hyphen[] __asm__("s_09838ff4");
extern const CHBTraceInfo traceStreetLabel __asm__("d_09d0f2e4");
extern const char s_turnToStreet[] __asm__("s_09839300");
extern const char s_currentStreet[] __asm__("s_09839310");
extern const char s_currentSign[] __asm__("s_09839324");
extern const char s_partNumber[] __asm__("s_0983934c");
extern const char s_firstDirection[] __asm__("s_0983935c");
extern const char s_turnToSignText[] __asm__("s_09839370");
extern const char s_signPostStreet[] __asm__("s_09839384");
extern const char s_partTurnToStreet[] __asm__("s_098393ac");
extern const char s_partDirection[] __asm__("s_098393dc");
extern const char s_partDirection1[] __asm__("s_098393f4");
extern const char s_partDirectionIndex[] __asm__("s_0983940c");
extern const char s_partSignPostStreet[] __asm__("s_09839428");
extern const char s_char[] __asm__("s_09839450");
extern const char s_open[] __asm__("s_09839454");
extern const char s_close[] __asm__("s_09839458");
extern const char s_partExitNumber[] __asm__("s_0983945c");
extern const char s_partTurnToSign[] __asm__("s_09839474");
extern const char s_partType[] __asm__("s_09839494");
extern const char s_streetText[] __asm__("s_098394a8");

enum { TRACE_INFO = 8, DIRECTIONS = 5 };

inline void appendText(CHBString &text, const CHBString &s)
{
    if (!s.isEmpty())
        text += s;
}

inline void appendText(CHBString &text, const char *s)
{
    if (*s)
        text += s;
}

void composeSignText(const CGSignPostParser &parser, const CHBString &turnToStreet, const CHBString &currentStreet,
                     int currentSignType, const CHBString &currentSignText, CHBString &result,
                     const CGStreetBlock *blocks, unsigned blockAmount) __asm__("FUN_08d51114");
void composeSignText(const CGSignPostParser &parser, const CHBString &turnToStreet, const CHBString &currentStreet,
                     int currentSignType, const CHBString &currentSignText, CHBString &result,
                     const CGStreetBlock *blocks, unsigned blockAmount)
{
    CHBTrace trace(&traceStreetLabel);
    if (blocks) {
        trace.info(s_turnToStreet, turnToStreet.c_str());
        trace.info(s_currentStreet, currentStreet.c_str());
        trace.info(s_currentSign, currentSignType, currentSignText.c_str());
        trace.info(s_partNumber, blockAmount);

        unsigned i = 0;
        CGMapSignOptions options;
        for (; i < blockAmount; i++) {
            if (blocks[i].m_type == CGStreetBlock::TURN_TO_SIGN) {
                if (blocks[i].isSet(CGStreetBlock::HYPHENATED))
                    options.setPrefixHyphenated();
                break;
            }
        }

        CHBString exitNumber(s_empty);
        CHBString turnToSignText(s_empty);
        CHBString signPostTurnToStreet(s_empty);
        CHBString directions[DIRECTIONS] = { CHBString(s_empty), CHBString(s_empty), CHBString(s_empty),
                                             CHBString(s_empty), CHBString(s_empty) };
        short iconIndex = 0;
        CHBString street;
        CHBString signPostFromStreet;
        readFromSignPost(directions, DIRECTIONS, exitNumber, turnToSignText, parser, iconIndex, 1, signPostTurnToStreet,
                         signPostFromStreet, options);
        trace.info(s_firstDirection, directions[0].c_str());
        trace.info(s_turnToSignText, turnToSignText.c_str());
        trace.info(s_signPostStreet, street.c_str());
        if (street.length() == 0)
            street = turnToStreet;

        result = CHBString(s_empty);
        i = 0;
        int turnToLength = 0;
        int turnToPosition = 0;
        int currentLength = 0;
        int isFull = 0;
        bool hasDirection = directions[0].isEmpty() == false;
        for (; i < blockAmount & !isFull; i++) {
            const int type = blocks[i].m_type;
            switch (type) {
            case CGStreetBlock::TURN_TO_STREET:
                if (street.length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull =
                            appendStreetBlock(result, blocks[i], street, turnToLength, turnToPosition, currentLength);
                    } else {
                        result = street;
                        i = blockAmount;
                    }
                    turnToLength = result.length() - turnToPosition;
                    trace.info(s_partTurnToStreet, result.c_str(), turnToLength);
                }
                break;
            case CGStreetBlock::DIRECTION:
            case CGStreetBlock::DIRECTION_1:
                if (directions[0].length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull = appendStreetBlock(result, blocks[i], directions[0], turnToLength, turnToPosition,
                                                   currentLength);
                    } else {
                        result = directions[0];
                        i = blockAmount;
                    }
                    hasDirection = true;
                    if (blocks[i].m_type == CGStreetBlock::DIRECTION)
                        trace.info(s_partDirection, result.c_str());
                    else
                        trace.info(s_partDirection1, result.c_str());
                }
                break;
            case CGStreetBlock::DIRECTION_2:
            case CGStreetBlock::DIRECTION_3:
            case CGStreetBlock::DIRECTION_4:
            case CGStreetBlock::DIRECTION_5: {
                if (directions[type - CGStreetBlock::DIRECTION_1].length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull = appendStreetBlock(result, blocks[i], directions[type - CGStreetBlock::DIRECTION_1],
                                                   turnToLength, turnToPosition, currentLength);
                    } else {
                        result = directions[type - CGStreetBlock::DIRECTION_1];
                        i = blockAmount;
                    }
                    hasDirection = true;
                    trace.info(s_partDirectionIndex, type - CGStreetBlock::DIRECTION_1, result.c_str());
                }
                break;
            }
            case CGStreetBlock::SIGN_POST_TURN_TO_STREET:
                if (signPostTurnToStreet.length()) {
                    const int isShown = blocks[i].isClear(CGStreetBlock::ONLY_WITHOUT_DIRECTION) | !hasDirection;
                    if (isShown) {
                        if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                            isFull = appendStreetBlock(result, blocks[i], signPostTurnToStreet, turnToLength,
                                                       turnToPosition, currentLength);
                        } else {
                            result = signPostTurnToStreet;
                            i = blockAmount;
                        }
                    }
                    trace.info(s_partSignPostStreet, result.c_str());
                }
                break;
            case CGStreetBlock::CURRENT_SIGN:
                if (currentSignType && currentSignText.length() && blocks[i].isSet(CGStreetBlock::APPEND)) {
                    CHBString signText(s_char, currentSignType);
                    signText.format(s_char, (char)currentSignType);
                    if (options)
                        appendText(signText, s_hyphen);
                    appendText(signText, currentSignText);
                    isFull =
                        appendStreetBlock(result, blocks[i], signText, turnToLength, turnToPosition, currentLength);
                }
                break;
            case CGStreetBlock::SIGN_POST_FROM_STREET:
                if (signPostFromStreet.length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull = appendStreetBlock(result, blocks[i], signPostFromStreet, turnToLength, turnToPosition,
                                                   currentLength);
                    } else {
                        result = signPostFromStreet;
                        i = blockAmount;
                    }
                }
                break;
            case CGStreetBlock::CURRENT_STREET:
                if (currentStreet.length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull = appendStreetBlock(result, blocks[i], currentStreet, turnToLength, turnToPosition,
                                                   currentLength);
                    } else {
                        result = currentStreet;
                        i = blockAmount;
                    }
                    currentLength = result.length();
                }
                break;
            case CGStreetBlock::EXIT_NUMBER:
                if (exitNumber.length()) {
                    if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                        isFull = appendStreetBlock(result, blocks[i],
                                                   concat(concat(CHBString(s_open), exitNumber), CHBString(s_close)),
                                                   turnToLength, turnToPosition, currentLength);
                    } else {
                        result = concat(concat(CHBString(s_open), exitNumber), CHBString(s_close));
                        i = blockAmount;
                    }
                    trace.info(s_partExitNumber, result.c_str());
                }
                break;
            case CGStreetBlock::TURN_TO_SIGN:
                if (turnToSignText.length()) {
                    const int isShown = blocks[i].isClear(CGStreetBlock::ONLY_WITHOUT_DIRECTION) | !hasDirection;
                    if (isShown) {
                        CHBString signText;
                        signText = turnToSignText;
                        if (blocks[i].isSet(CGStreetBlock::APPEND)) {
                            isFull = appendStreetBlock(result, blocks[i], signText, turnToLength, turnToPosition,
                                                       currentLength);
                        } else {
                            result = signText;
                            i = blockAmount;
                        }
                    }
                    trace.info(s_partTurnToSign, result.c_str());
                }
                break;
            }
            if (trace.isEnabled(TRACE_INFO))
                trace.info(s_partType, blocks[i].m_type, result.c_str());
        }
        trace.info(s_streetText, result.c_str());
    }
}
