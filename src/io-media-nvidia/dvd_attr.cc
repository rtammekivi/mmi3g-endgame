/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
typedef const unsigned short *W;
typedef const unsigned char *B;

int cdvd_m380(char *p) __asm__("FUN_0812c380");
int cdvd_m460(char *p) __asm__("FUN_0812c460");
int cdvd_m560(char *p) __asm__("FUN_0812c560");
extern void *vt_d90[] __asm__("d_082b2d90");
extern void *vt_d7c[] __asm__("d_082b2d7c");

int v_format(W p) __asm__("FUN_0812c5c0");
int v_format(W p)
{
    return (*p >> 12) & 3;
}
int v_aspect(W p) __asm__("FUN_0812c5e0");
int v_aspect(W p) { return (*p >> 10) & 3; }
int v_perm(W p) __asm__("FUN_0812c600");
int v_perm(W p) { return (*p >> 8) & 3; }
int v_cc1(W p) { return (*p >> 7) & 1; }
int v_cc2(W p) { return (*p >> 6) & 1; }
int v_bit5(W p) { return (*p >> 5) & 1; }
int v_size(W p) __asm__("FUN_0812c680");
int v_size(W p) { return (*p >> 3) & 3; }
int v_letterbox(W p) __asm__("FUN_0812c6a0");
int v_letterbox(W p) { return (*p >> 2) & 1; }
int v_film(W p) __asm__("FUN_0812c6c0");
int v_film(W p) { return *p & 1; }
void b_set0(unsigned char *p, unsigned char v) { *p = v; }
void b_set1(unsigned char *p, unsigned char v) { *p = v; }
int b_4_7(B p) { return (*p >> 4) & 7; }
int b_2_3(B p) { return (*p >> 2) & 3; }
int b_1_1(B p) { return (*p >> 1) & 1; }
int b_0_1(B p) { return *p & 1; }
void b_set2(unsigned char *p, unsigned char v) { *p = v; }
void b_set3(unsigned char *p, unsigned char v) { *p = v; }
int b_hi(B p) { return *p >> 4; }
int b2_2_3(B p) { return (*p >> 2) & 3; }
int a_coding(W p) __asm__("FUN_0812c820");
int a_coding(W p) { return (*p >> 13) & 7; }
int a_multi(W p) __asm__("FUN_0812c840");
int a_multi(W p) { return (*p >> 12) & 1; }
int a_lang_type(W p) __asm__("FUN_0812c860");
int a_lang_type(W p) { return (*p >> 10) & 3; }
int a_app(W p) { return (*p >> 8) & 3; }
int a_quant(W p) __asm__("FUN_0812c8a0");
int a_quant(W p) { return (*p >> 6) & 3; }
int a_quant2(W p) { return (*p >> 6) & 3; }
int a_freq(W p) __asm__("FUN_0812c8e0");
int a_freq(W p) { return (*p >> 4) & 3; }
int a_chan(W p) __asm__("FUN_0812c900");
int a_chan(W p) { return *p & 7; }
int a_lang(W p) __asm__("FUN_0812c920");
int a_lang(W p) { return p[1]; }
int a_ext(B p) __asm__("FUN_0812c940");
int a_ext(B p) { return p[4]; }
int a_b5(B p) { return p[5]; }
int a_b5b(B p) { return p[5]; }
int k_6(B p, unsigned char i) { return (p[i * 3] >> 6) & 3; }
int k_6b(B p, unsigned char i) { return (p[i * 3] >> 6) & 3; }
int k_4(B p, unsigned char i) { return (p[i * 3] >> 4) & 3; }
int k_0(B p, unsigned char i) { return p[i * 3] & 15; }
int k_0b(B p, unsigned char i) { return p[i * 3] & 15; }
struct K3 {
    unsigned char a, b, c;
};
struct K3s {
    K3 e[8];
};
int k_1(const K3s *p, unsigned char i) { return p->e[i].b; }
int k_2(const K3s *p, unsigned char i) { return p->e[i].c; }
int s_coding(W p) { return (*p >> 13) & 7; }
int s_8(W p) { return (*p >> 8) & 3; }
int s_lang(W p) __asm__("FUN_0812cac0");
int s_lang(W p) { return p[1]; }
int s_ext(B p) __asm__("FUN_0812cae0");
int s_ext(B p) { return p[4]; }
int c_bit4(B p) __asm__("FUN_0812cb00");
int c_bit4(B p) { return (*p >> 4) & 1; }
int c_nz(B p) __asm__("FUN_0812cb20");
int c_nz(B p) { return *p != 0; }
int c_2hi(B p) __asm__("FUN_0812cb40");
int c_2hi(B p) { return p[2] >> 4; }
int c_2lo(B p) { return p[2] & 15; }
int c_3hi(B p) __asm__("FUN_0812cb80");
int c_3hi(B p) { return p[3] >> 4; }
int c_3lo(B p) { return p[3] & 15; }
int m_14(W p) { return (*p >> 14) & 3; }
int m_12(W p) __asm__("FUN_0812cbe0");
int m_12(W p) { return (*p >> 12) & 3; }
int m_10(W p) __asm__("FUN_0812cc00");
int m_10(W p) { return (*p >> 10) & 3; }
int m_8(W p) __asm__("FUN_0812cc20");
int m_8(W p) { return (*p >> 8) & 3; }
int m_3(W p) __asm__("FUN_0812cc40");
int m_3(W p) { return (*p >> 3) & 3; }
int m_b7(B p) { return *p & 7; }
int t_380(char *p) { return cdvd_m380(p - 4); }
int t_460(char *p) { return cdvd_m460(p - 4); }
int t_560(char *p) { return cdvd_m560(p - 4); }
void ev_vptr(void **p) { *p = vt_d90; }
void ev_ddtor(void **p) { *p = vt_d90; ::operator delete(p); }
void ev2_vptr(void **p) { *p = vt_d7c; }
void ev2_ddtor(void **p) { *p = vt_d7c; ::operator delete(p); }
