/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSignPostNode {
    int m_kind;
    SSignPostNode *m_next;
    char m_text[4];
};

struct SSignPostNumber {
    int m_kind;
    SSignPostNumber *m_next;
    int m_value;
};

struct SSignPostEntry {
    short m_x;
    short m_y;
    short m_count;
    void *m_fields;
    SSignPostEntry *m_next;
};

struct SSignPostCoord {
    int m_x;
    int m_y;
};

struct SSignPost {
    int m_0;
    int m_numCoords;
    SSignPostCoord *m_coords;
    int m_numEntries;
    SSignPostEntry *m_entries;
};

struct CSignPostPool {
    char m_bytes[32768];
    char *m_next;
};
struct CRGSignPostParser {
    int m_state;
    int m_4;
    int m_8;
    SSignPost *m_signPost;
    char m_10[100];
    SSignPostEntry *m_entry;
    SSignPostNode *m_field;
    int m_version;
    int m_size;
    int m_84;
    int m_88;
    CSignPostPool m_pool;
};


void initSignPost(SSignPost *post) __asm__("FUN_0828c454");
void parseFailed(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3b44");
const char *parseHeader(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3b70");
const char *parseCoord(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3eb0");
const char *parsePosition(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3dd8");
const char *parseNumberField(CRGSignPostParser *self, const char *text, int kind) __asm__("FUN_082c3c2c");
const char *parseTextField(CRGSignPostParser *self, const char *text, int kind) __asm__("FUN_082c3cd4");

int parseSignPost(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3f98");

int parseSignPost(CRGSignPostParser *self, const char *text)
{
    if (*text == '#')
        text = parseHeader(self, text + 1);
    while (*text) {
        switch (self->m_state) {
        case 0: {
            self->m_8++;
            if ((unsigned int)self->m_8 > 5)
                return 0;
            SSignPost *post = (SSignPost *)self->m_10 + (self->m_8 - 1);
            if (post)
                initSignPost(post);
            self->m_signPost = post;
            switch (*text) {
            case '+':
                text++;
                post->m_0 = 1;
                break;
            case '-':
                text++;
                post->m_0 = 0;
                break;
            default:
                parseFailed(self, text);
                return 0;
            }
            self->m_state = 1;
            break;
        }
        case 1:
            if (*text != '@')
                self->m_state = 2;
            else
                text = parseCoord(self, text + 1);
            break;
        case 2:
            text = parsePosition(self, text);
            self->m_state = 3;
            break;
        case 3:
            if ((unsigned char)(*text - '0') <= 9) {
                self->m_state = 2;
                break;
            }
            switch (*text) {
            case 'i':
                text = parseNumberField(self, text + 1, 0);
                break;
            case 'e':
                text = parseTextField(self, text + 1, 1);
                break;
            case 'E':
                text = parseTextField(self, text + 1, 2);
                break;
            case 'd':
                text = parseTextField(self, text + 1, 3);
                break;
            case 's':
                text = parseTextField(self, text + 1, 4);
                break;
            case 'o':
                text = parseTextField(self, text + 1, 5);
                break;
            case 'r':
                text = parseTextField(self, text + 1, 6);
                break;
            case 'R':
                text = parseTextField(self, text + 1, 7);
                break;
            case 'c':
                text = parseTextField(self, text + 1, 8);
                break;
            case 't':
                text = parseTextField(self, text + 1, 9);
                break;
            case 'v':
                text = parseNumberField(self, text + 1, 10);
                break;
            case 'a':
                text = parseNumberField(self, text + 1, 11);
                break;
            case 'l':
                text = parseNumberField(self, text + 1, 13);
                break;
            case 'L':
                text = parseTextField(self, text + 1, 14);
                break;
            case 'p':
                text = parseTextField(self, text + 1, 12);
                break;
            default:
                self->m_state = 0;
                break;
            }
            break;
        }
        if (!text)
            return 0;
    }
    return 1;
}
