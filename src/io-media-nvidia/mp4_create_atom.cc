/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Atom;

int mp4_create_track_ref_type(u32 type, Mp4Atom **out) __asm__("FUN_08218800");
int mp4_create_free_space(Mp4Atom **out) __asm__("FUN_0813a3a0");
int mp4_create_media_data(Mp4Atom **out) __asm__("FUN_082219a0");
int mp4_create_movie(Mp4Atom **out) __asm__("FUN_0821f720");
int mp4_create_movie_header(Mp4Atom **out) __asm__("FUN_0821e6e0");
int mp4_create_media_header(Mp4Atom **out) __asm__("FUN_08221140");
int mp4_create_video_media_header(Mp4Atom **out) __asm__("FUN_082182a0");
int mp4_create_sound_media_header(Mp4Atom **out) __asm__("FUN_0821b700");
int mp4_create_mpeg_media_header(Mp4Atom **out) __asm__("FUN_08222fa0");
int mp4_create_od_media_header(Mp4Atom **out) __asm__("FUN_0821e360");
int mp4_create_clock_ref_media_header(Mp4Atom **out) __asm__("FUN_0813dcc0");
int mp4_create_scene_media_header(Mp4Atom **out) __asm__("FUN_0821bcc0");
int mp4_create_hint_media_header(Mp4Atom **out) __asm__("FUN_08138ca0");
int mp4_create_sample_table(Mp4Atom **out) __asm__("FUN_0821c5c0");
int mp4_create_data_information(Mp4Atom **out) __asm__("FUN_0813cce0");
int mp4_create_data_entry_url(Mp4Atom **out) __asm__("FUN_0813d660");
int mp4_create_copyright(Mp4Atom **out) __asm__("FUN_0813da00");
int mp4_create_data_entry_urn(Mp4Atom **out) __asm__("FUN_0813d1e0");
int mp4_create_handler(Mp4Atom **out) __asm__("FUN_08139000");
int mp4_create_object_descriptor(Mp4Atom **out) __asm__("FUN_0821e480");
int mp4_create_track(Mp4Atom **out) __asm__("FUN_08219fc0");
int mp4_create_mpeg_sample_entry(Mp4Atom **out) __asm__("FUN_08222cc0");
int mp4_create_visual_sample_entry(Mp4Atom **out) __asm__("FUN_08217c80");
int mp4_create_avc_sample_entry(Mp4Atom **out) __asm__("FUN_08139520");
int mp4_create_h263_sample_entry(Mp4Atom **out) __asm__("FUN_08139b80");
int mp4_create_audio_sample_entry(Mp4Atom **out) __asm__("FUN_0813e740");
int mp4_create_amr_sample_entry(Mp4Atom **out) __asm__("FUN_0813f640");
int mp4_create_generic_sample_entry(Mp4Atom **out) __asm__("FUN_0813a0e0");
int mp4_create_edit(Mp4Atom **out) __asm__("FUN_0813b4c0");
int mp4_create_data_reference(Mp4Atom **out) __asm__("FUN_0813c540");
int mp4_create_sample_description(Mp4Atom **out) __asm__("FUN_0821d520");
int mp4_create_time_to_sample(Mp4Atom **out) __asm__("FUN_0821a8a0");
int mp4_create_composition_offset(Mp4Atom **out) __asm__("FUN_0813bea0");
int mp4_create_shadow_sync(Mp4Atom **out) __asm__("FUN_0821b920");
int mp4_create_edit_list(Mp4Atom **out) __asm__("FUN_0813a6e0");
int mp4_create_sample_to_chunk(Mp4Atom **out) __asm__("FUN_0821bde0");
int mp4_create_sample_size(Mp4Atom **out) __asm__("FUN_0821cea0");
int mp4_create_chunk_offset(Mp4Atom **out) __asm__("FUN_0813dde0");
int mp4_create_sync_sample(Mp4Atom **out) __asm__("FUN_0821b240");
int mp4_create_degradation_priority(Mp4Atom **out) __asm__("FUN_0813bbe0");
int mp4_create_chunk_large_offset(Mp4Atom **out) __asm__("FUN_0813e1c0");
int mp4_create_esd(Mp4Atom **out) __asm__("FUN_0813b960");
int mp4_create_avc_config(Mp4Atom **out) __asm__("FUN_08140260");
int mp4_create_media_information(Mp4Atom **out) __asm__("FUN_082204c0");
int mp4_create_track_header(Mp4Atom **out) __asm__("FUN_08219020");
int mp4_create_track_reference(Mp4Atom **out) __asm__("FUN_08218bc0");
int mp4_create_media(Mp4Atom **out) __asm__("FUN_08221f40");
int mp4_create_j2k_signature(Mp4Atom **out) __asm__("FUN_08137660");
int mp4_create_file_type(Mp4Atom **out) __asm__("FUN_08138060");
int mp4_create_j2k_image_header(Mp4Atom **out) __asm__("FUN_08137860");
int mp4_create_j2k_bits_per_component(Mp4Atom **out) __asm__("FUN_08138920");
int mp4_create_j2k_color(Mp4Atom **out) __asm__("FUN_08138520");
int mp4_create_j2k_header(Mp4Atom **out) __asm__("FUN_08137c00");
int mp4_create_amr_specific_info(Mp4Atom **out) __asm__("FUN_0813f340");
int mp4_create_h263_specific_info(Mp4Atom **out) __asm__("FUN_08224900");
int mp4_create_bit_rate(Mp4Atom **out) __asm__("FUN_08224f80");
int mp4_create_unknown(Mp4Atom **out) __asm__("FUN_08218580");

int mp4_create_atom(u32 type, Mp4Atom **out) __asm__("FUN_08136660");

int mp4_create_atom(u32 type, Mp4Atom **out)
{
    int err;
    Mp4Atom *atom;

    err = 0;

    switch (type) {
    case 0x68696e74:
    case 0x64706e64:
    case 0x6d706f64:
    case 0x73796e63:
        err = mp4_create_track_ref_type(type, &atom);
        break;
    case 0x66726565:
    case 0x736b6970:
        err = mp4_create_free_space(&atom);
        break;
    case 0x6d646174:
        err = mp4_create_media_data(&atom);
        break;
    case 0x6d6f6f76:
        err = mp4_create_movie(&atom);
        break;
    case 0x6d766864:
        err = mp4_create_movie_header(&atom);
        break;
    case 0x6d646864:
        err = mp4_create_media_header(&atom);
        break;
    case 0x766d6864:
        err = mp4_create_video_media_header(&atom);
        break;
    case 0x736d6864:
        err = mp4_create_sound_media_header(&atom);
        break;
    case 0x6e6d6864:
        err = mp4_create_mpeg_media_header(&atom);
        break;
    case 0x6f646864:
        err = mp4_create_od_media_header(&atom);
        break;
    case 0x63726864:
        err = mp4_create_clock_ref_media_header(&atom);
        break;
    case 0x73646864:
        err = mp4_create_scene_media_header(&atom);
        break;
    case 0x686d6864:
        err = mp4_create_hint_media_header(&atom);
        break;
    case 0x7374626c:
        err = mp4_create_sample_table(&atom);
        break;
    case 0x64696e66:
        err = mp4_create_data_information(&atom);
        break;
    case 0x75726c20:
        err = mp4_create_data_entry_url(&atom);
        break;
    case 0x63707274:
        err = mp4_create_copyright(&atom);
        break;
    case 0x75726e20:
        err = mp4_create_data_entry_urn(&atom);
        break;
    case 0x68646c72:
        err = mp4_create_handler(&atom);
        break;
    case 0x696f6473:
        err = mp4_create_object_descriptor(&atom);
        break;
    case 0x7472616b:
        err = mp4_create_track(&atom);
        break;
    case 0x6d703473:
        err = mp4_create_mpeg_sample_entry(&atom);
        break;
    case 0x6d703476:
        err = mp4_create_visual_sample_entry(&atom);
        break;
    case 0x61766331:
        err = mp4_create_avc_sample_entry(&atom);
        break;
    case 0x73323633:
        err = mp4_create_h263_sample_entry(&atom);
        break;
    case 0x6d703461:
        err = mp4_create_audio_sample_entry(&atom);
        break;
    case 0x73616d72:
    case 0x73617762:
        err = mp4_create_amr_sample_entry(&atom);
        break;
    case 0x21676e72:
        err = mp4_create_generic_sample_entry(&atom);
        break;
    case 0x65647473:
        err = mp4_create_edit(&atom);
        break;
    case 0x64726566:
        err = mp4_create_data_reference(&atom);
        break;
    case 0x73747364:
        err = mp4_create_sample_description(&atom);
        break;
    case 0x73747473:
        err = mp4_create_time_to_sample(&atom);
        break;
    case 0x63747473:
        err = mp4_create_composition_offset(&atom);
        break;
    case 0x73747368:
        err = mp4_create_shadow_sync(&atom);
        break;
    case 0x656c7374:
        err = mp4_create_edit_list(&atom);
        break;
    case 0x73747363:
        err = mp4_create_sample_to_chunk(&atom);
        break;
    case 0x7374737a:
        err = mp4_create_sample_size(&atom);
        break;
    case 0x7374636f:
        err = mp4_create_chunk_offset(&atom);
        break;
    case 0x73747373:
        err = mp4_create_sync_sample(&atom);
        break;
    case 0x73746470:
        err = mp4_create_degradation_priority(&atom);
        break;
    case 0x636f3634:
        err = mp4_create_chunk_large_offset(&atom);
        break;
    case 0x65736473:
        err = mp4_create_esd(&atom);
        break;
    case 0x61766343:
        err = mp4_create_avc_config(&atom);
        break;
    case 0x6d696e66:
        err = mp4_create_media_information(&atom);
        break;
    case 0x746b6864:
        err = mp4_create_track_header(&atom);
        break;
    case 0x74726566:
        err = mp4_create_track_reference(&atom);
        break;
    case 0x6d646961:
        err = mp4_create_media(&atom);
        break;
    case 0x6a502020:
        err = mp4_create_j2k_signature(&atom);
        break;
    case 0x66747970:
        err = mp4_create_file_type(&atom);
        break;
    case 0x69686472:
        err = mp4_create_j2k_image_header(&atom);
        break;
    case 0x62706363:
        err = mp4_create_j2k_bits_per_component(&atom);
        break;
    case 0x636f6c72:
        err = mp4_create_j2k_color(&atom);
        break;
    case 0x6a703268:
        err = mp4_create_j2k_header(&atom);
        break;
    case 0x64616d72:
        err = mp4_create_amr_specific_info(&atom);
        break;
    case 0x64323633:
        err = mp4_create_h263_specific_info(&atom);
        break;
    case 0x62697472:
        err = mp4_create_bit_rate(&atom);
        break;
    case 0x75647461:
        err = mp4_create_unknown(&atom);
        break;
    default:
        err = mp4_create_unknown(&atom);
        break;
    }
    if (err == 0)
        *out = atom;
    return err;
}
