/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.av.AVContent;

public class AVStorage {
    static final int DEFAULT_ACTIVE_SOURCE = 1;
    static final int DEFAULT_VIDEO_FORMAT = 2;
    static final int DEFAULT_AV_NORM = AVContent.REGION_JAPAN ? 2 : 1;
    private static final int[] ADDRESS_AV_ROOT = StorageUtils.append(MediaStorage.ROOT_NODE_CONTENT, 6);
    private static final int[] ADDRESS_ACTIVE_AV_SOURCE = StorageUtils.append(ADDRESS_AV_ROOT, 0);
    private static final int[] ADDRESS_AV1_NORM = StorageUtils.append(ADDRESS_AV_ROOT, 1);
    private static final int[] ADDRESS_AV2_NORM = StorageUtils.append(ADDRESS_AV_ROOT, 2);
    private static final int[] ADDRESS_AV1_VIDEO_FORMAT = StorageUtils.append(ADDRESS_AV_ROOT, 3);
    private static final int[] ADDRESS_AV2_VIDEO_FORMAT = StorageUtils.append(ADDRESS_AV_ROOT, 4);
    private final AVContent av;
    private final StorageManager storage;

    AVStorage(AVContent aVContent, MediaStorage mediaStorage) {
        this.av = aVContent;
        this.storage = mediaStorage.getStorageManager();
    }

    int loadAVNorm(int n) {
        try {
            int n2;
            switch (n) {
                case 1: {
                    n2 = this.storage.getInt(ADDRESS_AV1_NORM, DEFAULT_AV_NORM);
                    break;
                }
                case 2: {
                    n2 = this.storage.getInt(ADDRESS_AV2_NORM, DEFAULT_AV_NORM);
                    break;
                }
                default: {
                    n2 = DEFAULT_AV_NORM;
                }
            }
            this.av.logger.av.log(10000000, 131515, (long)n, (long)n2);
            return n2;
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131516, (long)n, 1L, (Throwable)exception);
            return 1;
        }
    }

    void saveAVNorm(int n, int n2) {
        this.av.logger.av.log(10000000, 131517, (long)n, (long)n2);
        try {
            switch (n) {
                case 1: {
                    this.storage.setInt(ADDRESS_AV1_NORM, n2);
                    break;
                }
                case 2: {
                    this.storage.setInt(ADDRESS_AV2_NORM, n2);
                    break;
                }
                default:
            }
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131518, (long)n, (long)n2, (Throwable)exception);
        }
    }

    void removeAVNorms() throws Exception {
        this.storage.setInt(ADDRESS_AV1_NORM, DEFAULT_AV_NORM);
        this.storage.setInt(ADDRESS_AV2_NORM, DEFAULT_AV_NORM);
    }

    int loadVideoFormat(int n) {
        try {
            int n2;
            switch (n) {
                case 1: {
                    n2 = this.storage.getInt(ADDRESS_AV1_VIDEO_FORMAT, 2);
                    break;
                }
                case 2: {
                    n2 = this.storage.getInt(ADDRESS_AV2_VIDEO_FORMAT, 2);
                    break;
                }
                default: {
                    n2 = 2;
                }
            }
            this.av.logger.av.log(10000000, 131519, (long)n, (long)n2);
            return n2;
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131520, (long)n, 2L, (Throwable)exception);
            return 2;
        }
    }

    void saveVideoFormat(int n, int n2) {
        this.av.logger.av.log(10000000, 131521, (long)n, (long)n2);
        try {
            switch (n) {
                case 1: {
                    this.storage.setInt(ADDRESS_AV1_VIDEO_FORMAT, n2);
                    break;
                }
                case 2: {
                    this.storage.setInt(ADDRESS_AV2_VIDEO_FORMAT, n2);
                    break;
                }
                default:
            }
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131522, (long)n, (long)n2, (Throwable)exception);
        }
    }

    void removeVideoFormats() throws Exception {
        this.storage.setInt(ADDRESS_AV1_VIDEO_FORMAT, 2);
        this.storage.setInt(ADDRESS_AV2_VIDEO_FORMAT, 2);
    }

    int loadActiveAVSource() {
        try {
            int n = this.storage.getInt(ADDRESS_ACTIVE_AV_SOURCE, 1);
            this.av.logger.av.log(10000000, 131523, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.av.logger.av.log(10000, 131524, 1L, (Throwable)exception);
            return 1;
        }
    }

    void saveActiveAVSource(int n) {
        this.av.logger.av.log(10000000, 131525, (long)n);
        switch (n) {
            case 1: 
            case 2: {
                try {
                    this.storage.setInt(ADDRESS_ACTIVE_AV_SOURCE, n);
                    this.storage.flush();
                }
                catch (Exception exception) {
                    this.av.logger.av.log(10000, 131526, (long)n, (Throwable)exception);
                }
                break;
            }
            default:
        }
    }

    void removeActiveAVSource() throws Exception {
        this.storage.setInt(ADDRESS_ACTIVE_AV_SOURCE, 1);
        this.storage.flush();
    }
}

