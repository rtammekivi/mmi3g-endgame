/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
#pragma interface

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern char tmcTrace[] __asm__("d_09cb7b44");
extern const char sEventName[] __asm__("s_0945ba98");
extern const char sNearbyName[] __asm__("s_0945ba18");
extern const char sMessageId[] __asm__("s_0945bb40");
extern const char sEmptied[] __asm__("s_0945bb4c");

enum {
    TTI_SHOW_POSITION = 1,
    TTI_SHOW_PHONEMES = 2,
    TTI_SHOW_TEXT = 4,
    TTI_SHOW_EXIT_NAME = 8,
    TTI_SHOW_NEARBY_NAMES = 16
};

enum { TTI_EXIT_NAME = 2, TTI_NEARBY_NAME = 3, TTI_TEXT = 0x3000, TTI_PHONEMES = 0x3001 };

struct STtiNearbyName {
    int m_kind;
    int m_4;
    char m_name[224];
};

struct STtiPlace {
    int m_position;
    char m_exitName[226];
    short m_nearbyCount;
    STtiNearbyName m_nearby[1];
};

class CTtiItemList {
public:
    void clear() __asm__("FUN_08e9e37c");
    int append(int kind, const char *text) __asm__("FUN_08e9e688");
};

class CTtiOptions {
public:
    int isSet(unsigned option) const __asm__("FUN_0828a4a0");

private:
    unsigned m_options;
};

class CTtiForm {
public:
    void clear() __asm__("FUN_0828af2c");

private:
    int m_0[14];
};

struct SGuidanceOptions {
    int m_0[4];
    int m_mode;
};

extern SGuidanceOptions guidanceOptions __asm__("d_098749e8");

class CTtiFormatter {
public:
    int appendNames(const STtiPlace *place, CTtiItemList *items) __asm__("FUN_0828a4b8");
    int appendText(int textId, int kind, CTtiItemList *items) __asm__("FUN_0828a7b4");
    void appendDistance(int text, int nearbyCount, CTtiItemList *items) __asm__("FUN_08289e3c");
    void appendPosition(int position, CTtiItemList *items) __asm__("FUN_08289cdc");
    void format(int position, int phonemes, int text, CTtiItemList *items) __asm__("FUN_0828acf4");
    void format(int messageId, int phonemes, int text, const STtiPlace *place,
                CTtiItemList *items) __asm__("FUN_0828adc4");

private:
    char m_name[44];
    CTtiOptions m_options;
    char m_text[224];
    CTtiForm m_form;
};

int CTtiFormatter::appendNames(const STtiPlace *place, CTtiItemList *items)
{
    int count = 0;
    if (place) {
        if (m_options.isSet(TTI_SHOW_EXIT_NAME) && place->m_exitName[0]) {
            count = 1;
            items->append(TTI_EXIT_NAME, place->m_exitName);
            rgTrace(tmcTrace, sEventName, m_name, place->m_exitName);
        }
        if (m_options.isSet(TTI_SHOW_NEARBY_NAMES)) {
            for (int i = 0; i < place->m_nearbyCount; i++) {
                items->append(TTI_NEARBY_NAME, place->m_nearby[i].m_name);
                count++;
                rgTrace(tmcTrace, sNearbyName, m_name, place->m_nearby[i].m_name);
            }
        }
    }
    return count;
}

void CTtiFormatter::format(int position, int phonemes, int text, CTtiItemList *items)
{
    items->clear();
    m_text[0] = 0;
    m_form.clear();
    if (m_options.isSet(TTI_SHOW_POSITION))
        appendPosition(position, items);
    if (m_options.isSet(TTI_SHOW_PHONEMES) && phonemes)
        appendText(phonemes, TTI_PHONEMES, items);
    if (m_options.isSet(TTI_SHOW_TEXT) && text)
        appendText(text, TTI_TEXT, items);
}

void CTtiFormatter::format(int messageId, int phonemes, int text, const STtiPlace *place, CTtiItemList *items)
{
    int count = 0;
    items->clear();
    m_text[0] = 0;
    m_form.clear();
    if (text) {
        if (m_options.isSet(TTI_SHOW_POSITION))
            appendPosition(place ? place->m_position : 0, items);
        rgTrace(tmcTrace, sMessageId, m_name, messageId);
        if (m_options.isSet(TTI_SHOW_PHONEMES) && phonemes)
            appendText(phonemes, TTI_PHONEMES, items);
        if (m_options.isSet(TTI_SHOW_TEXT)) {
            count += appendText(text, TTI_TEXT, items);
            if (guidanceOptions.m_mode == 3)
                appendDistance(count, place->m_nearbyCount, items);
        }
        count += appendNames(place, items);
    } else {
        items->clear();
        rgTrace(tmcTrace, sEmptied, m_name);
    }
}
