/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct go_pgc;

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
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

void *go_disc_id(void *disc) __asm__("FUN_08205ae0");
int go_disc_zone(void *id) __asm__("FUN_08260b80");
int go_stream_mode(void *s, int flag) __asm__("FUN_08209320");

int go_cells_base(void *cells) __asm__("FUN_0826da80");
int go_cells_count(void *cells) __asm__("FUN_0826daa0");
int go_cells_first(void *cells) __asm__("FUN_0826db00");
int go_cells_last(void *cells) __asm__("FUN_0826db40");
int go_cells_lbn(void *cells, int zone) __asm__("FUN_0826db60");
int go_cells_single(void *cells) __asm__("FUN_0826dca0");
int go_cells_has_first(void *cells) __asm__("FUN_0826dce0");
int go_cells_has(void *cells, int zone) __asm__("FUN_0826dd00");

int go_lbn_a(go_pgc *p, int n) __asm__("FUN_0826acc0");
int go_lbn_b(go_pgc *p, int n) __asm__("FUN_0826ad00");
int go_cell_last(go_pgc *p, int n) __asm__("FUN_0826ad40");
int go_cell_multi(go_pgc *p, int n) __asm__("FUN_0826ada0");
int go_cell_next(go_pgc *p, int n, int zone, int *out) __asm__("FUN_0826aee0");
int go_cell_prev(go_pgc *p, int n, int zone, int *out) __asm__("FUN_0826af80");
int go_cell_group(go_pgc *p, int n) __asm__("FUN_0826b040");
int go_cell_angle(go_pgc *p, int n, int zone) __asm__("FUN_0826b120");
int go_cell_fwd(go_pgc *p, int n, int base) __asm__("FUN_0826b180");
int go_cell_back(go_pgc *p, int n, int base) __asm__("FUN_0826b1a0");
int go_cell_end(go_pgc *p, int n, int base) __asm__("FUN_0826b1c0");

struct go_ats : go_b0, go_base {
    char pad12[140 - 12];
    int x140;

    int Locate(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212ce0");
    int Locate2(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212f60");
    int Flag() __asm__("FUN_08215f00");
    int Skip(void *cells, int flag) __asm__("FUN_08215f80");
};

go_pgc *go_pgc_get(go_ats *a) __asm__("FUN_082145e0");

int go_ats::Locate(int n, void *cells, int *lbn, int *a, int *b)
{
    *a = n;
    *b = 0;
    int base = go_cells_base(cells);
    int r;
    if (Flag() < 0)
        r = go_cell_fwd(go_pgc_get(this), n, base);
    else
        r = go_cell_back(go_pgc_get(this), n, base);
    if (r != 0)
        goto out;
    {
        int changed = 0;
        int zone = go_disc_zone(go_disc_id(dvd()->disc()));
        int m = go_cell_angle(go_pgc_get(this), n, zone);
        if (go_cell_multi(go_pgc_get(this), n) != 0 && m != n)
            changed = 1;
        if (go_stream_mode(dvd()->stream(), Flag()) == 0) {
            if (changed) {
                n = m;
                if (go_cells_has(cells, zone) == 0)
                    goto out;
                *lbn = go_cells_lbn(cells, zone);
            }
            int k = Skip(cells, Flag());
            base += k;
            if (k == 0)
                goto out;
        } else {
            if (go_cells_single(cells) != 0) {
                if (changed) {
                    *a = m;
                    if (go_cells_has(cells, zone) == 0)
                        goto out;
                    *lbn = go_cells_lbn(cells, zone);
                } else {
                    if (go_cells_has_first(cells) == 0)
                        goto out;
                    *lbn = go_cells_first(cells);
                }
                return 1;
            }
            base += go_cells_count(cells) + 1;
        }
        *lbn = base;
        return 1;
    }
out:
    return Locate2(n, cells, lbn, a, b);
}

int go_ats::Locate2(int n, void *cells, int *lbn, int *a, int *b)
{
    int base = go_cells_base(cells);
    int zone = go_disc_zone(go_disc_id(dvd()->disc()));
    if (Flag() >= 0) {
        if (Flag() == 0x10000) {
            if (go_cell_end(go_pgc_get(this), n, base) != 0)
                return 0;
        }
        if (go_cell_next(go_pgc_get(this), n, zone, a) != 0) {
            *lbn = go_lbn_a(go_pgc_get(this), *a);
            if (go_cell_last(go_pgc_get(this), *a) != 0) {
                if (Flag() != 0x10000)
                    return 0;
                *b = go_cells_last(cells);
            }
        } else {
            return 0;
        }
    } else {
        if (go_cell_prev(go_pgc_get(this), n, zone, a) == 0)
            return 0;
        if (go_cell_last(go_pgc_get(this), *a) != 0)
            return 0;
        *lbn = go_lbn_b(go_pgc_get(this), *a);
    }
    if (x140 == 1) {
        if (go_cell_group(go_pgc_get(this), n) != go_cell_group(go_pgc_get(this), *a))
            return 0;
    }
    return 1;
}
