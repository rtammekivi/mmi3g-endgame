/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 */

extern "C" void *memset(void *to, int value, unsigned int size);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" int memcmp(const void *a, const void *b, unsigned int size);
extern "C" unsigned int strlen(const char *text);

struct SAdviceDistance {
    int m_distance;
    int m_hasExit;
    int m_exit;
};

struct SStreetText {
    int m_code;
    char m_name[256];
};

struct SAdviceStreet {
    int m_way;
    SStreetText m_text;
};

struct SSign {
    char m_color;
    char m_shield;
    char m_unused[6];
    char m_text[224];
};

struct SSignpost {
    int m_country;
    char m_exit[226];
    short m_count;
    SSign m_signs[4];
};

struct SRouteAdvice {
    int m_values[68];
    SAdviceDistance m_distance;
    SAdviceStreet m_streets[2];
    SSignpost m_signpost;
};

struct SMostConnection {
    char m_values[20];
    int m_isOpen;
};

struct SSignMessage {
    int m_index;
    int m_kind;
    unsigned int m_country;
    int m_code;
    char m_text[256];
};

struct SMostMessage {
    int m_0;
    int m_property;
    int m_8;
    union {
        SAdviceDistance m_distance;
        SStreetText m_street;
        SSignMessage m_sign;
        char m_data[2052];
    };
};

struct SDebprot;

extern SRouteAdvice adviceRoute __asm__("d_09c9aec4");
extern unsigned int adviceChanges __asm__("d_09a32d30");
extern unsigned int lastAdviceChanges __asm__("d_09a32d3c");
extern char adviceLock[] __asm__("d_09c9b680");
extern SDebprot traceMost __asm__("d_09a32f08");

int lock(char *lock, int time) __asm__("FUN_08e88eec");
int unlock(char *lock) __asm__("FUN_08e88ea8");
SMostConnection *maneuverConnection() __asm__("FUN_081fcbc8");
SMostConnection *mostConnection() __asm__("FUN_081fcbac");
int sendMost(SMostConnection *connection, const SMostMessage *message, int size, int flags) __asm__("FUN_08ea1938");
int sendNextManeuver(SMostConnection *connection, const SRouteAdvice *advice) __asm__("FUN_08287c24");
void trace(SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");
int isTraced(SDebprot *config) __asm__("FUN_08e8319c");
const char *countryText(int country) __asm__("FUN_0827cda4");
int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");
int formatText(char *to, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");
void sendRouteAdvice() __asm__("FUN_08287d24");

extern const char s_distance[] __asm__("s_0945b8d8");
extern const char s_street[] __asm__("s_0945b8e4");
extern const char s_streetShort[] __asm__("s_0945b8ec");
extern const char s_next[] __asm__("s_0945b8f8");
extern const char s_nextShort[] __asm__("s_0945b900");
extern const char s_text[] __asm__("s_0945b910");
extern const char s_exit[] __asm__("s_0945b914");
extern const char s_part[] __asm__("s_0945b930");
extern const char s_sign[] __asm__("s_0945b94c");

static inline int isChanged(unsigned int changes, int bit)
{
    return changes >> bit & 1;
}

static inline int sendSignpost(SMostConnection *connection, const SRouteAdvice *advice)
{
    SMostMessage message;
    char name[256];
    int i;
    int result = 0;
    int failed;
    const char *country = countryText(advice->m_signpost.m_country);
    message.m_property = 0x109;
    message.m_0 = 0;
    message.m_8 = 0;
    memcpy(name, advice->m_streets[0].m_text.m_name, 256);
    int count = advice->m_signpost.m_count;
    if (strlen(advice->m_signpost.m_exit))
        count++;
    if (advice->m_streets[0].m_text.m_code && name[0]) {
        count++;
        if (strlen(advice->m_signpost.m_exit)) {
            i = strlen(name);
            if ((unsigned int)i > 256)
                i = 256;
            int isInside = 0;
            while (--i >= 0) {
                if (name[i] == ')') {
                    isInside = 1;
                } else if (isInside && name[i] == '(') {
                    if (!memcmp(&name[i + 1], advice->m_signpost.m_exit, strlen(advice->m_signpost.m_exit)))
                        name[i] = 0;
                    break;
                }
            }
        }
        for (i = 0; i < 256; i++) {
            if (!name[i])
                break;
            count += name[i] == '/';
        }
    }
    SSignMessage *sign = &message.m_sign;
    memset(sign, 0, sizeof(message.m_sign));
    if (count <= 0) {
        sign->m_index = -1;
        return sendMost(connection, &message, sizeof(message), 0);
    }
    failed = 0;
    sign->m_country = 0;
    while (country && *country) {
        sign->m_country <<= 8;
        sign->m_country |= (unsigned char)*country++;
    }
    if (strlen(advice->m_signpost.m_exit)) {
        sign->m_index = --count;
        sign->m_kind = 3;
        sign->m_code = 0;
        formatText(sign->m_text, 256, s_text, advice->m_signpost.m_exit);
        trace(&traceMost, s_exit, sign->m_text, sign->m_code, sign->m_country);
        result = sendMost(connection, &message, sizeof(message), 0);
        if (result < 0)
            failed = 1;
    }
    if (!failed && advice->m_streets[0].m_text.m_code && name[0]) {
        int start = 0;
        sign->m_kind = 4;
        sign->m_code = advice->m_signpost.m_signs[0].m_color & 7;
        if (advice->m_signpost.m_signs[0].m_color < 0)
            sign->m_code |= 0x8000;
        sign->m_code |= (unsigned char)advice->m_signpost.m_signs[0].m_shield << 6;
        for (i = 0; i < 256; i++) {
            if (((name[i] == '/') | (name[i] == 0)) != 0) {
                sign->m_index = --count;
                copyText(sign->m_text, &name[start], i - start + 1);
                sign->m_text[i - start + 2] = 0;
                trace(&traceMost, s_part, sign->m_text, sign->m_code, sign->m_country);
                result = sendMost(connection, &message, sizeof(message), 0);
                if (result < 0)
                    failed++;
                start = i + 1;
                sign->m_code = advice->m_signpost.m_signs[0].m_color & 7;
                if (advice->m_signpost.m_signs[0].m_color < 0)
                    sign->m_code |= 0x8000;
                if (advice->m_signpost.m_signs[0].m_shield != 0 && advice->m_signpost.m_signs[0].m_shield != 1)
                    sign->m_code |= 0x40;
            }
            if (!name[i])
                break;
        }
    }
    for (i = 0; !failed && i < advice->m_signpost.m_count; i++) {
        const SSign *post = &advice->m_signpost.m_signs[i];
        sign->m_index = --count;
        sign->m_kind = 2;
        sign->m_code = post->m_color & 7;
        if (post->m_color < 0)
            sign->m_code |= 0x8000;
        sign->m_code |= (unsigned char)post->m_shield << 6;
        copyText(sign->m_text, post->m_text, 256);
        trace(&traceMost, s_sign, sign->m_text, sign->m_code, sign->m_country);
        result = sendMost(connection, &message, sizeof(message), 0);
        if (result < 0)
            failed = 1;
    }
    if (count)
        failed++;
    if (failed) {
        sign->m_index = -1;
        sendMost(connection, &message, sizeof(message), 0);
        result = -1;
    }
    return result;
}

static inline int sendDistance(SMostConnection *connection, const SRouteAdvice *advice)
{
    SMostMessage message;
    message.m_property = 0xd9;
    message.m_0 = 0;
    message.m_8 = 0;
    message.m_distance = advice->m_distance;
    trace(&traceMost, s_distance, advice->m_distance.m_distance,
          advice->m_distance.m_hasExit ? advice->m_distance.m_exit : -1);
    return sendMost(connection, &message, 280, 0);
}

static inline int sendStreet(SMostConnection *connection, const SRouteAdvice *advice)
{
    SMostMessage message;
    message.m_property = 0xdc;
    message.m_0 = 0;
    message.m_8 = 0;
    memcpy(&message.m_street, &advice->m_streets[0].m_text, sizeof(SStreetText));
    if (isTraced(&traceMost))
        trace(&traceMost, s_street, message.m_street.m_name);
    else
        trace(&traceMost, s_streetShort);
    return sendMost(connection, &message, sizeof(message), 0);
}

static inline int sendNextStreet(SMostConnection *connection, const SRouteAdvice *advice)
{
    SMostMessage message;
    message.m_property = 0xdd;
    message.m_0 = 0;
    message.m_8 = 0;
    memcpy(&message.m_street, &advice->m_streets[1].m_text, sizeof(SStreetText));
    if (isTraced(&traceMost))
        trace(&traceMost, s_next, advice->m_streets[1].m_text.m_name);
    else
        trace(&traceMost, s_nextShort);
    return sendMost(connection, &message, sizeof(message), 0);
}

void sendRouteAdvice()
{
    unsigned int *changed = &adviceChanges;
    if ((int)*changed < 0)
        return;
    unsigned int *pending = &adviceChanges;
    const SRouteAdvice *advice = &adviceRoute;
    SMostConnection *maneuvers = maneuverConnection();
    SMostConnection *connection = mostConnection();
    lock(adviceLock, -1);
    unsigned int changes = *changed;
    if (maneuvers && maneuvers->m_isOpen) {
        if (isChanged(changes, 4)) {
            if (sendNextManeuver(maneuvers, advice) >= 0)
                changes &= ~0x10;
        }
        if (isChanged(changes, 5)) {
            if (sendDistance(maneuvers, advice) >= 0)
                changes &= ~0x20;
        }
    }
    if (connection && connection->m_isOpen) {
        if (isChanged(changes, 6)) {
            if (sendStreet(connection, advice) >= 0)
                changes &= ~0x40;
        }
        if (isChanged(changes, 3)) {
            if (sendNextStreet(connection, advice) >= 0)
                changes &= ~8;
        }
        if (isChanged(changes, 2)) {
            if (sendSignpost(connection, advice) >= 0)
                changes &= ~4;
        }
    }
    lastAdviceChanges = *pending;
    *pending = changes & 0x7c;
    unlock(adviceLock);
}
