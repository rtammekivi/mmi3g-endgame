#include <unistd.h>
#include "mmeint.h"

struct conf_strval {
    int val;
    const char *name;
};

void *xml_open_document(const char *fname);
void xml_close_document(void *doc);
void *xml_find_node(void *node, const char *path);
void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
int xml_get_node_value_int(void *node, const char *name, int *value);
int xml_get_node_value_uint64(void *node, const char *name, uint64_t *value);
int xml_get_node_value_string(void *node, const char *name, char *buf, int *len);
int xml_get_node_attr_value_int(void *node, const char *attr, int *value);
int xml_get_node_attr_value_string(void *node, const char *attr, char *buf, unsigned *len);
void *ixmlNode_getAttributes(void *node);
void *ixmlNamedNodeMap_getNamedItem(void *map, const char *name);
const char *ixmlNode_getNodeValue(void *node);
const char *ixmlNode_getNodeName(void *node);
int sync_setup_skip_file(const char *pattern);
int browse_setup_skip_file(const char *pattern);
int purgeable_init(void *node);
int mme_util_init_extensions(void);
int conf_get_attr_str(const char *path, const char *attr, char *buf, int size);
int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def);
int conf_get_int32_from_element(void *el, const char *path, int *out, int def);
int conf_get_int32(const char *path, int *out, int def);
int conf_get_int32_from_strings_from_element(void *el, const char *path, int *out, struct conf_strval *tab, int def);
int conf_get_int32_from_strings(const char *path, int *out, struct conf_strval *tab, int def);
int conf_get_uint64_from_element(void *el, const char *path, uint64_t *out, uint64_t def);
int conf_get_uint64(const char *path, uint64_t *out, uint64_t def);
int conf_get_str_from_element(void *el, const char *path, char *buf, int size, const char *def);
int conf_get_str_len_from_element(void *el, const char *path);
int conf_get_str(const char *path, char *buf, int size, const char *def);
int conf_get_str_from_element_attr(void *el, const char *path, const char *attr, char *buf, int size, const char *def);

extern char _mmedb[];
extern char _setname[];
extern char option_external_char_convert_dll[];
extern char mediacopier_dstfolder[];
extern char mediacopier_dstfilename[];

int prune_max_mediastores = 0;
int prune_max_avail_msid = 0;
int prune_max_dbbytes = 0;
int prune_db_syncinterval = 0;
char prune_on_ejection_enabled = 0;
int option_sync_buffer = 50;
int option_sync_max_recurse = 8;
int max_sync_threads = 8;
char auto_sync = 1;
char option_force_accurate_after_full_sync = 0;
char option_unknown_titles_null = 1;
int sync_prio = 0;
int max_controlcontexts = 10;
int consecutive_play_errors_before_stop = 5;
char sync_folder_events_enabled = 0;
int max_folder_items = 0;
char cd_changer_internal = 0;
char cd_changer_external = 0;
int play_at_end_of_seek = 0;
int mediacopier_mode = 0;
uint64_t mediacopier_dstmsid = 1;
uint64_t mediacopier_encodeformatid = 2;
char mediacopier_preserve_path = 0;
char mediacopier_file_overwrite = 0;
char mediacopier_ignore_nonaccurate = 0;
char *mmedb = _mmedb;
char *setname = _setname;
char start_dev_detection = 1;
int pathmonitor_prio = 0;
uint64_t database_timeout_ms = 0;
char prequeueing_enabled = 1;
unsigned maximum_playlist_lines = 5000;
int trksessionview_writesize = 1000;
unsigned short metadata_string_max_artist = 1024;
unsigned short metadata_string_max_album = 1024;
unsigned short metadata_string_max_genre = 1024;
unsigned short metadata_string_max_composer = 1024;
unsigned short metadata_string_max_category = 1024;
unsigned short metadata_string_max_title = 1024;
unsigned short metadata_string_max_conductor = 1024;
unsigned short metadata_string_max_soloist = 1024;
unsigned short metadata_string_max_ensemble = 1024;
unsigned short metadata_string_max_opus = 1024;
unsigned short metadata_string_max_description = 1024;
int option_delay_after_sync_merge_ms = 0;
int option_delay_after_trksessionview_write_ms = 0;
char option_update_library_from_nowplaying = 0;
char trksessionview_autowrite = 1;
char option_copy_update_metadata = 1;
char option_undocumented_disable_play_file_and_device_fid = 0;
char option_undocumented_playlistdata_no_duplicate_fids = 0;
char option_pass2_sets_last_sync = 1;
char io_unblock_handling = 0;
char mme_conf_device_removal_saves_state = 1;
char option_skip_unplayable = 0;

static char *sync_mask = NULL;
static char *browse_mask = NULL;
static void *conf_doc = NULL;
static void *conf_root = NULL;
const char *def_config_fname = "/etc/mme.conf";

static struct conf_strval conf_seek_strings[] = {
    { 0, "seek" },
    { 1, "play" },
    { 0, NULL },
};

static struct conf_strval conf_copy_strings[] = {
    { 0, "background" },
    { 1, "priority" },
    { 0, NULL },
};

static struct conf_strval conf_bool_strings[] = {
    { 0, "off" },
    { 0, "disabled" },
    { 0, "false" },
    { 0, "no" },
    { 1, "on" },
    { 1, "enabled" },
    { 1, "true" },
    { 1, "yes" },
    { 0, NULL },
};

static int conf_metadata_string_maximums(void);

int get_config_file(const char *fname, const char **out)
{
    if (fname == NULL) {
        if (eaccess(def_config_fname, R_OK) == 0)
            *out = def_config_fname;
        else
            *out = NULL;
    } else {
        if (eaccess(fname, R_OK) != 0)
            return -1;
        *out = fname;
    }
    return 0;
}

int conf_init(const char *fname)
{
    int rc = -1;
    const char *cfg = NULL;
    void *el;
    int len;

    option_external_char_convert_dll[0] = 0;
    if (conf_doc != NULL) {
        if (verbose >= 0)
            MME_LOG(3, "conf_init", 237, 0, "Configuration already loaded.");
        return 0;
    }
    if (get_config_file(fname, &cfg) == -1) {
        MME_LOG(2, "conf_init", 243, 0, "Invalid configuration file \"%s\": %s (%d).", fname ? fname : "", strerror(errno), errno);
        return -1;
    }
    if (cfg != NULL) {
        MME_VLOG(0, 5, "conf_init", 249, 1, "Attempting to load configuration from \"%s\".", cfg);
        while ((conf_doc = xml_open_document(cfg)) != NULL) {
            conf_root = xml_find_node(conf_doc, "Configuration");
            if (conf_root == NULL) {
                MME_LOG(2, "conf_init", 264, 0, "Failed to find configuration element in \"%s\".", fname);
                break;
            }
            if (conf_get_bool_from_attr("UndocumentedDisablePlayFileAndDeviceFid", "enabled", &option_undocumented_disable_play_file_and_device_fid, 0) == -1) {
                MME_LOG(2, "conf_init", 270, 0, "Failed to get UndocumentedDisablePlayFileAndDeviceFid setting.");
                break;
            }
            if (conf_get_int32("ControlContext/Maximum", &max_controlcontexts, 10) == -1) {
                MME_LOG(2, "conf_init", 277, 0, "Failed to set maximum control contexts.");
                break;
            }
            if (conf_get_bool_from_attr("ControlContext/Unblock", "enabled", &io_unblock_handling, 0) == -1) {
                MME_LOG(2, "conf_init", 283, 0, "Failed to get unblock setting.");
                break;
            }
            if (conf_get_int32("Playback/ConsecutivePlayErrorsBeforeStop", &consecutive_play_errors_before_stop, 5) == -1) {
                MME_LOG(2, "conf_init", 292, 0, "Failed to set the number of consecutive play errors before stopping");
                break;
            }
            if (conf_get_bool_from_attr("Playback/DeviceRemovalSavesState", "enabled", &mme_conf_device_removal_saves_state, 1) == -1) {
                MME_LOG(2, "conf_init", 299, 0, "Failed to get auto-save on device removal setting.");
                break;
            }
            if (conf_get_bool_from_attr("Playback/SkipUnplayable", "enabled", &option_skip_unplayable, 0) == -1) {
                MME_LOG(2, "conf_init", 305, 0, "Failed to get SkipUnplayable configuration setting");
                break;
            }
            if (conf_get_str("Database/Mountpath", mmedb, 256, "/dev/qdb/mme") == -1) {
                MME_LOG(2, "conf_init", 312, 0, "Failed to get database mountpath.");
                break;
            }
            if (conf_get_uint64("Database/Timeout", &database_timeout_ms, 0) == -1) {
                MME_LOG(2, "conf_init", 327, 0, "Failed to get the database timeout value.");
                break;
            }
            if (database_timeout_ms == 0)
                database_timeout_ms = 0x7fffffff;
            el = conf_get_element("Database");
            if (el != NULL && conf_get_str_from_element_attr(el, "CharacterEncodingConverter", "dll", option_external_char_convert_dll, 256, "") == -1) {
                MME_LOG(2, "conf_init", 340, 0, "Failed to get the CharacterEncodingConverter value");
                break;
            }
            el = conf_get_element("Database/Synchronization");
            if (el != NULL) {
                MME_VLOG(1, 5, "conf_init", 349, 2, "\"Database/Synchronization\" configuration.");
                if (conf_get_bool_from_element_attr(el, "Automatic", "enabled", &auto_sync, 1) == -1) {
                    MME_LOG(2, "conf_init", 355, 0, "Failed to get synchronization mode.");
                    break;
                }
                if (!auto_sync)
                    MME_VLOG(0, 5, "conf_init", 359, 1, "Automatic synchronization disabled.");
                if (conf_get_int32_from_element(el, "Priority", &sync_prio, 0) == -1) {
                    MME_LOG(2, "conf_init", 366, 0, "Failed to get synchronization thread priority.");
                    break;
                }
                if (sync_prio != 0 && (sync_prio < 2 || sync_prio > 255)) {
                    MME_VLOG(-1, 5, "conf_init", 371, 0, "Sychronization Priority in config file %d invalid, falling back to default.", sync_prio);
                    sync_prio = 0;
                }
                if (conf_get_int32_from_element(el, "DelayAfterMerge", &option_delay_after_sync_merge_ms, 0) == -1) {
                    MME_LOG(2, "conf_init", 379, 0, "Failed to get DelayAfterMerge value.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "DeviceDetection", "enabled", &start_dev_detection, 1) == -1) {
                    MME_LOG(2, "conf_init", 388, 0, "Failed to get control for start of device detection.");
                    break;
                }
                if (!start_dev_detection)
                    MME_VLOG(0, 5, "conf_init", 392, 1, "Device detection disabled.");
                if (conf_get_bool_from_element_attr(el, "UpdateLibraryFromNowplaying", "enabled", &option_update_library_from_nowplaying, 0) == -1) {
                    MME_LOG(2, "conf_init", 399, 0, "Failed to get configuration for UpdateLibraryFromNowplaying");
                    break;
                }
                if (conf_get_int32_from_element(el, "MonitorPriority", &pathmonitor_prio, 0) == -1) {
                    MME_LOG(2, "conf_init", 408, 0, "Failed to get device detection thread priority.");
                    break;
                }
                if (pathmonitor_prio != 0 && (pathmonitor_prio < 2 || pathmonitor_prio > 255)) {
                    MME_VLOG(-1, 5, "conf_init", 415, 0, "Monitor Priority in config file %d invalid, falling back to default.", pathmonitor_prio);
                    pathmonitor_prio = 0;
                }
                if (conf_get_int32_from_element(el, "MaxThreads", &max_sync_threads, 8) == -1) {
                    MME_LOG(2, "conf_init", 424, 0, "Failed to get maximum number of sync threads.");
                    break;
                }
                if (conf_get_int32_from_element(el, "MaxRecursionDepth", &option_sync_max_recurse, 8) == -1) {
                    MME_LOG(2, "conf_init", 431, 0, "Failed to get maximum sync recursion depth.");
                    break;
                }
                if (conf_get_int32_from_element(el, "MaxSyncBuffers", &option_sync_buffer, 50) == -1) {
                    MME_LOG(2, "conf_init", 438, 0, "Failed to get number of sync buffers.");
                    break;
                }
                len = conf_get_str_len_from_element(el, "SyncFileMask");
                if (len >= 0) {
                    sync_mask = calloc(1, len + 1);
                    if (conf_get_str_from_element(el, "SyncFileMask", sync_mask, len + 1, 0) == -1) {
                        MME_LOG(2, "conf_init", 448, 0, "Failed to get SyncFileMask.");
                        break;
                    }
                    sync_mask[len] = 0;
                    rc = sync_setup_skip_file(sync_mask);
                    if (rc == -1) {
                        MME_LOG(2, "conf_init", 454, 0, "Failed to initialize SyncFileMask.");
                        break;
                    }
                }
                if (conf_get_bool_from_element_attr(el, "UnknownTitlesNull", "enabled", &option_unknown_titles_null, 1) == -1) {
                    MME_LOG(2, "conf_init", 465, 0, "Failed to get null titles control.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "Events", "folder", &sync_folder_events_enabled, 0) == -1) {
                    MME_LOG(2, "conf_init", 474, 0, "Failed to get sync folder events control.");
                    break;
                }
                if (conf_get_int32_from_element(el, "MaxFolderItems", &max_folder_items, 0) == -1) {
                    MME_LOG(2, "conf_init", 479, 0, "Failed to get MaxFolderItems value.");
                    break;
                }
                if (max_folder_items == 0)
                    max_folder_items = -1;
                else
                    max_folder_items += 2;
                conf_get_bool_from_element_attr(el, "PassTwoSetsLastSync", "enabled", &option_pass2_sets_last_sync, 1);
                conf_get_bool_from_element_attr(el, "ForceAccurateAfterFullSync", "enabled", &option_force_accurate_after_full_sync, 0);
            }
            conf_metadata_string_maximums();
            el = conf_get_element("Browse");
            if (el != NULL) {
                len = conf_get_str_len_from_element(el, "FileMask");
                if (len >= 0) {
                    browse_mask = calloc(1, len + 1);
                    if (conf_get_str_from_element(el, "FileMask", browse_mask, len + 1, 0) == -1) {
                        MME_LOG(2, "conf_init", 518, 0, "Failed to get Browse/FileMask.");
                        break;
                    }
                    browse_mask[len] = 0;
                    rc = browse_setup_skip_file(browse_mask);
                    if (rc == -1) {
                        MME_LOG(2, "conf_init", 524, 0, "Failed to initialize Browse/FileMask.");
                        break;
                    }
                }
            }
            el = conf_get_element("Database/Synchronization/PLSS");
            if (el != NULL) {
                MME_VLOG(1, 5, "conf_init", 536, 2, "\"Database/Synchronization/PLSS\" configuration.");
                if (conf_get_int32_from_element(el, "MaxLines", &maximum_playlist_lines, 5000) == -1) {
                    MME_LOG(2, "conf_init", 543, 0, "Failed to get the maxium number of playlist lines.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "UndocumentedDisableDuplicatePlaylistdataFids", "enabled", &option_undocumented_playlistdata_no_duplicate_fids, 0) == -1) {
                    MME_LOG(2, "conf_init", 553, 0, "Failed to playlistdata duplicate fid setting");
                    break;
                }
            }
            el = conf_get_element("Database/Prune");
            if (el != NULL) {
                MME_VLOG(1, 5, "conf_init", 562, 2, "\"Database/Prune\" configuration.");
                if (conf_get_int32_from_element(el, "MaxMediastores", &prune_max_mediastores, 0) == -1) {
                    MME_LOG(2, "conf_init", 567, 0, "Failed to get maximum number of media stores.");
                    break;
                }
                if (conf_get_int32_from_element(el, "MaxAvailableMediastores", &prune_max_avail_msid, 0) == -1) {
                    MME_LOG(2, "conf_init", 575, 0, "Failed to get maximum number of available media stores.");
                    break;
                }
                if (conf_get_int32_from_element(el, "MaxDatabaseSize", &prune_max_dbbytes, 0) == -1) {
                    MME_LOG(2, "conf_init", 582, 0, "Failed to get maximum database size.");
                    break;
                }
                prune_max_dbbytes *= 1024;
                if (conf_get_int32_from_element(el, "SyncInterval", &prune_db_syncinterval, 0) == -1) {
                    MME_LOG(2, "conf_init", 593, 0, "Failed to get sync interval for pruning.");
                    break;
                }
            }
            if (conf_get_bool_from_element_attr(el, "WhenUnavailable", "OnEject", &prune_on_ejection_enabled, 0) == -1) {
                MME_LOG(2, "conf_init", 604, 0, "Failed to get prune on ejection setting.");
                break;
            }
            el = conf_get_element("Database/Prune/WhenUnavailable");
            if (el != NULL && purgeable_init(el) == -1)
                break;
            if (conf_get_bool_from_attr("Devices/InternalChanger", "enabled", &cd_changer_internal, 0) == -1) {
                MME_LOG(2, "conf_init", 619, 0, "Failed to get internal device changer setting.");
                break;
            }
            if (conf_get_bool_from_attr("Devices/ExternalChanger", "enabled", &cd_changer_external, 0) == -1) {
                MME_LOG(2, "conf_init", 626, 0, "Failed to get external device changer setting.");
                break;
            }
            el = conf_get_element("Copying");
            if (el != NULL) {
                MME_VLOG(1, 5, "conf_init", 634, 2, "\"Copying\" configuration.");
                if (conf_get_int32_from_strings_from_element(el, "Mode", &mediacopier_mode, conf_copy_strings, 0) == -1) {
                    MME_LOG(2, "conf_init", 641, 0, "Failed to get copying mode.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "UpdateMetadata", "enabled", &option_copy_update_metadata, 1) == -1) {
                    MME_LOG(2, "conf_init", 651, 0, "Failed to get null titles control.");
                    break;
                }
                if (conf_get_uint64_from_element(el, "Destination/MSID", &mediacopier_dstmsid, 1) == -1) {
                    MME_LOG(2, "conf_init", 660, 0, "Failed to get copying destination media store ID.");
                    break;
                }
                if (conf_get_str_from_element(el, "Destination/Folder", mediacopier_dstfolder, 4000, "/ripped/$ARTIST/$ALBUM/") == -1) {
                    MME_LOG(2, "conf_init", 668, 0, "Failed to get copying destination folder name.");
                    break;
                }
                if (conf_get_str_from_element(el, "Destination/Filename", mediacopier_dstfilename, 4000, "$0TRACK-$TITLE(date=$DATESTAMP,time=$TIMESTAMP,srcfid=$SRCFID)") == -1) {
                    MME_LOG(2, "conf_init", 676, 0, "Failed to get copying destination file name.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "Destination/PreservePath", "enabled", &mediacopier_preserve_path, 0) == -1) {
                    MME_LOG(2, "conf_init", 683, 0, "Failed to get copy preserve path setting.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "Destination/FileOverwrite", "enabled", &mediacopier_file_overwrite, 0) == -1) {
                    MME_LOG(2, "conf_init", 690, 0, "Failed to get copy file overwrite setting.");
                    break;
                }
                if (conf_get_bool_from_element_attr(el, "Destination/IgnoreNonAccurate", "enabled", &mediacopier_ignore_nonaccurate, 0) == -1) {
                    MME_LOG(2, "conf_init", 697, 0, "Failed to get copy ignore nonaccurate setting.");
                    break;
                }
                if (conf_get_uint64_from_element(el, "Encoding/ENCODEFORMATID", &mediacopier_encodeformatid, 2) == -1) {
                    MME_LOG(2, "conf_init", 704, 0, "Failed to get copying ENCODEFORMATID value.");
                    break;
                }
            }
            if (conf_get_int32("Playback/TrksessionViewWriteSize", &trksessionview_writesize, 1000) == -1) {
                MME_LOG(2, "conf_init", 713, 0, "Failed to get the trksessionview chunk size.");
                break;
            }
            if (conf_get_int32("Playback/TrksessionViewDelayAfterWrite", &option_delay_after_trksessionview_write_ms, 0) == -1) {
                MME_LOG(2, "conf_init", 720, 0, "Failed to get the TrksessionViewDelayAfterWrite value.");
                break;
            }
            if (conf_get_bool_from_element_attr(conf_root, "Playback/TrksessionViewAutoWrite", "enabled", &trksessionview_autowrite, 1) == -1) {
                MME_LOG(2, "conf_init", 728, 0, "Failed to get trksessionview autowrite option.");
                break;
            }
            if (conf_get_int32_from_strings("Playback/AtEndOfSeek", &play_at_end_of_seek, conf_seek_strings, 0) == -1) {
                MME_LOG(2, "conf_init", 737, 0, "Failed to get play at end of seek control.");
                break;
            }
            if (conf_get_bool_from_element_attr(conf_root, "Playback/PreQueueing", "enabled", &prequeueing_enabled, 1) == -1) {
                MME_LOG(2, "conf_init", 745, 0, "Failed to get prequeueing control.");
                break;
            }
            rc = mme_util_init_extensions();
            if (rc != 0) {
                MME_LOG(2, "conf_init", 754, 0, "Failed to configure extensions!");
                break;
            }
            rc = 0;
            break;
        }
    } else {
        MME_VLOG(0, 5, "conf_init", 768, 1, "No configuration found; using internal defaults.");
        strcpy(mmedb, "/dev/qdb/mme");
        strcpy(mediacopier_dstfolder, "/ripped/$ARTIST/$ALBUM/");
        strcpy(mediacopier_dstfilename, "$0TRACK-$TITLE(date=$DATESTAMP,time=$TIMESTAMP,srcfid=$SRCFID)");
        strcpy(setname, "mme");
        if (database_timeout_ms == 0)
            database_timeout_ms = 0x7fffffff;
        rc = 0;
    }
    return rc;
}

static int conf_metadata_string_maximums(void)
{
    void *node;
    const char *name;
    char field[40];
    int max;
    unsigned len;

    node = conf_get_element("Database/Synchronization/MetadataStringMaximums");
    if (node == NULL) {
        MME_VLOG(0, 3, "conf_metadata_string_maximums", 799, 1, "No configuration element found for Database/Synchronization/MetadataStringMaximums");
        return 0;
    }
    for (node = xml_get_child(node); node != NULL; node = xml_get_next_sibling(node)) {
        name = ixmlNode_getNodeName(node);
        if (name == NULL || strcmp(name, "metadatastring") != 0) {
            MME_VLOG(0, 3, "conf_metadata_string_maximums", 809, 1, "Invalid configuration element found for MetadataStringMaximums: %s", name ? name : "NULL");
        } else if (xml_get_node_attr_value_int(node, "maximum", &max) != 0) {
            MME_VLOG(0, 3, "conf_metadata_string_maximums", 816, 1, "Invalid maximum specified in MetadataStringMaximums");
        } else {
            len = sizeof field;
            field[0] = 0;
            if (xml_get_node_attr_value_string(node, "field", field, &len) != 0 || len > sizeof field) {
                MME_VLOG(0, 3, "conf_metadata_string_maximums", 827, 1, "Invalid field (%s) specified in MetadataStringMaximums", field);
            } else if (strncmp(field, "artist", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 834, 2, "MetadataStringMaximums/artist = %u", max);
                metadata_string_max_artist = max;
            } else if (strncmp(field, "album", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 838, 2, "MetadataStringMaximums/album = %u", max);
                metadata_string_max_album = max;
            } else if (strncmp(field, "genre", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 842, 2, "MetadataStringMaximums/genre = %u", max);
                metadata_string_max_genre = max;
            } else if (strncmp(field, "composer", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 846, 2, "MetadataStringMaximums/composer = %u", max);
                metadata_string_max_composer = max;
            } else if (strncmp(field, "category", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 850, 2, "MetadataStringMaximums/category = %u", max);
                metadata_string_max_category = max;
            } else if (strncmp(field, "title", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 854, 2, "MetadataStringMaximums/title = %u", max);
                metadata_string_max_title = max;
            } else if (strncmp(field, "conductor", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 858, 2, "MetadataStringMaximums/conductor = %u", max);
                metadata_string_max_conductor = max;
            } else if (strncmp(field, "soloist", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 862, 2, "MetadataStringMaximums/soloist = %u", max);
                metadata_string_max_soloist = max;
            } else if (strncmp(field, "ensemble", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 866, 2, "MetadataStringMaximums/ensemble = %u", max);
                metadata_string_max_ensemble = max;
            } else if (strncmp(field, "opus", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 870, 2, "MetadataStringMaximums/opus = %u", max);
                metadata_string_max_opus = max;
            } else if (strncmp(field, "description", len) == 0) {
                MME_VLOG(1, 5, "conf_metadata_string_maximums", 874, 2, "MetadataStringMaximums/description = %u", max);
                metadata_string_max_description = max;
            } else
                MME_VLOG(0, 3, "conf_metadata_string_maximums", 879, 1, "Unknown field (%s) specified in MetadataStringMaximums", field);
        }
    }
    return 0;
}

void conf_deinit(void)
{
    xml_close_document(conf_doc);
    conf_doc = NULL;
    conf_root = NULL;
}

void *conf_get_element(const char *path)
{
    return xml_find_node(conf_root, path);
}

int conf_get_attr_str(const char *path, const char *attr, char *buf, int size)
{
    void *node;
    const char *val;

    if (path == NULL || attr == NULL) {
        errno = EINVAL;
        return -1;
    }
    if ((node = xml_find_node(conf_root, path)) == NULL)
        return -1;
    if ((node = ixmlNode_getAttributes(node)) == NULL)
        return -1;
    if ((node = ixmlNamedNodeMap_getNamedItem(node, attr)) == NULL)
        return -1;
    if ((val = ixmlNode_getNodeValue(node)) == NULL)
        return -1;
    if (buf != NULL && size != 0) {
        strncpy(buf, val, size - 1);
        buf[size - 1] = 0;
    }
    return 0;
}

int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def)
{
    char buf[128];
    int i;

    if (out == NULL)
        return -1;
    if (conf_get_attr_str(path, attr, buf, sizeof buf) == 0) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, buf) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_attr", 957, 2, "\"%s\" attribute \"%s\" set %s (%s).", path, attr, *out ? "true" : "false", buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_attr", 968, 2, "\"%s\" attribute \"%s\" set %s (default).", path, attr, def ? "true" : "false");
    *out = def;
    return 0;
}

int conf_get_int32_from_element(void *el, const char *path, int *out, int def)
{
    if (out == NULL)
        return -1;
    if (xml_get_node_value_int(xml_find_node(el, path), NULL, out) == 0) {
        MME_VLOG(1, 5, "conf_get_int32_from_element", 987, 2, "\"%s\" set to %d.", path, *out);
    } else {
        MME_VLOG(1, 3, "conf_get_int32_from_element", 990, 2, "\"%s\" set to %d (default).", path, def);
        *out = def;
    }
    return 0;
}

int conf_get_int32(const char *path, int *out, int def)
{
    return conf_get_int32_from_element(conf_root, path, out, def);
}

int conf_get_int32_from_strings_from_element(void *el, const char *path, int *out, struct conf_strval *tab, int def)
{
    char buf[128];
    int len = sizeof buf;
    int i;

    if (path == NULL || out == NULL || tab == NULL)
        return -1;
    if (xml_get_node_value_string(xml_find_node(el, path), NULL, buf, &len) == 0) {
        for (i = 0; tab[i].name != NULL; i++) {
            if (strcmp(tab[i].name, buf) == 0) {
                *out = tab[i].val;
                MME_VLOG(1, 5, "conf_get_int32_from_strings_from_element", 1028, 2, "\"%s\" set to %d (%s).", path, *out, buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_int32_from_strings_from_element", 1038, 2, "\"%s\" set to %d (default).", path, def);
    *out = def;
    return 0;
}

int conf_get_int32_from_strings(const char *path, int *out, struct conf_strval *tab, int def)
{
    return conf_get_int32_from_strings_from_element(conf_root, path, out, tab, def);
}

int conf_get_bool_from_element(void *el, const char *path, char *out, char def)
{
    char buf[128];
    int len = sizeof buf;
    int i;

    if (path == NULL || out == NULL)
        return -1;
    if (xml_get_node_value_string(xml_find_node(el, path), NULL, buf, &len) == 0) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, buf) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_element", 1076, 2, "\"%s\" set %s (%s).", path, *out ? "true" : "false", buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_element", 1086, 2, "\"%s\" set %s (default).", path, def ? "true" : "false");
    *out = def;
    return 0;
}

int conf_get_bool(const char *path, char *out, char def)
{
    return conf_get_bool_from_element(conf_root, path, out, def);
}

int conf_get_uint64_from_element(void *el, const char *path, uint64_t *out, uint64_t def)
{
    if (out == NULL) {
        errno = EINVAL;
        return -1;
    }
    if (xml_get_node_value_uint64(xml_find_node(el, path), NULL, out) == 0) {
        MME_VLOG(1, 5, "conf_get_uint64_from_element", 1111, 2, "\"%s\" set to %llu.", path, *out);
    } else {
        MME_VLOG(1, 3, "conf_get_uint64_from_element", 1114, 2, "\"%s\" set to %llu (default).", path, def);
        *out = def;
    }
    return 0;
}

int conf_get_uint64(const char *path, uint64_t *out, uint64_t def)
{
    return conf_get_uint64_from_element(conf_root, path, out, def);
}

int conf_get_str_from_element(void *el, const char *path, char *buf, int size, const char *def)
{
    void *node;
    int rc = 0;

    node = xml_find_node(el, path);
    if (buf != NULL && size != 0) {
        if (xml_get_node_value_string(node, NULL, buf, &size) == 0) {
            MME_VLOG(1, 5, "conf_get_str_from_element", 1138, 2, "\"%s\" set to \"%s\".", path, buf);
        } else if (def != NULL) {
            MME_VLOG(1, 3, "conf_get_str_from_element", 1141, 2, "\"%s\" set to \"%s\" (default).", path, def);
            strncpy(buf, def, size - 1);
            buf[size - 1] = 0;
        } else {
            MME_VLOG(0, 3, "conf_get_str_from_element", 1145, 1, "\"%s\" has no configuration and no default.", path);
            rc = -1;
        }
    }
    return rc;
}

int conf_get_str_len_from_element(void *el, const char *path)
{
    void *node;
    int len = 0;
    int rc;

    node = xml_find_node(el, path);
    if (node == NULL)
        return -1;
    rc = xml_get_node_value_string(node, NULL, NULL, &len);
    if (rc == 0)
        rc = len;
    return rc;
}

int conf_get_str(const char *path, char *buf, int size, const char *def)
{
    return conf_get_str_from_element(conf_root, path, buf, size, def);
}

int conf_get_bool_from_element_attr(void *el, const char *path, const char *attr, char *out, char def)
{
    void *node;
    const char *val;
    int i;

    if (out == NULL) {
        errno = EINVAL;
        return -1;
    }
    if ((node = xml_find_node(el, path)) != NULL
        && (node = ixmlNode_getAttributes(node)) != NULL
        && (node = ixmlNamedNodeMap_getNamedItem(node, attr)) != NULL
        && (val = ixmlNode_getNodeValue(node)) != NULL) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, val) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_element_attr", 1214, 2, "\"%s\" attribute \"%s\" set %s (%s).", path, attr, *out ? "true" : "false", val);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_element_attr", 1228, 2, "\"%s\" attribute \"%s\" set %s (default).", path, attr, def ? "true" : "false");
    *out = def;
    return 0;
}

int conf_get_str_from_element_attr(void *el, const char *path, const char *attr, char *buf, int size, const char *def)
{
    void *node;
    const char *val;
    int rc = -1;

    if (el == NULL) {
        errno = EINVAL;
        return rc;
    }
    if ((node = xml_find_node(el, path)) != NULL
        && (node = ixmlNode_getAttributes(node)) != NULL
        && (node = ixmlNamedNodeMap_getNamedItem(node, attr)) != NULL
        && (val = ixmlNode_getNodeValue(node)) != NULL) {
        if (size != 0 && buf != NULL) {
            strncpy(buf, val, size - 1);
            buf[size - 1] = 0;
            MME_VLOG(1, 5, "conf_get_str_from_element_attr", 1262, 2, "\"%s\" attribute \"%s\" set to \"%s\".", path, attr, buf);
        }
        return 0;
    } else if (size != 0 && buf != NULL) {
        if (def != NULL) {
            strncpy(buf, def, size - 1);
            buf[size - 1] = 0;
            MME_VLOG(1, 3, "conf_get_str_from_element_attr", 1280, 2, "\"%s\" attribute \"%s\" set to \"%s\" (default).", path, attr, buf);
            rc = 0;
        } else
            MME_VLOG(1, 3, "conf_get_str_from_element_attr", 1284, 2, "\"%s\" attribute \"%s\" not set.", path, attr);
    }
    return rc;
}

int conf_get_int_from_element_attr(void *el, const char *path, const char *attr, int *out, int def)
{
    void *node;

    node = xml_find_node(el, path);
    if (node != NULL && xml_get_node_attr_value_int(node, attr, out) == 0) {
        MME_VLOG(1, 5, "conf_get_int_from_element_attr", 1303, 2, "\"%s %s\" set to %d.", path, attr, *out);
        return 0;
    }
    *out = def;
    MME_VLOG(1, 3, "conf_get_int_from_element_attr", 1310, 2, "\"%s %s\" set to %d (default).", path, attr, def);
    return 0;
}
