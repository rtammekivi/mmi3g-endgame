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

struct SrecText {
    int f0;
    int count;
};

struct SrecMean {
    int f0;
    int f4;
};

struct SrecPcm {
    int size;
};

struct SrecSession {
    int running;
    int f4;
    int f8;
    int skip;
    int f16[12];
    struct SrecPcm *pcm;
    struct SrecOutput samples;
    struct SrecOutput f80;
    struct SrecOutput f92;
    struct SrecOutput f104;
    struct SrecOutput f116;
    struct SrecOutput words;
    struct SrecOutput phones;
};

struct SrecRecord {
    unsigned short size;
    void *data;
    int f8[5];
};

struct SrecSink {
    void (*write)(int context, int type, struct SrecRecord *record, int user);
    int user;
    int context;
};

struct SrecResult {
    int f0[7];
    struct SrecResult *next;
};

struct SrecUtterance {
    int f0[9];
    int f36;
    int f40[36];
    struct SrecUtterance *next;
};

struct SrecTraining {
    struct SrecUtterance *utterance;
    int f4[4];
    int done;
    int count;
    int nresults;
    int results[1];
};

struct SrecScores {
    int f0;
    int *f4;
    int *f8;
};

struct Srec {
    int f0[2];
    int level;
    int frameSize;
    int f16;
    struct SrecSession session;
    int f172[4];
    int f188;
    short *frame;
    int f196;
    int f200;
    int f204[3];
    struct SrecSearch *search;
    int phase;
    int f224;
    struct SrecMean *mean;
    int f232;
    int f236;
    int f240;
    struct SrecVoices *voices;
    struct SrecPhon *lex;
    struct SrecText *parser;
    int f256[3];
    int flags;
    char grammar[256];
    struct SrecTraining *training;
    int f532;
    int f536;
    int f540;
    int f544;
    int f548;
    unsigned int charset;
    int f556[2];
    int f564;
    int f568;
    int f572;
    int pending;
    int f580[3];
    struct SrecScores *phase2;
    void *speaker;
    void *ident;
    int f604;
    int f608;
    int f612;
    int f616;
    int f620;
    unsigned int f624;
    int f628;
    int f632;
    int f636;
    short *samples;
    int nsamples;
    int f648;
    void *rows;
    void *f656;
    struct SrecResult *results;
    void *triples;
    int f668;
    int f672;
    int f676;
    int f680[3];
    int f692;
    int f696[5];
    int f716;
    char *f720;
    int f724;
    struct SrecSink sink;
    int f740[21];
    char message[276];
    char *text;
    int f1104[2];
    int textSize;
    int f1116[3];
    int maxPhones;
    int *phones;
    short *codes;
    int f1140[6];
    int nstates;
    int f1168;
    int f1172;
    int nframes;
    int f1180[4];
    int f1196;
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

struct SrecArc {
    int to;
    int score;
};

struct SrecTreeNode {
    int arcs;
    int f4;
    int phone;
    int loop;
    int skip;
};

struct SrecTree {
    int nnodes;
    struct SrecTreeNode *nodes;
    int f8;
    struct SrecArc *arcs;
    int f16;
    int f20;
    int f24;
};

struct SrecRuleSize {
    int count;
    int growing;
    int f8;
    int flags;
};

struct SrecLexicon {
    struct SrecNet *net;
    struct SrecTree *tree;
    int f8[8];
    unsigned char *classes;
    int f44[2];
    int nrules;
    int f56[6];
    struct SrecRuleSize *sizes;
};

struct SrecModel {
    int id;
    int f4;
};

struct SrecVoice {
    int name;
    int f4[4];
};

struct SrecModels {
    int f0[51];
    int nvoices;
    char *strings;
    struct SrecVoice *voices;
    int f216[2];
    int silence;
    int voice;
    int *rules;
    int nrules;
    int f240;
    int f244;
    int f248;
    struct SrecModel *models;
};

struct SrecState {
    int node;
    int path;
    int score;
};

struct SrecFrames {
    int frame;
    int count;
    int f8;
    int f12;
    int nstates;
    int f20;
    int f24;
    int limit;
    int beam;
    int f36;
};

struct SrecTrace {
    int *f0;
    int *links;
    int *previous;
};

struct SrecHistory {
    int *f0;
    int *f4;
    int *f8;
    int *beams;
    int *bests;
    int *gains;
    int f24;
    unsigned char *f28;
    unsigned char *f32;
    int *f36;
    int *f40;
    int *levels;
    int nphones;
    int f52;
    int f56;
};

struct SrecBlock {
    int f0[3];
    struct bitarray *bits;
};

struct SrecBuffer {
    struct SrecNodeSet *sets;
    int nsets;
    int f8;
    struct SrecBlock *blocks;
    int f16;
    int size;
    int f24;
    int last;
    int *f32;
    int f36[8];
};

struct SrecPaths {
    int count;
    int *lengths;
    int **f8;
    int **f12;
    int **f16;
    int **f20;
    int **f24;
    int **f28;
    int **f32;
    int *f36;
    int *f40;
    int f44[200];
    int f844[100];
    int f1244[800];
    int **f4444;
    int f4448;
};

struct SrecFeatures {
    int f0[11];
    int f44;
    int f48;
};

struct SrecPhon {
    int f0;
    int version;
    int f8;
    const void *f12;
    int f16[3];
    int *f28;
    int *f32;
    struct SrecFeatures *features;
    struct SrecLexicon *lexicon;
    struct SrecModels *models;
    struct SrecBuffer *buffer;
    int f52;
    int f56;
    int f60;
    struct SrecState *states;
    struct SrecState *next;
    struct SrecState **index;
    struct SrecState **nextIndex;
    struct SrecPaths paths;
    struct SrecFrames frames;
    int nstates;
    int f4576;
    int nlists;
    int f4584;
    int nframes;
    struct SrecTrace trace;
    struct SrecHistory history;
};

struct SrecAdaptive {
    struct SrecHeader header;
    int f56;
    int f60;
    int f64;
    int f68;
    int f72;
    int count;
    int f80;
    int add;
    int inv;
    int ptv;
};
