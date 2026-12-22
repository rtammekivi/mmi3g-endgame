/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN10CGManeuverC1Ev=0x08d572c4 _ZN10CGTileDataC1EPKvi=0x08d2f8f0 _ZN17CGManeuverElementC1Eihh=0x0833f9b8 _ZN17CGManeuverElementD1Ev=0x0833fa22 strstr=0x0804ae2c strlen=0x0804cc08 sscanf=0x0804b4d8 strchr=0x0804ce00 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
typedef __SIZE_TYPE__ size_t;
extern "C" {
char *strstr(const char *text, const char *pattern);
char *strchr(const char *text, int character);
size_t strlen(const char *text);
int sscanf(const char *text, const char *format, ...);
}
void *operator new[](size_t size) throw();

extern const char s_tileData[] __asm__("s_0983a528");
extern const char s_number[] __asm__("s_0983a530");
extern const char s_maneuver[] __asm__("s_0983a534");
extern const char s_symbol[] __asm__("s_0983a540");
extern const char s_symbolHeader[] __asm__("s_0983a544");
extern const char s_symbolElement[] __asm__("s_0983a54c");

struct CGManeuverPosition {
    int m_x;
    int m_y;
};

struct CGManeuver {
    CGManeuver();

    unsigned short m_id;
    CGManeuverPosition m_positions[4];
    unsigned short m_24;
    int m_distanceToNext;
    unsigned short m_2c;
    union {
        int m_flags;
        unsigned m_kind : 3;
    };
    int m_34;
    unsigned char m_state;
};

class CGTileData {
public:
    CGTileData(const void *data, int size);

private:
    int m_0[3];
};

struct CGManeuverTile {
    int load(const CGTileData &data, const CGManeuver &maneuver, int combination, int unused) __asm__("FUN_08d59a00");

    int m_0[2];
    int m_id;
};

class CGManeuverElement {
public:
    CGManeuverElement(int type, unsigned char direction, unsigned char angle);
    ~CGManeuverElement();

private:
    int m_type;
    unsigned char m_direction;
    unsigned char m_angle;
};

class CGManeuverDescriptor {
public:
    void clear() __asm__("FUN_083401b4");
    int append(const CGManeuverElement &element) __asm__("FUN_083403f0");
};

class CHBByteArray {
public:
    virtual ~CHBByteArray();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual int assign(const unsigned char *data, int size);
};

struct CGManeuverTileMessage {
    CHBByteArray &data() { return m_data; }

    int m_id;
    CHBByteArray m_data;
};

class CGIZTextBuffer {
public:
    const char *skipLine(const char *position) const __asm__("FUN_08d573dc");
    int read(CGManeuverTile *tile, CGManeuver *maneuvers, CGManeuverTileMessage *message, CGManeuverDescriptor *descriptor,
             int *distance, int unused) const __asm__("FUN_08d57424");

private:
    enum { MaximumManeuvers = 10 };

    char *m_text;
    int m_id;
};

int CGIZTextBuffer::read(CGManeuverTile *tile, CGManeuver *maneuvers, CGManeuverTileMessage *message,
                         CGManeuverDescriptor *descriptor, int *distance, int unused) const
{
    int result = 0;
    if (m_text) {
        CGManeuver ownManeuvers[MaximumManeuvers];
        if (!maneuvers)
            maneuvers = ownManeuvers;
        unsigned char *data = 0;
        int size = 0;
        const char *position = strstr(m_text, s_tileData);
        if (position) {
            sscanf(position + strlen(s_tileData), s_number, &size);
            if (size) {
                data = new unsigned char[size];
                if (data) {
                    position = skipLine(position);
                    for (int i = 0; position && i < size; i++) {
                        int value;
                        sscanf(position, s_number, &value);
                        data[i] = value;
                        const char *next = strchr(position, ',');
                        if (next)
                            position = next + 1;
                    }
                }
            }
        }
        position = strstr(m_text, s_maneuver);
        unsigned char count = 0;
        if (position) {
            int value;
            sscanf(position + strlen(s_maneuver), s_number, &value);
            count = value;
            position = skipLine(position);
            for (unsigned char i = 0; i < count; i++) {
                sscanf(position, s_number, &value);
                CGManeuver &maneuver = maneuvers[i];
                maneuver.m_id = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[0].m_x = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[0].m_y = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[1].m_x = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[1].m_y = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[2].m_x = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[2].m_y = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[3].m_x = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_positions[3].m_y = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_24 = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_distanceToNext = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_2c = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_flags = value;
                position = skipLine(position);
                sscanf(position, s_number, &value);
                maneuver.m_kind = value;
                position = skipLine(position);
            }
        }
        if (descriptor) {
            descriptor->clear();
            position = strstr(m_text, s_symbol);
            int amount = 0;
            if (position) {
                int value = 0;
                sscanf(position + strlen(s_symbol), s_symbolHeader, &amount, &value);
                if (distance)
                    *distance = value;
                position = skipLine(position);
                while (position && --amount >= 0) {
                    int type = 0;
                    int angle = 0;
                    int direction = 0;
                    sscanf(position, s_symbolElement, &type, &direction, &angle);
                    descriptor->append(CGManeuverElement(type, direction, angle));
                    position = skipLine(position);
                }
            }
        }
        const int isComplete = data && count;
        if (isComplete) {
            CGTileData stream(data, size);
            if (message)
                message->data().assign(data, size);
            tile->load(stream, *maneuvers, count, unused);
            tile->m_id = m_id;
            result = count;
        }
        delete[] data;
    }
    return result;
}
