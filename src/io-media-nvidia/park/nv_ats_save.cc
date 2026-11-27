/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void *disc();
};

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
};

struct go_b0 {
    virtual void w0();
    int x4;
};

struct go_blk {
    int v[6];
};

struct go_rs {
    unsigned int cell : 8;
    unsigned int title : 7;
    unsigned int chap : 6;
    unsigned int : 11;
    unsigned int pos : 15;
    unsigned int prog : 7;
    unsigned int : 10;
};

int go_disc_state(void *disc) __asm__("FUN_08205e00");
void *go_disc_id(void *disc) __asm__("FUN_08205ae0");
int go_id_title(void *id) __asm__("FUN_08260bc0");
int go_id_chap(void *id) __asm__("FUN_08260d00");
int go_id_pos(void *id) __asm__("FUN_08260c40");
void *go_cell_info(void *info) __asm__("FUN_08202d60");
int go_cell_cur(void *c) __asm__("FUN_0826c640");

struct go_ats : go_b0, go_base {
    char pad12[68 - 12];
    int x68;
    char pad72[104 - 72];
    int x104;
    int x108;
    int x112;
    char pad116[144 - 116];
    go_blk x144;
    char pad168[180 - 168];
    int x180;
    int x184;
    go_rs rs;
    go_blk x196;

    int Save(int cell) __asm__("FUN_08214ce0");
    int Err(int r) __asm__("FUN_082117a0");
};

int go_ats::Save(int cell)
{
    if (go_disc_state(dvd()->disc()) != 5)
        return Err(0x8000002a);
    if (cell != 0) {
        rs.cell = cell;
        x184 = 0;
    } else {
        if (x68 != 0) {
            x184 = cell;
            rs.cell = x104;
        } else {
            rs.cell = x108;
            int c = go_cell_cur(go_cell_info(dvd()->info()));
            x184 = c;
        }
    }
    rs.title = go_id_title(go_disc_id(dvd()->disc()));
    rs.chap = go_id_chap(go_disc_id(dvd()->disc()));
    rs.pos = go_id_pos(go_disc_id(dvd()->disc()));
    rs.prog = x112;
    go_blk *s = &x144;
    x196 = *s;
    x180 = 1;
    return 0;
}
