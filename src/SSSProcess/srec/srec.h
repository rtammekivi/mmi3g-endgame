#include "../starrec/segment.h"

struct SrecRange {
    int first;
    int last;
};

struct SrecOutput {
    int context;
    int user;
    void (*print)(int context, int user, const char *text, int code, int level);
};

struct SrecSamplesOutput {
    int context;
    int user;
    void (*print)(int context, int user, const short *samples, int count, int level);
};

struct SrecValuesOutput {
    int context;
    int user;
    void (*print)(int context, int user, const int *values, int count, int level);
};

struct SrecPair {
    int id;
    int score;
};

struct SrecPairsOutput {
    int context;
    int user;
    void (*print)(int context, int user, const struct SrecPair *pairs, int count, int level);
};

struct SrecCandidates {
    int count;
    short *ids;
    int *scores;
    int f12;
    int nbest;
    short *bestIds;
    int *bestScores;
};

struct SrecVoices {
    int first;
    int f4[38];
    struct SrecCandidates candidates;
};

struct SrecTransform {
    int f0[2];
    int size;
};

struct SrecProgress {
    int last;
    int energy;
    int f8[5];
};

struct SrecPeak {
    int f0;
    int f4;
    int f8;
};

struct SrecSignal {
    int f0[2];
    short **samples;
    int f12;
    struct SrecPeak *peak;
};

struct SrecFrame {
    int data;
    int size;
};

struct SrecFeature {
    void *data;
    int size;
};

struct SrecSegment {
    int f0[2];
    int f8;
    int f12;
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
    int count;
    const short *input;
    int rest;
    short *buffer;
    int count2;
    const short *input2;
    int rest2;
    short *buffer2;
    int maxDelay;
    int delay;
    short *delayed;
    short *delayBuffer;
    struct SrecPcm *pcm;
    struct SrecSamplesOutput samples;
    struct SrecValuesOutput f80;
    struct SrecValuesOutput f92;
    struct SrecValuesOutput f104;
    struct SrecPairsOutput f116;
    struct SrecOutput words;
    struct SrecOutput phones;
    int f152[2];
    int f160;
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
    int f0[4];
    int empty;
    int f20;
    int nwords;
    int f28[2];
    int f36;
    int f40;
    int f44;
    int f48[32];
    struct SrecWordList *words;
    int f180;
    struct SrecUtterance *next;
};

struct SrecTraining {
    struct SrecUtterance *utterance;
    int **scores;
    int f8;
    int nwords;
    int f16;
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

struct SrecParams {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    struct SrecRange f64;
    int f72;
    int f76;
    int f80;
    int nstates;
    int f88;
    int f92;
    int f96;
    int f100;
};

struct SrecDtmf {
    int f0[2];
    int f8;
};

struct SrecModelParams {
    struct SrecDtmf *dtmf;
    void *parser;
    void *lexicon;
    void *models;
    int f16;
    void *prototypes;
    int f24;
    int f28;
};

struct SrecPhase {
    int f0[2];
    int f8;
};

struct Srec {
    struct SrecParams *params;
    struct SrecModelParams *modelParams;
    unsigned int level;
    int frameSize;
    int f16;
    struct SrecSession session;
    void *sse;
    struct SrecSignal *signal;
    short *frame;
    int f196;
    struct SrecFeature *features;
    void *f204;
    void *f208;
    struct SrecFrame *f212;
    struct Segmenter *search;
    struct SrecPhase *phase;
    int *f224;
    struct SrecMean *mean;
    int *f232;
    struct SrecTransform *transform;
    int *f240;
    struct SrecVoices *voices;
    struct SrecPhon *lex;
    struct SrecText *parser;
    int f256;
    int f260;
    int f264;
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
    void *f572;
    int pending;
    int f580[2];
    void *f588;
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
    int *f656;
    struct SrecResult *results;
    void *triples;
    int f668;
    int f672;
    int f676;
    int f680[3];
    int f692;
    int f696[3];
    int files[2];
    int f716;
    char *f720;
    int f724;
    struct SrecSink sink;
    struct SrecSink sinks[6];
    struct SrecSink progress;
    char message[260];
    void *find;
    void *normalization;
    int *f1092;
    void *f1096;
    char *text;
    int f1104;
    int f1108;
    int textSize;
    int f1116;
    int f1120;
    int f1124;
    int maxPhones;
    int *phones;
    short *codes;
    int f1140;
    int profile;
    int f1148[4];
    int nstates;
    int f1168;
    int f1172;
    int nframes;
    int f1180;
    int energy;
    int f1188[2];
    int f1196;
    int f1200[3];
    int f1212;
    int f1216;
    int f1220[3];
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

struct SrecWordList {
    char *text;
    struct SrecWordList *next;
};

struct SrecSlot {
    char count;
    struct SrecWordList *list;
};

struct SrecRule {
    struct SrecRuleTree *tree;
    int used;
    int size;
    int *offsets;
    char *names;
    struct SrecSlot *slots;
    int nslots;
};

struct SrecRuleNode {
    int phone;
    int next;
};

struct SrecTranscript {
    int first;
    int next;
    int f8[2];
};

struct SrecRuleTree {
    int f0[4];
    struct SrecTranscript *transcripts;
    int f20[7];
    short *phones;
    int f52;
    int count;
    struct SrecRuleNode *nodes;
    int f64;
};

struct SrecGroup {
    int f0[2];
    int first;
    int f12;
};

struct SrecClass {
    int rule;
    int first;
    int last;
};

struct SrecItem {
    short id;
    struct SrecItem *next;
};

struct SrecLexicon {
    struct SrecNet *net;
    struct SrecTree *tree;
    int f8[8];
    unsigned char *classes;
    unsigned char *flags;
    int f48;
    int nrules;
    int f56;
    int f60;
    struct SrecGroup *groups;
    int f68;
    struct SrecRule *rules;
    struct SrecClass *subrules;
    struct SrecRuleSize *sizes;
    int f84[2];
    struct SrecItem **items;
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
    unsigned char *f256;
    int f260[2];
    struct SrecRange *f268;
    int f272;
    int *f276;
    int f280[6];
    int firstWord;
    int f308;
    int *groups;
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
    int score;
    int size;
    int f8;
    struct bitarray *bits;
};

struct SrecBuffer {
    struct SrecNodeSet *sets;
    int nsets;
    int f8;
    struct SrecBlock *blocks;
    int count;
    int size;
    int f24;
    int last;
    int *scores;
    int maxScores;
    int nscores;
    int f44[6];
};

struct SrecSegmentStats {
    int hits;
    int average;
    int length;
    int offset;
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
    struct SrecSegmentStats f1244[200];
    int **f4444;
    int f4448;
};

struct SrecFeatures {
    int f0[11];
    int f44;
    int f48;
    int f52;
    int f56;
};

struct SrecPhon {
    int f0;
    int version;
    int f8;
    const int *beams;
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
