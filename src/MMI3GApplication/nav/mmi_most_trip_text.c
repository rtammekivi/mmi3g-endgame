/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 strncpy=0x0804b1ac memset=0x0804b7cc strcpy=0x08048cd0 strlen=0x0804cc08 .rodata=0x09a23428 */
#include "mmiMostTrip.h"

enum { TEXT_FOUND = 2, SOURCE_NAME = 2, LOADED_EVENT = 15 };

extern const char s_cityJunction[] __asm__("s_09a23284");
extern const char s_updateError[] __asm__("s_09a23418");
extern const char s_number[] __asm__("s_09a2343c");
extern const char s_anyJunction[] __asm__("s_09a23440");

unsigned strlen(const char *text);
char *strcpy(char *target, const char *source);
char *formatNumber(int number, char *text) __asm__("FUN_08f0b458");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
char *strncpy(char *target, const char *source, unsigned size);

int mostOnTextLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_0939ed60");

static inline const char *readTripText(const SMostTripText *text)
{
    return text->m_kind == TEXT_FOUND ? text->m_text : 0;
}

static inline int readTripValue(const SMostTripText *text)
{
    return text->m_kind == TEXT_FOUND ? text->m_value : -1;
}

static inline int addName(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    mostAddEntry(&context->m_destination, trip->m_name, 0, trip->m_kind);
    if (mostAddSegment(owner, event)) {
        navTrace(&mostError, s_line, 873, s_noTarget);
        return -3;
    }
    return 0;
}

static inline int addText(SMostOwner *owner, SMostEvent *event)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(event->m_24, sizeof(SMostNewTrip));
    const SMostLocationEntry *addition = 0;
    const char *city = 0;
    const char *street = 0;
    const char *country = 0;
    const char *houseNumber = 0;
    const char *junction = 0;
    char number[20] = "";
    char language[4] = {0};
    char text[128];
    if (trip->m_hasPosition) {
        short chunk;
        SMostChunks chunks;
        STmcPosition position = tmcNoPosition;
        char code[4];
        int i;
        mostClearDestination(&context->m_destination);
        getDestination(&position, 0, &chunk, &chunks, 0);
        if (chunk == OFF_MAP) {
            navTrace(&mostError, s_line, 965, s_offMap);
            return -2;
        }
        if (chunks.m_amount > AREA_AMOUNT) {
            navTrace(&mostNotice, s_file, 969, chunks.m_amount);
            chunks.m_amount = AREA_AMOUNT;
        }
        if (openShortNames(context->m_2988, chunks.m_chunks, chunks.m_amount)) {
            navTrace(&mostError, s_line, 972, s_initNames);
            return -3;
        }
        for (i = 0; i < chunks.m_amount; i++)
            ((int *)context->m_destination.m_56)[i] = xacNameId(0x80000000, (short)chunks.m_chunks[i], ANY_NAME);
        context->m_destination.m_54 = i;
        const SMostTripText *source = &trip->m_text;
        if (source->m_kind == TEXT_FOUND) {
            switch ((unsigned short)source->m_type) {
            case 2:
                city = readTripText(&trip->m_text);
                break;
            case 16:
                country = readTripText(&trip->m_text);
                break;
            case 3:
                street = readTripText(&trip->m_text);
                context->m_destination.m_120 = readTripValue(&trip->m_text);
                break;
            case 5:
                street = readTripText(&trip->m_text);
                houseNumber = number;
                if (readTripValue(&trip->m_text) > 0)
                    formatText(number, sizeof(number), s_number, readTripValue(&trip->m_text));
                else
                    number[0] = 0;
                break;
            case 4:
                street = readTripText(&trip->m_text);
                strncpy(language, formatNumber(readTripValue(&trip->m_text), code), 3);
                junction = readTripValue(&trip->m_text) == 0 ? s_cityJunction : s_anyJunction;
                break;
            }
        }
    }
    if (trip->m_text.m_kind != TEXT_FOUND) {
        if (!street && !country)
            street = mostFindEntry(&context->m_location, 3, 0, &addition);
        if (!country && !street)
            country = mostFindEntry(&context->m_location, 16, 0, 0);
    }
    if (street) {
        mostAddEntry(&context->m_destination, street, 0, 3);
        if (addition)
            mostAddEntry(&context->m_destination, addition->m_text, 0, 127);
        if (!houseNumber)
            houseNumber = mostFindEntry(&context->m_location, 5, 0, 0);
        if (houseNumber) {
            mostAddEntry(&context->m_destination, houseNumber, 0, 5);
        } else {
            if (!junction)
                junction = mostFindEntry(&context->m_location, 4, 0, 0);
            if (junction) {
                strcpy(text, junction);
                if (text[0] == '*') {
                    strcpy(text, language);
                    text[strlen(language)] = '*';
                    text[strlen(language) + 1] = 0;
                }
                mostAddEntry(&context->m_destination, text, 0, 4);
            }
        }
    } else if (country) {
        mostAddEntry(&context->m_destination, country, 0, 16);
    } else if (city) {
        mostAddEntry(&context->m_destination, city, 0, 2);
    } else if (trip->m_text.m_kind != TEXT_FOUND) {
        country = mostFindEntry(&context->m_location, 2, 0, 0);
        if (country)
            mostAddEntry(&context->m_destination, country, 0, 2);
    }
    if (trip->m_position.m_x || trip->m_position.m_y)
        mostSetPosition(&context->m_destination, &trip->m_position, &trip->m_firstCorner, &trip->m_secondCorner);
    if (mostAddSegment(owner, event)) {
        navTrace(&mostError, s_line, 1094, s_noTarget);
        return -3;
    }
    return 0;
}

int mostOnTextLoaded(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    int result;
    void *data = event->m_24;
    event->m_size = sizeof(SMostNewTrip);
    SMostNewTrip *trip = getEventData(data, sizeof(SMostNewTrip));
    if (answer->m_kind == LOADED_EVENT) {
        switch (mostCheckAnswer(owner, answer)) {
        default:
            return -4;
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            return 1;
        }
    } else if (answer->m_value) {
        navTrace(&mostError, s_line, 1111, s_updateError);
        return -3;
    }
    if (trip->m_kind && trip->m_source == SOURCE_NAME)
        result = addName(owner, event);
    else
        result = addText(owner, event);
    showDetail(owner, &detailPage);
    return result;
}
