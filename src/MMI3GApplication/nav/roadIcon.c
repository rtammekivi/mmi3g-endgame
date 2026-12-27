/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-cse-skip-blocks */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strncmp=0x0804b0cc */
extern void *memcpy(void *to, const void *from, unsigned int size);
extern unsigned int strlen(const char *text);
extern int strncmp(const char *a, const char *b, unsigned int size);
extern const short *_Ctype __asm__("d_09a610f0");

#define isAlnum(c) (_Ctype[(int)(c)] & 0x232)
#define isAlpha(c) (_Ctype[(int)(c)] & 0x212)
#define isDigit(c) (_Ctype[(int)(c)] & 0x20)

struct SRoad {
    int m_number;
    short m_kind;
    char m_6;
    char m_name[224];
    char m_231[6];
    signed char m_prefixEnd;
    signed char m_numberStart;
    signed char m_numberSize;
    char m_240;
    signed char m_end;
    char m_242[2];
};

struct SSignPostText;

extern int s_trace[] __asm__("d_09cb7b44");
extern const char s_and[] __asm__("s_0945ba40");
extern const char s_postTrace[] __asm__("s_0945ba44");
extern const char s_numberTrace[] __asm__("s_0945ba54");
extern const char s_plateTrace[] __asm__("s_0945ba64");
extern const char s_prefixTrace[] __asm__("s_0945ba78");
extern const char s_directionTrace[] __asm__("s_0945ba88");

int addText(struct SSignPostText *text, int id, const char *value) __asm__("FUN_08e9e688");
void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int addRoadIcon(int *speed, const char *name, const struct SRoad *entry, struct SSignPostText *text)
    __asm__("FUN_0828a114");

#define FLAGS(road) (*(const unsigned int *)&(road).m_kind)

static inline int isSet(unsigned int flags, unsigned int flag)
{
    return flags & flag;
}

int addRoadIcon(int *speed, const char *name, const struct SRoad *entry, struct SSignPostText *text)
{
    int count = 0;
    struct SRoad road;
    char direction[2];
    memcpy(&road, entry, sizeof(road));
    if (road.m_kind) {
        unsigned int length = strlen(road.m_name);
        signed char *last = &road.m_end;
        int end = *last;
        if (length != end && (length - end <= 2 && end >= 0) && end <= 222 && isAlpha(road.m_name[end])) {
            if (road.m_numberSize)
                road.m_numberSize += length - road.m_end;
            *last = length;
        } else if (length - end > 1 && end <= 221
                   && ((road.m_name[end] == '&' && isDigit(road.m_name[end + 1]))
                       || (length - end > 3 && end <= 219 && strncmp(&road.m_name[end], s_and, 3) == 0
                           && isDigit(road.m_name[end + 3])))) {
            const char *next = &road.m_name[end];
            road.m_name[223] = 0;
            while (*next == ' ')
                next++;
            if (*next == '&') {
                if (*(const unsigned char *)next) {
                    while (isAlnum(*next)) {
                        next++;
                        if (!*next)
                            break;
                    }
                }
                road.m_numberSize += next - road.m_name - end;
                while (*next && !isAlnum(*next))
                    next++;
                road.m_end = next - road.m_name;
            }
        }
        end = road.m_end;
        while (end >= 0 && road.m_name[end] && !isAlnum(road.m_name[end]))
            end++;
        if (end > 0 && road.m_name[end]) {
            addText(text, 6, &road.m_name[end]);
            rgTrace(s_trace, s_postTrace, name, &road.m_name[end]);
        }
        end = road.m_end;
        if (end > 0)
            road.m_name[end] = 0;
        if (road.m_numberSize)
            road.m_name[road.m_numberStart + road.m_numberSize] = 0;
        end = road.m_numberStart;
        addText(text, 4, &road.m_name[end]);
        rgTrace(s_trace, s_numberTrace, name, &road.m_name[end]);
        end = road.m_prefixEnd;
        if (isSet(FLAGS(road), 0x200000)) {
            road.m_name[end] = 0;
            if (end > 0) {
                addText(text, 8, road.m_name);
                rgTrace(s_trace, s_plateTrace, name, road.m_name);
            }
        }
        end = road.m_prefixEnd;
        if (end > 0) {
            if (!isAlnum(road.m_name[end - 1]))
                end--;
            if (end > 0) {
                road.m_name[end] = 0;
                addText(text, 7, road.m_name);
                rgTrace(s_trace, s_prefixTrace, name, road.m_name);
                count = 1;
            }
        }
        if (FLAGS(road) & 0x70000) {
            switch (FLAGS(road) >> 16 & 7) {
            case 0:
                break;
            case 1:
                direction[0] = 'E';
                break;
            case 2:
                direction[0] = 'N';
                break;
            case 3:
                direction[0] = 'W';
                break;
            case 4:
                direction[0] = 'S';
                break;
            default:
                direction[0] = ' ';
                break;
            }
            direction[1] = 0;
            addText(text, 5, direction);
            count++;
            rgTrace(s_trace, s_directionTrace, name, direction);
        }
    }
    return count;
}
