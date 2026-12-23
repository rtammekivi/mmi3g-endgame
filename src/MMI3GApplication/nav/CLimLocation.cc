/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/navcore/names */
/* asmtree-syms: _ZN12CLimLocationC1Ev=0x08f09bd8 _ZN8CLimTextC1Ev=0x08e7cad4 _ZN13CLimRectangleC1Ev=0x08f09b6c _ZN12CLimPositionC1Ev=0x0820ec38 _ZN12CRequestTextC1Ev=0x0821116c _ZN14CRequestNumberC1Ev=0x08e9f870 _ZN12CRequestAreaC1Ev=0x08f0b484 memcpy=0x08049910 strchr=0x0804ce00 */
#include "CLimLocation.h"
#include "navNote.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strchr(const char *text, int character);
}

class CRequestText {
public:
    CRequestText();
    const char *getText() const __asm__("FUN_08e9d294");
    const CLimText *getContent() const __asm__("FUN_0820ed3a");

private:
    int m_0[66];
};

class CRequestNumber {
public:
    CRequestNumber();
    const int *getNumber() const __asm__("FUN_08e9eab8");

private:
    int m_number;
};

class CRequestArea {
public:
    CRequestArea();
    const CLimRectangle *getArea() const __asm__("FUN_08e9edf8");

private:
    CLimRectangle m_area;
};

class CRequestItem {
public:
    int getKind(int *kind) const __asm__("FUN_08e9f1c4");
    int read(CRequestText *text) const __asm__("FUN_08e9fd60");
    int read(CRequestNumber *number) const __asm__("FUN_08e9ff34");
    int read(CLimPosition *position) const __asm__("FUN_08ea0100");
    int read(CRequestArea *area) const __asm__("FUN_08ea0220");
};

void initNote(SNavNote *note) __asm__("FUN_08edda90");
int decodeNote(SNavNote *note, const char *data) __asm__("FUN_08ede024");
int initScale(SNavPoint *point) __asm__("FUN_0827c314");
union SNumberText {
    int m_value;
    char m_text[4];
};

const char *formatNumber(int number, char *text) __asm__("FUN_08f0b458");

extern const char s_noText[] __asm__("s_0991e528");

inline const char *getNoteText(const SNavNote &note) { return note.m_kind == NOTE_POINT ? note.m_text : 0; }
inline int getNoteNumber(const SNavNote &note) { return note.m_kind == NOTE_POINT ? note.m_values[0] : -1; }

CLimLocation::CLimLocation() : m_house(0), m_kind(Unknown), m_pointAmount(0), m_poiType(0)
{
}

int CLimLocation::hasStreet() const
{
    return m_street[0] != 0;
}

const char *formatNumber(int number, char *text)
{
    text[3] = 0;
    text[2] = number >> 16;
    text[1] = number >> 8;
    text[0] = number;
    return text;
}

void CLimLocation::read(const CRequestItem *item)
{
    int kind = 0;
    if (!item->getKind(&kind))
        return;
    switch (kind) {
    case 2: {
        CRequestText text;
        if (item->read(&text))
            m_city.set(text.getContent());
        else
            m_city.set(s_noText);
        break;
    }
    case 3: {
        CRequestText text;
        if (item->read(&text)) {
            m_street.set(text.getContent());
            const char *separator = strchr(m_street, ',');
            if (separator)
                m_street.cut(separator - m_street);
            if (m_kind < Street)
                m_kind = Street;
        } else {
            m_street.set(s_noText);
        }
        break;
    }
    case 4: {
        CRequestText text;
        if (item->read(&text))
            m_name.set(text.getContent());
        else
            m_name.set(s_noText);
        m_kind = District;
        break;
    }
    case 5: {
        CRequestNumber number;
        if (item->read(&number))
            m_house = *number.getNumber();
        else
            m_house = 0;
        break;
    }
    case 16: {
        CRequestText text;
        if (item->read(&text))
            m_name.set(text.getContent());
        else
            m_name.set(s_noText);
        m_kind = Place;
        break;
    }
    case 121: {
        CRequestText text;
        if (item->read(&text) && m_pointAmount < MaximumPoints) {
            SNavNote note;
            initNote(&note);
            decodeNote(&note, text.getText());
            readNotePoint(&note, (SKdvPoint *)&m_points[m_pointAmount]);
            if (m_points[m_pointAmount].m_x || m_points[m_pointAmount].m_y)
                m_pointAmount++;
            switch ((unsigned short)note.m_number) {
            case 3:
                m_kind = Street;
                m_street.set(getNoteText(note));
                break;
            case 5:
                m_kind = House;
                m_street.set(getNoteText(note));
                m_house = getNoteNumber(note);
                break;
            case 4: {
                m_kind = District;
                m_street.set(getNoteText(note));
                SNumberText number;
                m_name.set(formatNumber(getNoteNumber(note), number.m_text));
                break;
            }
            case 2:
                m_kind = Place;
                m_name.set(getNoteText(note));
                break;
            case 16:
                m_kind = Place;
                m_name.set(getNoteText(note));
                break;
            default:
                m_kind = Unknown;
                break;
            }
        }
        break;
    }
    case 124: {
        CLimPosition position;
        if (item->read(&position) && m_pointAmount < MaximumPoints) {
            m_points[m_pointAmount].m_x = position.point()->m_x;
            m_points[m_pointAmount].m_y = position.point()->m_y;
            initScale(&m_points[m_pointAmount]);
            if (m_points[m_pointAmount].m_x || m_points[m_pointAmount].m_y) {
                m_pointAmount++;
                if (m_kind < Position)
                    m_kind = Position;
            }
        }
        break;
    }
    case 0x181: {
        CRequestArea area;
        if (item->read(&area))
            memcpy(&m_area, area.getArea(), sizeof m_area);
        break;
    }
    case 0x104: {
        CRequestText text;
        if (item->read(&text))
            m_name.set(text.getContent());
        else
            m_name.set(s_noText);
        m_kind = Destination;
        break;
    }
    case 0x180:
        break;
    default:
        if (((kind < 16 || kind > 97) && (kind <= 0x500 || kind > 0xfff)) != 0)
            break;
    case 0x500: {
        m_poiType = kind;
        CRequestText text;
        if (item->read(&text))
            m_name.set(text.getContent());
        else
            m_name.set(s_noText);
        m_kind = Poi;
        break;
    }
    }
}
