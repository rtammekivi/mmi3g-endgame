/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct fz_sps {
    int height_minus1;
    int frame_mbs_only;
    int mbaff;
};

struct fz_ctx {
    char pad0[0x578];
    int width_minus1;
    fz_sps sps;
};

struct fz_pps {
    char pad0[16];
    int num_groups_minus1;
    int map_type;
    int run_length_minus1[8];
    int top_left[8];
    int bottom_right[8];
    int change_dir;
    int change_rate_minus1;
    int x128;
    int *group_id;
};

struct fz_slice {
    char pad0[20];
    int field_pic;
    char pad1[96 - 24];
    int change_cycle;
};

struct fz_fmo {
    fz_ctx *ctx;
    fz_pps *pps;
    fz_slice *slice;
    int width;
    int height;
    int map_units;
    int mbaff_frame;
    int mbs;
    int *mb_map;
    int *map;
    int map_size;
    int mb_map_size;
    int group0;
    int upper_left;

    fz_fmo();
    ~fz_fmo();
    int Reset();
    void Free();
    void Init(fz_ctx *c, fz_pps *p, fz_slice *s);
    int NextMb(int n);
    void Type0();
    void Type1();
    void Type2();
    void Type3();
    void Type4();
    void Type5();
    void Type6();
    void MbMap();
};

static inline int fz_max(int a, int b)
{
    return a > b ? a : b;
}

static inline int fz_min(int a, int b)
{
    return a < b ? a : b;
}

fz_fmo::fz_fmo()
{
    mb_map = 0;
    map = 0;
    map_size = 0;
    mb_map_size = 0;
}

fz_fmo::~fz_fmo()
{
    Free();
}

int fz_fmo::Reset()
{
    Free();
    return 1;
}

void fz_fmo::Free()
{
    if (map) {
        delete[] map;
        map = 0;
    }
    map_size = 0;
    if (mb_map) {
        delete[] mb_map;
        mb_map = 0;
    }
    mb_map_size = 0;
}

void fz_fmo::Init(fz_ctx *c, fz_pps *p, fz_slice *s)
{
    ctx = c;
    pps = p;
    slice = s;
    width = c->width_minus1 + 1;
    height = c->sps.height_minus1 + 1;
    map_units = width * height;
    int frame_height = (2 - c->sps.frame_mbs_only) * height;
    mbaff_frame = c->sps.mbaff && !s->field_pic;
    mbs = width * (frame_height / (1 + slice->field_pic));
    int frame_size = width * frame_height;

    if (map_size != map_units) {
        if (map) {
            delete[] map;
            map = 0;
        }
        map_size = 0;
        map = new int[map_units];
        if (!map)
            return;
        map_size = map_units;
    }
    if (mb_map_size != frame_size) {
        if (mb_map) {
            delete[] mb_map;
            mb_map = 0;
        }
        mb_map_size = 0;
        mb_map = new int[frame_size];
        if (!mb_map)
            return;
        mb_map_size = frame_size;
    }

    if (pps->num_groups_minus1 == 1) {
        if (pps->map_type >= 3 && pps->map_type <= 5) {
            int n = slice->change_cycle * (pps->change_rate_minus1 + 1);
            if (n > map_units)
                n = map_units;
            group0 = n;
        }
    }
    if (pps->num_groups_minus1 == 1) {
        if (pps->map_type >= 4 && pps->map_type <= 5) {
            upper_left = pps->change_dir ? map_units - group0 : group0;
        }
    }

    if (pps->num_groups_minus1 == 0) {
        for (int i = 0; i < map_units; i++)
            map[i] = 0;
    } else {
        switch (pps->map_type) {
        case 0:
            Type0();
            break;
        case 1:
            Type1();
            break;
        case 2:
            Type2();
            break;
        case 3:
            Type3();
            break;
        case 4:
            Type4();
            break;
        case 5:
            Type5();
            break;
        case 6:
            Type6();
            break;
        }
    }
    MbMap();
}

int fz_fmo::NextMb(int n)
{
    int i = n + 1;
    while (i < mbs && mb_map[i] != mb_map[n])
        i++;
    return i;
}

void fz_fmo::Type0()
{
    int i = 0;
    do {
        for (int g = 0; g <= pps->num_groups_minus1 && i < map_units; i += pps->run_length_minus1[g++] + 1) {
            for (int j = 0; j <= pps->run_length_minus1[g] && i + j < map_units; j++)
                map[i + j] = g;
        }
    } while (i < map_units);
}

void fz_fmo::Type1()
{
    for (int i = 0; i < map_units; i++)
        map[i] = ((i % width) + (((i / width) * (pps->num_groups_minus1 + 1)) / 2)) % (pps->num_groups_minus1 + 1);
}

void fz_fmo::Type2()
{
    int i;
    for (i = 0; i < map_units; i++)
        map[i] = pps->num_groups_minus1;
    for (int g = pps->num_groups_minus1 - 1; g >= 0; g--) {
        int y0 = pps->top_left[g] / width;
        int x0 = pps->top_left[g] % width;
        int y1 = pps->bottom_right[g] / width;
        int x1 = pps->bottom_right[g] % width;
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                map[y * width + x] = g;
    }
}

void fz_fmo::Type3()
{
    int i, k;
    int left, top, right, bottom;
    int x, y, xdir, ydir;
    int vacant;

    for (i = 0; i < map_units; i++)
        map[i] = 1;
    x = (width - pps->change_dir) / 2;
    y = (height - pps->change_dir) / 2;
    left = x;
    top = y;
    right = x;
    bottom = y;
    xdir = pps->change_dir - 1;
    ydir = pps->change_dir;
    for (k = 0; k < group0; k += vacant) {
        vacant = map[y * width + x] == 1;
        if (vacant)
            map[y * width + x] = 0;
        if (xdir == -1 && x == left) {
            x = fz_max(0, left - 1);
            left = x;
            xdir = 0;
            ydir = 2 * pps->change_dir - 1;
        } else if (xdir == 1 && x == right) {
            right = fz_min(width - 1, right + 1);
            x = right;
            xdir = 0;
            ydir = 1 - 2 * pps->change_dir;
        } else if (ydir == -1 && y == top) {
            y = fz_max(0, top - 1);
            top = y;
            xdir = 1 - 2 * pps->change_dir;
            ydir = 0;
        } else if (ydir == 1 && y == bottom) {
            bottom = fz_min(height - 1, bottom + 1);
            y = bottom;
            xdir = 2 * pps->change_dir - 1;
            ydir = 0;
        } else {
            x += xdir;
            y += ydir;
        }
    }
}

void fz_fmo::Type4()
{
    for (int i = 0; i < map_units; i++)
        if (i < upper_left)
            map[i] = pps->change_dir;
        else
            map[i] = 1 - pps->change_dir;
}

void fz_fmo::Type5()
{
    int k = 0;
    for (int j = 0; j < width; j++)
        for (int i = 0; i < height; i++)
            if (k++ < upper_left)
                map[i * width + j] = pps->change_dir;
            else
                map[i * width + j] = 1 - pps->change_dir;
}

void fz_fmo::Type6()
{
    for (int i = 0; i < map_units; i++)
        map[i] = pps->group_id[i];
}

void fz_fmo::MbMap()
{
    for (int i = 0; i < mbs; i++) {
        if (ctx->sps.frame_mbs_only == 1 || slice->field_pic == 1)
            mb_map[i] = map[i];
        else if (mbaff_frame == 1)
            mb_map[i] = map[i / 2];
        else
            mb_map[i] = map[(i / (2 * width)) * width + (i % width)];
    }
}

__asm__(".global FUN_081d4fa0\n.set FUN_081d4fa0, _ZN6fz_fmoC1Ev\n"
        ".global FUN_081d4fe0\n.set FUN_081d4fe0, _ZN6fz_fmoD1Ev\n"
        ".global FUN_081d5000\n.set FUN_081d5000, _ZN6fz_fmo5ResetEv\n"
        ".global FUN_081d5020\n.set FUN_081d5020, _ZN6fz_fmo4FreeEv\n"
        ".global FUN_081d50a0\n.set FUN_081d50a0, _ZN6fz_fmo4InitEP6fz_ctxP6fz_ppsP8fz_slice\n"
        ".global FUN_081d53e0\n.set FUN_081d53e0, _ZN6fz_fmo6NextMbEi\n"
        ".global FUN_081d5900\n.set FUN_081d5900, _ZN6fz_fmo5MbMapEv");
