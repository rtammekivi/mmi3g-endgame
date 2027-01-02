#include "h264_buffer_manager.h"
#include "h264_dpb.h"
#include "h264_error.h"
#include "h264_mb.h"
#include "h264_slice.h"
#include "h264_tables.h"

#define MAX_PPS 256
#define MAX_PENDING_IDS 32
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define BATCH_SIZE(n) \
    ((n) * 2880 + (n) * 416u + width * 16 + decoder->luma_stride + decoder->chroma_stride * 2 + 2715)

void h264bp_copy_block(const unsigned char *source, unsigned char *target, int width, int height, int source_stride, int target_stride);
void fn_8092e680(void);
void *memset(void *target, int value, unsigned size);

#ifndef H264_MAIN
void fn_8091d040(H264Decoder *decoder)
{
    unsigned mem_size;
    unsigned char width = (unsigned char)decoder->width_in_mbs;
    unsigned total;
    unsigned char columns = 0;

    decoder->mbs_per_batch = width;
    if (!decoder->mbs_per_batch)
        h264bp_error(41, decoder);
    decoder->mbs_per_batch = MIN(decoder->mbs_per_batch, 12);
    mem_size = ((MemoryRecord *)decoder->memory_records)[23].size;
    do {
        columns += 2;
        total = BATCH_SIZE(columns);
    } while (mem_size > total);
    columns -= 2;
    decoder->batch_columns = MIN(columns, ((unsigned char)((width + 4) >> 1) >> 1) * 2);
    if (!decoder->batch_columns)
        h264bp_error(41, decoder);
}

void fn_8091d1d8(H264Decoder *decoder)
{
    int i;
    PicOrder *prev_poc, *cur_poc;
    PictureParameterSet *pps;
    SliceHeader *slice;
    void (**fns)(void);

    pps = decoder->pps_table;
    for (i = 0; i < MAX_PPS; i++)
        pps[i].pic_parameter_set_id = -1;
    decoder->pps = NULL;
    decoder->mb_type_buffer = NULL;
    decoder->active_sps = NULL;
    decoder->slice_map = NULL;
    decoder->picture_started = 0;
    decoder->reference_marking_done = 1;
    decoder->slice_done = 1;
    slice = decoder->slice;
    decoder->picture->errors = 2;
    decoder->picture->unknown_0 = 255;
    decoder->picture->recovery_frame_num = 0xffffffffu;
    decoder->picture->frame_num = 0xffffff;
    decoder->picture->primary_pic_type = 255;
    decoder->slice_type = 255;
    decoder->mb_y = 0;
    decoder->unknown_44c = 0;
    decoder->max_poc = 0;
    decoder->mb_x = 65535;
    decoder->mb_count = 0;
    decoder->batch_chroma_stride = 32;
    decoder->poc_offset = 0;
    decoder->mbs_per_batch = 4;
    decoder->batch_luma_stride = 64;
    decoder->pcm_index = 0;
    decoder->find_start = 1;
    decoder->partial_nal.length = 0;
    decoder->partial_nal.zeros = 0;
    *decoder->partial_nal.running = 1;
    prev_poc = &decoder->previous_order;
    cur_poc = &decoder->order;
    prev_poc->pic_order_cnt_lsb = cur_poc->pic_order_cnt_lsb = 0;
    prev_poc->pic_order_cnt_msb = cur_poc->pic_order_cnt_msb = 0;
    prev_poc->delta_pic_order_cnt_bottom = cur_poc->delta_pic_order_cnt_bottom = 0;
    prev_poc->delta_pic_order_cnt[0] = cur_poc->delta_pic_order_cnt[0] = 0;
    prev_poc->delta_pic_order_cnt[1] = cur_poc->delta_pic_order_cnt[1] = 0;
    prev_poc->top_field_order_cnt = cur_poc->top_field_order_cnt = 0;
    prev_poc->bottom_field_order_cnt = cur_poc->bottom_field_order_cnt = 0;
    prev_poc->bottom_field = cur_poc->bottom_field = 0;
    prev_poc->has_mmco5 = cur_poc->has_mmco5 = 0;
    slice->has_mmco5 = 0;
    prev_poc->frame_num_offset = cur_poc->frame_num_offset = 0;
    prev_poc->unknown_1a = cur_poc->unknown_1a = 0;
    slice->frame_num = 0;
    for (i = 0; i < MAX_PENDING_IDS; i++) {
        decoder->poc_buf_id_map[i][0] = -1;
        decoder->poc_buf_id_map[i][1] = 0x7fffffff;
        decoder->poc_buf_id_map[i][2] = 0;
    }
    decoder->format.access_unit_end = 0;
    decoder->num_pending = 0;
    decoder->format.one_reference = 255;
    decoder->format.pps = NULL;
    h264bp_init_ref_bufs(decoder->dpb);
    fns = &decoder->unknown_484;
    fns[0] = fn_8092e680;
    fns[1] = (void (*)(void))h264bp_copy_block;
    pps = decoder->pps_table;
    for (i = 0; i < MAX_PPS; i++) {
        memset(pps->slice_group_map, 0, sizeof(pps->slice_group_map));
        pps->slice_group_map_ready = 1;
        pps++;
    }
    decoder->frame_type = 0;
    decoder->unknown_564 = 0;
    decoder->pic_struct = 255;
    decoder->frame_rate = -1;
    decoder->luma_crop_offset = 0;
    decoder->chroma_crop_offset = 0;
    decoder->display.ready_frame = NULL;
    decoder->display.display_from_pool = 0;
    decoder->display.frame_ready = 0;
}
#endif

void H264(init_tables)(const void **tables, void *unused, H264Decoder *decoder)
{
#ifdef H264_MAIN
    tables[0] = cabac_range_lps;
    tables[1] = cabac_trans_idx_lps;
    tables[2] = cabac_trans_idx_mps;
#endif
    tables[3] = H264_TABLE(cavlc_total_zeros_offset);
    tables[4] = H264_TABLE(cavlc_total_zeros);
    tables[5] = H264_TABLE(cavlc_run_before);
    tables[45] = H264_TABLE(luma_4x4_scan_index);
    tables[6] = H264_TABLE(cavlc_coeff_token);
    tables[7] = H264_TABLE(cavlc_coeff_token_chroma_dc);
    tables[8] = H264_TABLE(cavlc_coeff_token_offset);
    tables[9] = H264_TABLE(qp_chroma);
    tables[10] = H264_TABLE(deblock_alpha);
    tables[11] = H264_TABLE(qp_clip);
    tables[12] = H264_TABLE(deblock_beta);
    tables[13] = H264_TABLE(deblock_tc0);
#ifdef H264_MAIN
    tables[14] = var_809d52f8;
#else
    tables[14] = var_809d4bd8;
#endif
    tables[15] = H264_TABLE(sub_mb_num_parts);
    tables[16] = H264_TABLE(sub_mb_width);
    tables[17] = H264_TABLE(sub_mb_height);
    tables[18] = H264_TABLE(mb_num_parts);
    tables[19] = H264_TABLE(mb_part_width);
    tables[20] = H264_TABLE(mb_part_height);
    tables[21] = H264_TABLE(sub_mb_part_info);
#ifdef H264_MAIN
    tables[24] = var_809d5340;
#else
    tables[24] = var_809d4c20;
#endif
    tables[28] = H264_TABLE(cbp_inter);
    tables[29] = H264_TABLE(mb_part_shape);
    tables[30] = H264_TABLE(sub_mb_part_shape);
    tables[31] = H264_TABLE(sub_mb_pred_mode);
    tables[32] = H264_TABLE(mb_part_pred_mode);
    tables[33] = H264_TABLE(cbp_table);
    tables[34] = H264_TABLE(intra16x16_cbp);
    tables[35] = H264_TABLE(luma_4x4_raster_offset);
    tables[36] = H264_TABLE(luma_4x4_block_scan);
#ifdef H264_MAIN
    tables[37] = var_8085a4f8;
    tables[38] = var_8085a508;
    tables[39] = var_8085a518;
    tables[40] = luma_4x4_offset_stride_8;
#else
    tables[37] = var_8092d3a0;
    tables[38] = var_8092d3b0;
    tables[39] = var_8092d3c0;
    tables[40] = var_8092d3d0;
#endif
    tables[41] = H264_TABLE(zigzag_scan_4x4);
    tables[42] = H264_TABLE(field_scan_4x4);
    tables[43] = H264_TABLE(dequant4_coeff_zigzag);
    tables[44] = H264_TABLE(dequant4_coeff_field);
#ifdef H264_MAIN
    tables[46] = var_809d56d0;
#else
    tables[46] = var_809d4fb0;
#endif
    decoder->cavlc_tables[0] = ((const void *const *)decoder->tables)[3];
    decoder->cavlc_tables[1] = ((const void *const *)decoder->tables)[4];
    decoder->cavlc_tables[2] = ((const void *const *)decoder->tables)[5];
    decoder->cavlc_tables[3] = ((const void *const *)decoder->tables)[6];
    decoder->cavlc_tables[4] = ((const void *const *)decoder->tables)[7];
    decoder->cavlc_tables[5] = ((const void *const *)decoder->tables)[8];
#ifdef H264_MAIN
    decoder->cabac_tables[0] = ((const void *const *)decoder->tables)[0];
    decoder->cabac_tables[1] = ((const void *const *)decoder->tables)[1];
    decoder->cabac_tables[2] = ((const void *const *)decoder->tables)[2];
#endif
}

#ifdef H264_MAIN
void fn_808f821c(unsigned char **tables)
{
    tables[0] = var_808c3500;
    tables[1] = var_808c3400;
}
#else
void fn_8091d970(unsigned char **table)
{
    *table = var_809dab00;
}

#include "h264_codec.h"

#define MAX_SPS 32

typedef struct {
    int size;
    unsigned height;
    unsigned width;
    int num_frames;
    int unknown_10[4];
    int header_length;
    unsigned *header;
    int unknown_28[36];
} InitParams;

typedef struct {
    unsigned *data;
    int length;
    int unknown_8[4];
} InitHeader;

typedef struct {
    H264Decoder *decoder;
    void *unknown_c;
} HandleState;

typedef struct {
    void *fxns;
    ControlArgs *args;
    HandleState state;
} InitHandle;

int printf(const char *format, ...);
int h264bp_num_alloc(void);
int h264bp_init_state(H264Decoder *decoder);
void h264bp_abort_decode(int code, int *env);

int h264bp_init(InitHandle *handle, MemoryRecord *records, void *parent, const void *alg_params)
{
    const InitParams *params = alg_params;
    unsigned count;
    HandleState *state = &handle->state;
    unsigned i;
    volatile int status = 0;
    InitHeader header;
    H264Decoder *decoder;

    count = h264bp_num_alloc();
    for (i = 1; i < count; i++) {
        if (NULL == records[i].base)
            printf("\n*********NULL ADDRESS***********\n\0");
    }
    state->decoder = records[1].base;
    decoder = state->decoder;
    decoder->unknown_560 = ((void **)state)[1];
    decoder->error_env = records[6].base;
    status = setjmp(decoder->error_env);
    if (status > 0)
        return status;
    decoder->picture = records[2].base;
    status = 1;
    decoder->memory_records = records[4].base;
    decoder->partial_nal.running = records[5].base;
    memcpy(decoder->memory_records, records, (h264bp_bufapi_fxns.num_alloc() + 53) * 20);
    decoder->pps_table = records[7].base;
    decoder->sps = records[8].base;
    decoder->sei = records[9].base;
    decoder->display_counts = records[10].base;
    decoder->dpb = records[11].base;
    decoder->marking = records[12].base;
    memset(decoder->pps_table, 0, MAX_PPS * sizeof(PictureParameterSet));
    memset(decoder->sps, 0, MAX_SPS * sizeof(SequenceParameterSet));
    decoder->bits = records[13].base;
    decoder->bits->data = records[3].base;
    decoder->slice = records[14].base;
    decoder->poc_buf_id_map = records[15].base;
    decoder->tables = records[16].base;
    decoder->slice_group_map = records[17].base;
    *(InitParams *)&decoder->settings = *params;
    decoder->luma_stride = 0;
    decoder->chroma_stride = 0;
    decoder->dpb->decoder = decoder;
    decoder->sei->pic_struct_received = 0;
    fn_8091d1d8(decoder);
    decoder->width_in_mbs = params->width >> 4;
    fn_8091d040(decoder);
    decoder->pic_width = params->width;
    decoder->pic_height = params->height;
    (&decoder->buffers)[0] = NULL;
    h264bp_init_tables((const void **)decoder->tables, records, decoder);
    *decoder->display_counts = var_809dab00;
    decoder->bits->decoder = decoder;
    decoder->slice->decoder = decoder;
    decoder->dpb->decoder = decoder;
    if (params->header_length != 0) {
        header.data = params->header;
        header.length = params->header_length;
        decoder->nal = (NalBuffer *)&header;
        decoder->max_width = 0xffff;
        decoder->max_height = 0xffff;
        h264bp_decode_nal(decoder);
        decoder->max_height = decoder->pic_height;
        decoder->max_width = decoder->pic_width;
    } else {
        decoder->max_width = params->width;
        decoder->max_height = params->height;
    }
    if (h264bp_init_state(decoder))
        h264bp_abort_decode(47, decoder->error_env);
    return 0;
}
#endif
