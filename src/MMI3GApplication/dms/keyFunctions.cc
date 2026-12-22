/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct sqlite3_context;
struct Mem;

extern "C" const char *sqlite3_value_text(Mem *value) __asm__("FUN_0804945c");
extern "C" long long sqlite3_value_int64(Mem *value) __asm__("FUN_0804afb4");
extern "C" int sqlite3_value_int(Mem *value) __asm__("FUN_08049d54");
extern "C" void sqlite3_result_int64(sqlite3_context *context, long long value) __asm__("FUN_0804a1ec");
extern "C" void sqlite3_result_int(sqlite3_context *context, int value) __asm__("FUN_0804906c");

enum { COUNTER_COUNT = 5, WHITESPACE = 324 };
enum { SUPPRESS_NUMBER = 8, SHOW_NUMBER = 4 };

unsigned hashNumber(const char *number) __asm__("FUN_085caabc");
unsigned hashDialNumber(const char *number) __asm__("FUN_085cac7c");
void numberKey(sqlite3_context *context, int count, Mem **values) __asm__("FUN_085cabf0");
void dialNumberKey(sqlite3_context *context, int count, Mem **values) __asm__("FUN_085cacf8");
void countRows(sqlite3_context *context, int count, Mem **values) __asm__("FUN_085cad4c");

extern const short *characterClasses __asm__("d_09a610f0");
extern long long dialKey __asm__("d_09ce16dc");
extern long long lastKey __asm__("d_09ce16e4");
extern long long lastID __asm__("d_09ce16ec");
extern int counters[COUNTER_COUNT] __asm__("d_09ce16f4");

static inline int isNewID(long long id)
{
    return id != lastID || id == 0;
}

void numberKey(sqlite3_context *context, int count, Mem **values)
{
    if (count > 0) {
        long long id = 0;
        if (count > 1)
            id = sqlite3_value_int64(values[1]);
        if (isNewID(id)) {
            lastID = id;
            lastKey = hashNumber(sqlite3_value_text(values[0]));
        }
    }
    sqlite3_result_int64(context, lastKey);
}

unsigned hashDialNumber(const char *number)
{
    unsigned key = 0;
    unsigned prefix = 0;
    if (number) {
        while (characterClasses[*number] & WHITESPACE)
            number++;
        int star = *number == '*';
        int hash = *number == '#';
        if ((star | hash) && number[1] == '3' && number[2] == '1' && number[3] == '#')
            prefix = star > 0 ? SUPPRESS_NUMBER : SHOW_NUMBER;
        key = hashNumber(number) ^ prefix;
    }
    return key;
}

void dialNumberKey(sqlite3_context *context, int count, Mem **values)
{
    dialKey = 0;
    if (count > 0)
        dialKey = hashDialNumber(sqlite3_value_text(values[0]));
    sqlite3_result_int64(context, dialKey);
}

void countRows(sqlite3_context *context, int, Mem **values)
{
    int enabled = sqlite3_value_int(values[0]);
    int index = sqlite3_value_int(values[1]);
    int result = 0;
    if (index == -1) {
        for (int i = 0; i < COUNTER_COUNT; i++)
            counters[i] = 0;
    } else if (enabled > 0) {
        result = ++counters[index];
    }
    sqlite3_result_int(context, result);
}
