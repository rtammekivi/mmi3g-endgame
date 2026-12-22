/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-optimize-sibling-calls */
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


void initVector(void *vector) __asm__("FUN_0828b29c");
void initWay(void *way) __asm__("FUN_08286ec0");
void initTurn(void *turn) __asm__("FUN_0828b2fa");

void initManeuverData(SManeuverData *data) __asm__("FUN_082e9a90");

void initManeuverData(SManeuverData *data)
{
    data->m_0 = 0;
    data->m_4 = 0;
    data->m_8 = 0;
    data->m_c = 0;
    data->m_10 = 0;
    data->m_14 = 0;
    data->m_18 = 0;
    initVector(data->m_vector);
    memset(data->m_map, 0, 1160);
    initWay(data->m_way);
    initTurn(data->m_turn);
    data->m_c = 0;
    memset(data->m_map, 0, 1160);
}
