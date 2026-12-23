/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
enum { BasketAmount = 8, BasketSize = 512, BasketError = -0x7ac0, ErrorCode = 0x8540, NoTimeout = -1 };

typedef struct {
    short m_size;
    short m_messageAmount;
    char *m_data;
} SMessageBasket;

typedef struct {
    int m_values[2];
} SBasketLock;

extern SMessageBasket g_baskets[] __asm__("d_09d11b40");
extern char g_basketData[][BasketSize] __asm__("d_09d11b80");
extern int g_basketState __asm__("d_09d11b3c");
extern SBasketLock g_basketLock __asm__("d_09d12b80");
extern int g_errorLog __asm__("d_09a5b6a4");
extern const char g_writeNumber[] __asm__("s_09874c70");
extern const char g_writeSize[] __asm__("s_09874ce8");
extern const char g_readNumber[] __asm__("s_09874d70");
extern const char g_amountNumber[] __asm__("s_09874de8");

#define REPORT_ERROR(format, ...) \
    do { \
        printDebprotLine(&g_errorLog, format, __VA_ARGS__); \
    } while (0)

void *memcpy(void *target, const void *source, unsigned size);
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
int initBasketLock(SBasketLock *lock) __asm__("FUN_08e88df8");
int takeBasketLock(SBasketLock *lock, int timeout) __asm__("FUN_08e88eec");
int giveBasketLock(SBasketLock *lock) __asm__("FUN_08e88ea8");

int writeMessageBasket(unsigned number, const void *data, int size) __asm__("FUN_08e82b04");
int readMessageBasket(unsigned number, void *data, int size) __asm__("FUN_08e82bdc");
int getMessageAmount(unsigned number) __asm__("FUN_08e82c70");
void initMessageBaskets() __asm__("FUN_08e82ce4");

int writeMessageBasket(unsigned number, const void *data, int size)
{
    SMessageBasket *basket;
    if (number > BasketAmount - 1) {
        REPORT_ERROR(g_writeNumber, ErrorCode, 93, number);
        return BasketError;
    }
    if ((unsigned short)size > BasketSize) {
        REPORT_ERROR(g_writeSize, ErrorCode, 99, size, BasketSize);
        return BasketError;
    }
    takeBasketLock(&g_basketLock, NoTimeout);
    basket = &g_baskets[number];
    basket->m_messageAmount++;
    if (basket->m_messageAmount <= 0)
        basket->m_messageAmount = 1;
    if (!size || !data) {
        basket->m_size = 0;
    } else {
        basket->m_size = size;
        memcpy(basket->m_data, data, size);
    }
    giveBasketLock(&g_basketLock);
    return 0;
}

int readMessageBasket(unsigned number, void *data, int size)
{
    SMessageBasket *basket;
    short basketSize;
    if (number > BasketAmount - 1) {
        REPORT_ERROR(g_readNumber, ErrorCode, 143, number);
        return BasketError;
    }
    takeBasketLock(&g_basketLock, NoTimeout);
    basket = &g_baskets[number];
    if ((unsigned short)basket->m_size < size)
        size = basket->m_size;
    memcpy(data, basket->m_data, size);
    basketSize = basket->m_size;
    giveBasketLock(&g_basketLock);
    return basketSize;
}

int getMessageAmount(unsigned number)
{
    short amount;
    if (number > BasketAmount - 1) {
        REPORT_ERROR(g_amountNumber, ErrorCode, 200, number);
        return BasketError;
    }
    takeBasketLock(&g_basketLock, NoTimeout);
    amount = g_baskets[number].m_messageAmount;
    giveBasketLock(&g_basketLock);
    return amount;
}

void initMessageBaskets()
{
    int index;
    SMessageBasket *basket;
    char *data;
    g_basketState = 0;
    initBasketLock(&g_basketLock);
    data = g_basketData[0];
    for (index = 0; index < BasketAmount; index++) {
        basket = &g_baskets[index];
        basket->m_data = data;
        basket->m_messageAmount = basket->m_size = 0;
        data += BasketSize;
    }
}
