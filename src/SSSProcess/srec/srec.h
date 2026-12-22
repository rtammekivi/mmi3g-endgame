struct SrecTriple {
    int f0;
    int f4;
    int f8;
};

struct SrecOutput {
    int context;
    int user;
    void (*print)(int context, int user, const char *text, int code, int level);
};

struct SrecSearch {
    int f0[16];
    int f64;
    int f68[10];
    int f108;
};

struct SrecGraph {
    int f0[20];
};

struct Srec {
    int f0[3];
    int frameSize;
    int f16;
    int f20;
    int f24[26];
    struct SrecTriple f128;
    struct SrecTriple f140;
    int f152[10];
    int f192;
    int f196[5];
    struct SrecSearch *search;
    int phase;
    int f224[6];
    void *lex;
    int f252[85];
    int phase2;
    int f596[11];
    short *samples;
    int nsamples;
    int f648[5];
    int f668;
};

struct SrecPcmFile {
    void *file;
    void *buffer;
    int overflow;
    const char *name;
};

struct SrecHeader {
    char magic[36];
    int byteOrder;
    int version;
    int format;
    int size;
    int checksum;
};

struct SrecScale {
    int mode;
    float factor;
};

struct SrecSize {
    int bytes;
};

struct SrecNode {
    int phone;
    int f4;
    int next;
};

struct bitarray {
    unsigned int *words;
    unsigned int size;
};

struct SrecNodeSet {
    int first;
    struct bitarray *bits;
};

struct SrecNet {
    int f0[19];
    struct SrecNode *nodes;
};

struct SrecLexicon {
    struct SrecNet *net;
    int f4[9];
    unsigned char *classes;
};

struct SrecModel {
    int id;
    int f4;
};

struct SrecModels {
    int f0[63];
    struct SrecModel *models;
};

struct SrecFrames {
    int f0;
    int count;
};

struct SrecTrace {
    int f0;
    int *links;
    int *previous;
};

struct SrecPhon {
    int f0[10];
    struct SrecLexicon *lexicon;
    struct SrecModels *models;
    struct SrecNodeSet **sets;
    int f52[1120];
    struct SrecFrames frames;
    int f4540[8];
    int nstates;
    int f4576[4];
    struct SrecTrace trace;
};
