/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;

public class InfoStorageManager
implements MessageListener {
    private static final int TMC_ANNOUNCEMENT_DEFAULT_VALUE = 0;
    private static final int TEL_ANNOUNCEMENT_DEFAULT_VALUE = 0;
    private static final int AUTO_REDIRECT_DEFAULT_VALUE = 1;
    private static final int NAMESPACE = 1417480138;
    private static final int DIR_ROOT = 0;
    private static final int[] AUTO_REDIRECT_PATH = new int[]{1417480138, 0, 0};
    private static final int[] TEL_ANNOUNCEMENT_PATH = new int[]{1417480138, 0, 1};
    private static final int[] TMC_ANNOUNCEMENT_PATH = new int[]{1417480138, 0, 2};
    private StorageManager storage;
    private LogChannel logCh;
    private int telAnnouncementCache;
    private int autoRedirectCache;
    private int tmcAnnouncementCache;

    public InfoStorageManager(StorageManager storageManager, LogChannel logChannel) {
        this.logCh = logChannel;
        this.storage = storageManager;
        this.restoreAutoRedirectValue();
        this.restoreTelAnnouncementValue();
        this.restoreTmcAnnouncementValue();
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
        this.logCh.log(10000000, 327976);
    }

    public void processMessage(int n) {
        if (n == 27) {
            this.logCh.log(10000000, 327977);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            infoModelBank.infoSetupAutoRedirInfoChoice.setValue(1);
            infoModelBank.setupTelAnnouncementChoice.setValue(0);
            infoModelBank.setupTMCAnnouncementChoice.setValue(0);
        }
    }

    void restoreAutoRedirectValue() {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = 1;
        try {
            n = this.storage.getInt(AUTO_REDIRECT_PATH, 1);
            this.logCh.log(10000000, 327978, (long)n);
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327979);
        }
        this.autoRedirectCache = n;
        infoModelBank.infoSetupAutoRedirInfoChoice.setValue(n);
    }

    void restoreTelAnnouncementValue() {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = 0;
        try {
            n = this.storage.getInt(TEL_ANNOUNCEMENT_PATH, 0);
            this.logCh.log(10000000, 327980, (long)n);
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327981);
        }
        this.telAnnouncementCache = n;
        infoModelBank.setupTelAnnouncementChoice.setValue(n);
    }

    void restoreTmcAnnouncementValue() {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = 0;
        try {
            n = this.storage.getInt(TMC_ANNOUNCEMENT_PATH, 0);
            this.logCh.log(10000000, 327982, (long)n);
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327983);
        }
        this.tmcAnnouncementCache = n;
        infoModelBank.setupTMCAnnouncementChoice.setValue(n);
    }

    void saveAutoRedirectValue(int n) {
        if (this.autoRedirectCache == n) {
            this.logCh.log(10000000, 327984);
            return;
        }
        try {
            this.logCh.log(10000000, 327985, (long)n);
            this.storage.setInt(AUTO_REDIRECT_PATH, n);
            this.storage.flush();
            this.autoRedirectCache = n;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327986);
        }
    }

    void saveTelAnnouncementValue(int n) {
        if (this.telAnnouncementCache == n) {
            this.logCh.log(10000000, 327987);
            return;
        }
        try {
            this.logCh.log(10000000, 327988, (long)n);
            this.storage.setInt(TEL_ANNOUNCEMENT_PATH, n);
            this.storage.flush();
            this.telAnnouncementCache = n;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327989);
        }
    }

    void saveTmcAnnouncementValue(int n) {
        if (this.tmcAnnouncementCache == n) {
            this.logCh.log(10000000, 327990);
            return;
        }
        try {
            this.logCh.log(10000000, 327991, (long)n);
            this.storage.setInt(TMC_ANNOUNCEMENT_PATH, n);
            this.storage.flush();
            this.tmcAnnouncementCache = n;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 327992);
        }
    }
}

