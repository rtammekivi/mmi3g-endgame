/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.ProviderFailedException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.storage.ValueMissingException;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;

public class MediaStorage {
    public static final int NAMESPACE_MEDIA = 1550256158;
    public static final int SUB_NODE_APP = 1;
    public static final int SUB_NODE_DATA = 0;
    public static final int SUB_NODE_CONTENT = 0;
    public static final int SUB_NODE_SOURCE = 1;
    public static final int SUB_NODE_SETTINGS = 2;
    public static final int SUB_NODE_DISPLAY = 3;
    public static final int[] ROOT_NODE_MEDIA = new int[]{1550256158};
    public static final int[] ROOT_NODE_CONTENT = new int[]{1550256158, 1, 0};
    public static final int[] ROOT_NODE_SOURCE = new int[]{1550256158, 1, 1};
    public static final int[] ROOT_NODE_SETTINGS = new int[]{1550256158, 1, 2};
    public static final int[] ROOT_NODE_DISPLAY = new int[]{1550256158, 1, 3};
    private static final int[] ADDRESS_REGION_CODE_CHANGES_LEFT = new int[]{0, 0, 0, 0, 0, 0, 2, 846};
    private StorageManager storageMgr;
    private boolean[] sourceStorageInitialised = new boolean[12];
    private boolean[] contentStorageInitialised = new boolean[10];
    private Logger logger;

    public MediaStorage(MediaPlayer mediaPlayer) {
        int n;
        this.logger = mediaPlayer.logger;
        for (n = 0; n < this.sourceStorageInitialised.length; ++n) {
            this.sourceStorageInitialised[n] = false;
        }
        for (n = 0; n < this.contentStorageInitialised.length; ++n) {
            this.contentStorageInitialised[n] = false;
        }
    }

    public StorageManager getStorageManager() {
        return this.storageMgr;
    }

    public void registerStorageManager(StorageManager storageManager) {
        this.storageMgr = storageManager;
        this.logger.main.log(10000000, 131112);
    }

    public void deregisterStorageManager() {
        this.logger.main.log(10000000, 131113);
        this.storageMgr = null;
    }

    public void flush() {
        this.logger.main.log(10000000, 131114);
        this.storageMgr.flush();
    }

    public boolean storeSetting(int n, int n2) {
        this.logger.main.log(10000000, 131115, (long)n, (long)n2);
        if (this.isInitialised()) {
            try {
                this.storageMgr.setInt(StorageUtils.append(ROOT_NODE_SETTINGS, n), n2);
                return true;
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logger.main.log(10000, 131117, (long)n, (Throwable)noSuchDataException);
            }
        }
        return false;
    }

    public boolean storeContainerSetting(int n, Object object) {
        this.logger.main.log(10000000, 131118, (long)n);
        if (this.isInitialised()) {
            try {
                this.storageMgr.set(StorageUtils.append(ROOT_NODE_SETTINGS, n), object);
                return true;
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logger.main.log(10000, 131117, (long)n, (Throwable)noSuchDataException);
            }
        }
        return false;
    }

    public int loadSetting(int n, int n2) {
        this.logger.main.log(10000000, 131119, (long)n);
        if (this.isInitialised()) {
            try {
                return this.storageMgr.getInt(StorageUtils.append(ROOT_NODE_SETTINGS, n), n2);
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (ValueMissingException valueMissingException) {
                this.logger.main.log(10000, 131120, (long)n, (Throwable)valueMissingException);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.logger.main.log(10000, 131121, (long)n, (Throwable)nodeNotFoundException);
            }
            catch (ProviderFailedException providerFailedException) {
                this.logger.main.log(10000, 131122, (long)n, (Throwable)providerFailedException);
            }
        }
        return n2;
    }

    public Object loadContainerSetting(int n) {
        this.logger.main.log(10000000, 131119, (long)n);
        if (this.isInitialised()) {
            try {
                return this.storageMgr.get(StorageUtils.append(ROOT_NODE_SETTINGS, n));
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (ValueMissingException valueMissingException) {
                this.logger.main.log(10000, 131120, (long)n, (Throwable)valueMissingException);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.logger.main.log(10000, 131121, (long)n, (Throwable)nodeNotFoundException);
            }
            catch (ProviderFailedException providerFailedException) {
                this.logger.main.log(10000, 131122, (long)n, (Throwable)providerFailedException);
            }
        }
        return null;
    }

    public boolean storeSetting(MediaContent mediaContent, int n, int n2) {
        this.logger.main.log(10000000, 131123, (Object)mediaContent.getContentName(), (long)n, (long)n2);
        if (this.isInitialised()) {
            try {
                this.storageMgr.setInt(StorageUtils.append(ROOT_NODE_CONTENT, mediaContent.getContentType(), n), n2);
                return true;
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logger.main.log(10000, 131124, (Object)mediaContent.getContentName(), (long)n, (Throwable)noSuchDataException);
            }
        }
        return false;
    }

    public boolean storeContainerSetting(MediaContent mediaContent, int n, Object object) {
        this.logger.main.log(10000000, 131125, (Object)mediaContent.getContentName(), (long)n);
        if (this.isInitialised()) {
            try {
                this.storageMgr.set(StorageUtils.append(ROOT_NODE_CONTENT, mediaContent.getContentType(), n), object);
                return true;
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131116, (long)n, (Throwable)illegalArgumentException);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logger.main.log(10000, 131124, (Object)mediaContent.getContentName(), (long)n, (Throwable)noSuchDataException);
            }
        }
        return false;
    }

    public int loadSetting(MediaContent mediaContent, int n, int n2) {
        this.logger.main.log(10000000, 131126, (Object)mediaContent.getContentName(), (long)n);
        if (this.isInitialised()) {
            try {
                return this.storageMgr.getInt(StorageUtils.append(ROOT_NODE_CONTENT, mediaContent.getContentType(), n), n2);
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131127, (Object)mediaContent.getContentName(), (long)n, (Throwable)illegalArgumentException);
            }
            catch (ValueMissingException valueMissingException) {
                this.logger.main.log(10000, 131128, (Object)mediaContent.getContentName(), (long)n, (Throwable)valueMissingException);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.logger.main.log(10000, 131129, (Object)mediaContent.getContentName(), (long)n, (Throwable)nodeNotFoundException);
            }
            catch (ProviderFailedException providerFailedException) {
                this.logger.main.log(10000, 131130, (Object)mediaContent.getContentName(), (long)n, (Throwable)providerFailedException);
            }
        }
        return n2;
    }

    public Object loadContainerSetting(MediaContent mediaContent, int n) {
        this.logger.main.log(10000000, 131126, (Object)mediaContent.getContentName(), (long)n);
        if (this.isInitialised()) {
            try {
                return this.storageMgr.get(StorageUtils.append(ROOT_NODE_CONTENT, mediaContent.getContentType(), n));
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131127, (Object)mediaContent.getContentName(), (long)n, (Throwable)illegalArgumentException);
            }
            catch (ValueMissingException valueMissingException) {
                this.logger.main.log(10000, 131128, (Object)mediaContent.getContentName(), (long)n, (Throwable)valueMissingException);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.logger.main.log(10000, 131129, (Object)mediaContent.getContentName(), (long)n, (Throwable)nodeNotFoundException);
            }
            catch (ProviderFailedException providerFailedException) {
                this.logger.main.log(10000, 131130, (Object)mediaContent.getContentName(), (long)n, (Throwable)providerFailedException);
            }
        }
        return null;
    }

    public boolean storeSetting(MediaSource mediaSource, int n, int n2) {
        this.logger.main.log(10000000, 131123, (Object)mediaSource.getSourceName(), (long)n, (long)n2);
        if (this.isInitialised()) {
            try {
                this.storageMgr.setInt(StorageUtils.append(ROOT_NODE_SOURCE, mediaSource.getSource(), n), n2);
                return true;
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131127, (Object)mediaSource.getSourceName(), (long)n, (Throwable)illegalArgumentException);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logger.main.log(10000, 131124, (Object)mediaSource.getSourceName(), (long)n, (Throwable)noSuchDataException);
            }
        }
        return false;
    }

    public int loadSetting(MediaSource mediaSource, int n, int n2) {
        this.logger.main.log(10000000, 131126, (Object)mediaSource.getSourceName(), (long)n);
        if (this.isInitialised()) {
            try {
                return this.storageMgr.getInt(StorageUtils.append(ROOT_NODE_SOURCE, mediaSource.getSource(), n), n2);
            }
            catch (IllegalArgumentException illegalArgumentException) {
                this.logger.main.log(10000, 131127, (Object)mediaSource.getSourceName(), (long)n, (Throwable)illegalArgumentException);
            }
            catch (ValueMissingException valueMissingException) {
                this.logger.main.log(10000, 131131, (Object)mediaSource.getSourceName(), (long)n, (Throwable)valueMissingException);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.logger.main.log(10000, 131129, (Object)mediaSource.getSourceName(), (long)n, (Throwable)nodeNotFoundException);
            }
            catch (ProviderFailedException providerFailedException) {
                this.logger.main.log(10000, 131130, (Object)mediaSource.getSourceName(), (long)n, (Throwable)providerFailedException);
            }
        }
        return n2;
    }

    public boolean isInitialised() {
        if (this.storageMgr == null) {
            this.logger.main.log(10000000, 131132);
        }
        return this.storageMgr != null;
    }

    public int getRegionCodeChangesLeft() {
        try {
            int n = this.storageMgr.getInt(ADDRESS_REGION_CODE_CHANGES_LEFT);
            this.logger.main.log(10000000, 131133, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.logger.main.log(10000, 131134, (Throwable)exception);
            return 0;
        }
    }
}

