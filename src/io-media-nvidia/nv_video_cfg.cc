/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_rect {
    int x;
    int y;
    int w;
    int h;
    void set(int x_, int y_, int w_, int h_)
    {
        x = x_;
        y = y_;
        w = w_;
        h = h_;
    }
};

struct nv_video_cfg {
    int mode;
    int std;
    int src_auto;
    nv_rect src;
    int dst_auto;
    nv_rect dst;
    int native_w;
    int native_h;
    int disp_w;
    int disp_h;
    float aspect;
    float rate;
    int r72;
    int r76;
};

void nv_video_cfg_init(nv_video_cfg *c, int mode, int std, int w, int h) __asm__("FUN_080a2c80");

void nv_video_cfg_init(nv_video_cfg *c, int mode, int std, int w, const int h)
{
    int nw, nh;
    c->mode = mode;
    mode = 0;
    c->std = std;
    c->src_auto = 1;
    c->dst_auto = 1;
    c->aspect = 4.0f / 3.0f;
    c->r72 = mode;
    c->r76 = mode;
    if (std == 0) {
        c->native_w = nw = 720;
        c->native_h = nh = 480;
        c->rate = 30.0f;
        c->src.set(mode, mode, nw, nh);
    } else {
        c->native_w = nw = 720;
        c->native_h = nh = 576;
        c->rate = 25.0f;
        c->src.set(mode, mode, nw, nh);
    }
    c->disp_w = w;
    c->disp_h = h;
    c->dst.set(0, 0, w, h);
}
