/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *to, int value, unsigned int size);

struct SManeuverData {
    short m_0;
    char m_2[2];
    int m_4;
    short m_8;
    char m_a[2];
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    char m_vector[344];
    char m_map[1160];
    char m_way[240];
    char m_turn[4];
};


void clearVector(void *vector) __asm__("FUN_0828b198");
void clearWay(void *way) __asm__("FUN_08286868");
void clearTurn(void *turn) __asm__("FUN_082e9b1c");

void clearManeuverData(SManeuverData *data) __asm__("FUN_082e9b30");

void clearManeuverData(SManeuverData *data)
{
    data->m_0 = 0;
    data->m_4 = 0;
    data->m_8 = 0;
    data->m_c = 0;
    data->m_10 = 0;
    data->m_14 = 0;
    data->m_18 = 0;
    clearVector(data->m_vector);
    clearWay(data->m_way);
    clearTurn(data->m_turn);
    memset(data->m_map, 0, 1160);
}
