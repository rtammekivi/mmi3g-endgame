/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c sqlite3_value_type=0x080492b8 sqlite3_value_int64=0x0804afb4 sqlite3_result_int64=0x0804a1ec sqlite3_result_null=0x08049280 sqlite3_value_double=0x0804bfc8 sqlite3_result_double=0x080499b8 sqlite3_value_text=0x0804945c sqlite3_value_int=0x08049d54 sqlite3_result_text=0x0804b510 sqlite3MallocRaw=0x0804c310 sqlite3FreeX=0x08049654 sprintf=0x0804bf58 strncpy=0x0804b1ac */
#include "CHBString.h"

struct sqlite3_context;
struct sqlite3_value;

enum { SQLITE_INTEGER = 1, SQLITE_NULL = 5 };

extern "C" {
int sqlite3_value_type(sqlite3_value *value);
long long sqlite3_value_int64(sqlite3_value *value);
double sqlite3_value_double(sqlite3_value *value);
const char *sqlite3_value_text(sqlite3_value *value);
int sqlite3_value_int(sqlite3_value *value);
void sqlite3_result_int64(sqlite3_context *context, long long value);
void sqlite3_result_null(sqlite3_context *context);
void sqlite3_result_double(sqlite3_context *context, double value);
void sqlite3_result_text(sqlite3_context *context, const char *text, int size, void (*release)(void *));
void *sqlite3MallocRaw(int size, int isManaged);
void sqlite3FreeX(void *data);
int sprintf(char *text, const char *format, ...);
char *strncpy(char *to, const char *from, unsigned size);
unsigned strlen(const char *text);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void toUpperCase(CHBString &text) __asm__("FUN_08c79a20");
void toLowerCase(CHBString &text) __asm__("FUN_08c79a3c");

extern const char sourceFile[] __asm__("s_09489d48");
extern const char firstFormat[] __asm__("s_09489d68");
extern const char nextFormat[] __asm__("s_09489d6c");

void sqlPowerOfTwo(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_08332f58");
void sqlCharacterAt(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_08333010");
void sqlConcat(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_083330e4");
void sqlLower(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_083331ac");
void sqlUpper(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_08333264");

void sqlPowerOfTwo(sqlite3_context *context, int count, sqlite3_value **values)
{
    if (count != 1)
        hbAssertFailed(35, sourceFile);
    switch (sqlite3_value_type(values[0])) {
    case SQLITE_INTEGER: {
        long long value = sqlite3_value_int64(values[0]);
        sqlite3_result_int64(context, value * value);
        break;
    }
    case SQLITE_NULL:
        sqlite3_result_null(context);
        break;
    default: {
        double value = sqlite3_value_double(values[0]);
        sqlite3_result_double(context, value * value);
        break;
    }
    }
}

void sqlCharacterAt(sqlite3_context *context, int count, sqlite3_value **values)
{
    if (count != 2)
        hbAssertFailed(63, sourceFile);
    const unsigned char *start = (const unsigned char *)sqlite3_value_text(values[0]);
    if (!start)
        return;
    const unsigned char *next = start + 1;
    int index = sqlite3_value_int(values[1]);
    if (index < 0)
        hbAssertFailed(69, sourceFile);
    int size = 0;
    bool isSearching = true;
    while (isSearching && *start) {
        while (*next && (*next & 0xc0) == 0x80)
            next++;
        size++;
        if (index > size) {
            start = next;
            next++;
        } else {
            isSearching = false;
        }
    }
    if (*start)
        size = next - start;
    else
        size = 0;
    sqlite3_result_text(context, (const char *)start, size, (void (*)(void *))-1);
}

void sqlConcat(sqlite3_context *context, int count, sqlite3_value **values)
{
    int size = 0;
    for (int i = 0; i < count; i++) {
        const char *text = sqlite3_value_text(values[i]);
        if (text)
            size += strlen(text);
    }
    size++;
    char *result = (char *)sqlite3MallocRaw(size, 1);
    for (int i = 0; i < count; i++) {
        const char *text = sqlite3_value_text(values[i]);
        if (i == 0)
            sprintf(result, firstFormat, text);
        else
            sprintf(result, nextFormat, result, text);
    }
    result[size - 1] = 0;
    sqlite3_result_text(context, result, size - 1, sqlite3FreeX);
}

void sqlLower(sqlite3_context *context, int count, sqlite3_value **values)
{
    if (count != 1)
        hbAssertFailed(139, sourceFile);
    const char *text = sqlite3_value_text(values[0]);
    if (text) {
        int size = strlen(text);
        CHBString lower(text);
        toLowerCase(lower);
        char *result = (char *)sqlite3MallocRaw(lower.size() + 1, 1);
        strncpy(result, lower.c_str(), lower.size() + 1);
        result[size] = 0;
        sqlite3_result_text(context, result, size, sqlite3FreeX);
    }
}

void sqlUpper(sqlite3_context *context, int count, sqlite3_value **values)
{
    if (count != 1)
        hbAssertFailed(163, sourceFile);
    const char *text = sqlite3_value_text(values[0]);
    if (text) {
        int size = strlen(text);
        CHBString upper(text);
        toUpperCase(upper);
        char *result = (char *)sqlite3MallocRaw(upper.size() + 1, 1);
        strncpy(result, upper.c_str(), upper.size() + 1);
        result[size] = 0;
        sqlite3_result_text(context, result, size, sqlite3FreeX);
    }
}
