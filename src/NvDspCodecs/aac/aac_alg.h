#ifndef AAC_ALG_H
#define AAC_ALG_H

#include "wrappers/ti_xdm.h"
#include "aac_core.h"

typedef struct {
    int size;
} IALG_Params;

typedef struct {
    unsigned size;
    int alignment;
    int space;
    int attrs;
    void *base;
} IALG_MemRec;

enum { IALG_DARAM0 = 0, IALG_ESDATA = 17 };
enum { IALG_SCRATCH, IALG_PERSIST, IALG_WRITEONCE };

enum {
    AAC_MEM_OBJECT,
    AAC_MEM_STATE,
    AAC_MEM_SCRATCH,
    AAC_MEM_DECODE_TABLES,
    AAC_MEM_FILTERBANK_TABLES,
    AAC_MEM_SECTION_TABLES,
    AAC_MEM_RESERVED_TABLE,
    AAC_MEM_COUNT
};

typedef struct {
    short unknown_0[2];
} AacReservedTable;

typedef struct {
    int size;
    int max_sample_rate;
    int max_bit_rate;
    int max_channels;
    int data_endianness;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    int unknown_32;
    int unknown_36;
    int unknown_40;
    int unknown_44;
    int unknown_48;
    int unknown_52;
    int unknown_56;
    int unknown_60;
    int unknown_64;
} AacParams;

typedef struct {
    const void *implementation_id;
} AacFunctions;

#define AAC_PROGRAM_ELEMENTS 16

typedef struct {
    char element_tag;
    int object_type;
    char sampling_rate_index;
    char front_count;
    char side_count;
    char back_count;
    char lfe_count;
    char data_count;
    char coupling_count;
    char mono_mixdown_present;
    char mono_mixdown;
    char stereo_mixdown_present;
    char stereo_mixdown;
    char matrix_mixdown_present;
    char pseudo_surround;
    char matrix_mixdown;
    char front_is_pair[AAC_PROGRAM_ELEMENTS];
    char front_tag[AAC_PROGRAM_ELEMENTS];
    char side_is_pair[AAC_PROGRAM_ELEMENTS];
    char side_tag[AAC_PROGRAM_ELEMENTS];
    char back_is_pair[AAC_PROGRAM_ELEMENTS];
    char back_tag[AAC_PROGRAM_ELEMENTS];
    char lfe_tag[AAC_PROGRAM_ELEMENTS];
    char data_tag[AAC_PROGRAM_ELEMENTS];
    char coupling_is_switched[AAC_PROGRAM_ELEMENTS];
    char coupling_tag[AAC_PROGRAM_ELEMENTS];
    int channels;
    char comment_size;
} AacProgramConfig;

enum { XDM_SETDEFAULT = 4 };
enum {
    AAC_ELEMENT_SINGLE,
    AAC_ELEMENT_PAIR,
    AAC_ELEMENT_COUPLING,
    AAC_ELEMENT_LFE,
    AAC_ELEMENT_DATA,
    AAC_ELEMENT_PROGRAM_CONFIG,
    AAC_ELEMENT_FILL,
    AAC_ELEMENT_END
};

typedef struct {
    const AacFunctions *functions;
} IALG_Obj;

typedef IALG_Obj *IALG_Handle;

typedef struct {
    int size;
    int bits_per_sample;
    int unknown_8;
    int unknown_12;
    int unknown_16;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    unsigned unknown_32;
    int initialized;
    int unknown_40;
    int unknown_44;
    int unknown_48;
    unsigned unknown_52;
    unsigned unknown_56;
    int unknown_60;
    unsigned channels;
    int program_present;
    AacProgramConfig program;
    int element_types[3];
    int element_channels[3];
    int channel_mask;
    int element_tags[2];
} AacConfig;

typedef struct {
    int size;
    int output_format;
} AacDynamicParams;

typedef struct {
    int size;
    int extended_error;
    int bit_rate;
    int sampling_rate;
    int lfe_channels;
    int output_format;
    int auto_position;
    int fast_forward_length;
    int frame_length;
    int bits_per_sample;
    XDM_AlgBufInfo buffers;
} AacStatus;

typedef struct {
    AacStatus status;
    int unknown_176;
    int unknown_180;
    int unknown_184;
} AacExtendedStatus;

typedef struct {
    int size;
    int bytes;
} AacInArgs;

typedef struct {
    int size;
    int extended_error;
    int bytes_consumed;
} AacOutArgs;

typedef struct {
    AacOutArgs base;
    int decoding;
    int flushing;
    int error;
} AacExtendedOutArgs;

typedef struct AacState AacState;

typedef struct {
    AacState *state;
    AacConfig config;
} AacInstance;

typedef struct {
    const AacFunctions *functions;
    AacInstance instance;
    int moved;
    int saved_312;
    int saved_316;
    AacTables tables;
    const AacReservedTable *reserved_table;
    int unknown_516[5];
} AacObject;

struct AacState {
    AacConfig *config;
    int input_bytes;
    int unknown_8;
    int flushing;
    unsigned decoding;
    int unknown_20;
    int unknown_24;
    char raw_data_blocks;
    short is_adts;
    short is_adif;
    int object_type;
    int sampling_rate;
    int extension_sampling_rate;
    int error;
    int channel_configuration;
    AacBitBuffer buffer;
    AacBitBuffer *decoder_memory;
    AacDecoder *decoders[2];
    char *channel_memory;
    void *unknown_100;
    int unknown_104;
    AacBitBuffer *unknown_108;
    void *scratch;
    AacCore *core;
    int unknown_120;
    AacOverlap *overlap;
    short frame_length;
    int unknown_132;
    short unknown_136;
    int bytes_consumed;
    unsigned channels_started;
    int unknown_148;
    int unknown_152;
    char protection_absent;
    char unknown_157[7];
};

typedef struct {
    void *base;
    void *extra[2];
} AacWorkBuffers;

extern const AacParams var_8081c80c;
extern const AacFunctions var_8081c850;
extern const AacDecodeTables aac_decode_tables;
extern const AacSectionTables aac_section_tables;
extern const AacFilterbankTables aac_filterbank_tables;
extern const AacReservedTable var_8098d798;

int aac_state_size(int channels);
int aac_channel_mask(AacConfig *config);
int aac_check_handle(IALG_Handle handle);
void aac_attach_tables(AacObject *object, const IALG_MemRec *records);
void aac_detach_tables(const AacObject *object, IALG_MemRec *records);
void aac_copy_tables(IALG_MemRec *records);
int aac_check_memory(const IALG_MemRec *records);
int aac_alg_alloc(const IALG_Params *params, const AacFunctions **parent, IALG_MemRec *records);
int aac_alg_free(IALG_Handle handle, IALG_MemRec *records);
void aac_state_clear(void *memory);
int aac_control(IALG_Handle handle, int command, AacDynamicParams *params, AacStatus *status);
int aac_check_buffers(IALG_Handle handle, const XDM_BufDesc *input, const XDM_BufDesc *output);
int aac_state_open(AacState *state, AacConfig *config, const AacTables *tables, const AacReservedTable *option, int *unused);
int aac_state_move(AacState *state, AacConfig *config, const AacTables *tables, const AacReservedTable *option, int *unused);
int aac_state_start(void *handle, void *params, unsigned char *input, unsigned char *output, const AacTables *tables,
                    const AacReservedTable *option, int *unused);
int aac_state_decode(AacState *state, AacConfig *config, unsigned char *input, unsigned char *output);
void aac_list_elements(AacState *state);
int aac_next_element(AacState *state, int index, int *element, int *channels, const int *tags, int count, char *flags,
                     int max_channels);
int aac_find_header(AacState *state, unsigned char *input, int size, int unknown_40, int *consumed, const AacSectionTables *tables,
                    int unknown_44);
void aac_work_buffers(AacWorkBuffers *buffers, void *base, void *output, int channels, int max_channels);
int aac_decode_block(AacDecoder *decoder, short *frame_length, int *sampling_rate, char *channel_mode, short *channels, short *output,
                     int frame_status, int *position, AacWorkBuffers *buffers, int decoding, int *element_types, int *type,
                     int *element, AacBitBuffer *buffer, int init, int channel_count, int *element_tags, int stride, int slot,
                     int max_channels, int *program_present, AacProgramConfig *program);
void aac_core_attach(AacState *state, int channels, int *offset, int *end, int unused, const AacTables *tables, int option, int unused2,
                     int clear);

#endif
