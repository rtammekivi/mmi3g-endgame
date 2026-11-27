/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookActivator;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.ProfileModelUpdater;
import de.audi.tghu.addressbook.app.ProfileViewListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.profilemanager.DSIProfileManager;
import org.dsi.ifc.profilemanager.DSIProfileManagerListener;
import org.dsi.ifc.profilemanager.ProfileInfo;

public class ProfileManager
implements DSIProfileManagerListener {
    private static ProfileManager instanceRef;
    private DSIProfileManager dsiProfileManager;
    protected static LogChannel log;
    private ProfileModelUpdater modelUpdater;
    private long homeProfile;
    private long activeProfile;
    private ProfileInfo[] profilesInfo;
    private AddressBookModelBank modelBank;
    private AddressBookApplication appAddressBook;
    private boolean nextHomeProfileChangeUserTriggered = false;
    private boolean[] localPINStore = new boolean[5];
    private long maxNoLocalEntries = -1L;
    private long maxNoPhoneEntries = -1L;
    private long maxPhoneCacheEntries = -1L;

    private ProfileManager() {
        instanceRef = this;
        log = AddressBookActivator.getProfileManagerLog();
        new ProfileViewListener();
        this.modelUpdater = ProfileModelUpdater.getInstance();
        this.appAddressBook = AddressBookApplication.getInstance();
        this.modelBank = this.appAddressBook.getModelBank();
    }

    public static ProfileManager getInstance() {
        if (instanceRef == null) {
            return new ProfileManager();
        }
        return instanceRef;
    }

    public void setDSIProfileManager(DSIProfileManager dSIProfileManager) {
        log.log(10000000, 458835, (Object)dSIProfileManager);
        this.dsiProfileManager = dSIProfileManager;
        if (dSIProfileManager == null) {
            return;
        }
        try {
            dSIProfileManager.setNotification(new short[]{1, 2, 3, 4, 5, 6, 7, 8, 10}, (DSIListener)this);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "Exception setting notification handler.");
        }
        log.log(10000000, 458836);
    }

    protected DSIProfileManager getDSIProfileManager() throws Exception {
        if (this.dsiProfileManager != null) {
            return this.dsiProfileManager;
        }
        log.log(100000, 458837);
        throw new Exception("ProfileManager#getDSIProfileManager(): ProfileManager DSI implementation not available.");
    }

    public long getActiveProfile() {
        return this.activeProfile;
    }

    public int getActiveProfileIndex() {
        return this.getProfileIndex(this.activeProfile);
    }

    public int getHomeProfileIndex() {
        return this.getProfileIndex(this.homeProfile);
    }

    public int getProfileIndex(long l) {
        if (this.profilesInfo == null) {
            log.log(10000, 458838);
            return 0;
        }
        for (int i = 0; i < this.profilesInfo.length; ++i) {
            if (this.profilesInfo[i].num == l) {
                return i;
            }
        }
        log.log(10000, 458839, l);
        return 0;
    }

    public long getHomeProfile() {
        return this.homeProfile;
    }

    public ProfileInfo[] getProfilesInfo() {
        return this.profilesInfo;
    }

    public ProfileInfo getProfileInfo(long l) {
        if (this.profilesInfo == null) {
            return null;
        }
        for (int i = 0; i < this.profilesInfo.length; ++i) {
            if (this.profilesInfo[i].num == l) {
                return this.profilesInfo[i];
            }
        }
        return null;
    }

    public boolean hasAccess(long l) {
        long[] lArray = this.getProfileInfo((long)this.homeProfile).accessRightsToProfile;
        for (int i = 0; i < lArray.length; ++i) {
            if (lArray[i] == l) {
                return true;
            }
            if (!(lArray[i] <= l)) {
                return false;
            }
        }
        return false;
    }

    public String getPIN(long l) {
        return this.getProfileInfo((long)l).pin;
    }

    public void setNextHomeProfileChangeUserTriggered() {
        this.nextHomeProfileChangeUserTriggered = true;
    }

    public void resetLocalPINStore() {
        this.localPINStore = new boolean[5];
    }

    public void storeLocalPIN(long l) {
        int n = this.getProfileIndex(l);
        if (n == 0 || n >= 5) {
            log.log(10000, 458840, (long)n, l);
        } else {
            this.localPINStore[n] = true;
        }
    }

    public boolean pinLocallyStored(long l) {
        int n = this.getProfileIndex(l);
        if (n == 0 || n >= 5) {
            log.log(10000, 458841, (long)n, l);
        }
        return this.localPINStore[n];
    }

    public void triggerSelectActiveProfile(long l) {
        log.log(10000000, 458842, l);
        this.modelBank.adrProfileChangeStatusChoice.setStatus(0);
        this.modelBank.adrSetupMainSDSEntriesAvailableChoice.setValue(0);
        try {
            this.getDSIProfileManager().selectActiveProfile(l);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerSelectActiveProfile(): Exception selecting profile.");
        }
    }

    public void triggerSavePIN() {
        log.log(10000000, 458843);
        try {
            this.getDSIProfileManager().savePIN();
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerSavePin(): Exception saving PIN.");
        }
    }

    public void triggerSetProfileName(String string) {
        log.log(10000000, 458844, (Object)string);
        try {
            this.getDSIProfileManager().setProfileName(string);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerSetProfileName(): Exception setting profile name.");
        }
    }

    public void triggerSetPIN(String string) {
        log.log(10000000, 458845, (Object)string);
        try {
            this.getDSIProfileManager().setPIN(string);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerSetProfileName(): Exception setting profile name.");
        }
    }

    public void triggerDeleteProfiles(long[] lArray) {
        log.log(10000000, 458846, (Object)lArray);
        try {
            this.modelBank.adrSetupDelete1DeleteYesButton.setStatus(0);
            this.getDSIProfileManager().deleteProfiles(lArray);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerDeleteProfiles(): Exception deleting profiles.");
        }
    }

    public void triggerStartDownload(int n) {
        log.log(10000000, 458847, (long)n);
        this.modelBank.adrImportPhoneProgressLabel.setText("0");
        this.modelBank.adrImportPhoneProgressLabel.setStatus(0);
        try {
            this.getDSIProfileManager().downloadToProfile(n);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerStartDownload(): Exception starting download to profile.");
        }
    }

    public void triggerEntryMeter() {
        log.log(10000000, 458848);
        this.modelBank.adrCapacityLocalEntriesLabel.setStatus(0);
        try {
            this.getDSIProfileManager().entryMeter();
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerEntryMeter(): Exception getting profile sizes.");
        }
    }

    public void triggerRestartDownload() {
        log.log(10000000, 458849);
        this.modelBank.adrImportPhoneProgressLabel.setText("0");
        this.modelBank.adrImportPhoneProgressLabel.setStatus(0);
        try {
            this.getDSIProfileManager().restartDownload();
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerRestartDownload(): Exception restarting download.");
        }
    }

    public void triggerMoveHomeProfile(long l) {
        log.log(10000000, 458850, l);
        long l2 = l;
        if (l2 == -1L && (l2 = (long)this.findFreeProfile()) == -1L) {
            log.log(10000, 458851);
            return;
        }
        try {
            this.modelBank.adrSetupProfileCreateProfileButton.setStatus(0);
            this.getDSIProfileManager().moveHomeProfile(l2, true, false);
        }
        catch (Exception exception) {
            ProfileManager.handleDSIException(exception, "ProfileManager#triggerMoveHomeProfile(): Exception moving home profile.");
        }
    }

    public void updateActiveProfile(long l, int n) {
        log.log(10000000, 458852, l, (long)n);
        if (n != 1) {
            return;
        }
        this.activeProfile = l;
        this.appAddressBook.addInitState(4);
        if (!this.appAddressBook.isFullyInitialized()) {
            log.log(10000000, "ProfileManager#updateActiveProfile(): AddressBook isn't fully initialized - leaving updateActiveProfile.");
            return;
        }
        this.modelUpdater.updateActiveProfileModels();
        this.modelUpdater.updateAllProfileInfo(this.profilesInfo);
        this.appAddressBook.triggerStartView();
        this.appAddressBook.jumpToMainList();
        this.modelBank.adrProfileWaitSyncChoice.setStatus(1);
        this.modelBank.adrProfileChangeStatusChoice.setStatus(1);
    }

    public void updateHomeProfile(long l, int n) {
        log.log(10000000, 458853, l, (long)n);
        if (n != 1) {
            return;
        }
        this.homeProfile = l;
        this.appAddressBook.addInitState(2);
        if (!this.appAddressBook.isFullyInitialized()) {
            log.log(10000000, "ProfileManager#updateHomeProfile(): AddressBook isn't fully initialized - leaving updateHomeProfile.");
            return;
        }
        this.resetLocalPINStore();
        this.modelUpdater.updateHomeProfileModels();
        if (this.nextHomeProfileChangeUserTriggered) {
            this.nextHomeProfileChangeUserTriggered = false;
        } else if (this.appAddressBook.getAdrState() == 1) {
            this.modelBank.adrProfileChangedExternalChoice.setValue(this.modelBank.adrProfileChangedExternalChoice.getValue() == 0 ? 1 : 0);
        }
    }

    public void updateProfileInfo(ProfileInfo[] profileInfoArray, int n) {
        log.log(10000000, 458854, (Object)profileInfoArray, (long)n);
        if (n != 1) {
            return;
        }
        if (profileInfoArray == null || profileInfoArray.length == 0) {
            return;
        }
        this.profilesInfo = profileInfoArray;
        this.modelUpdater.updateAllProfileInfo(profileInfoArray);
        this.modelUpdater.updateActiveProfileModels();
        this.modelUpdater.updateHomeProfileModels();
        this.appAddressBook.addInitState(8);
    }

    public void updateDownloadActive(boolean bl, int n) {
        log.log(10000000, 458855, bl, (long)n);
        if (n != 1) {
            return;
        }
        if (bl) {
            this.modelBank.adrImportPhoneProgressChoice.setStatus(0);
        } else {
            this.modelBank.adrImportPhoneProgressChoice.setStatus(1);
        }
    }

    public void newDeviceConnected(String string) {
        log.log(10000000, 458856, (Object)string);
        this.triggerStartDownload(0);
    }

    public void deviceReconnect(long l, String string, int n) {
        log.log(10000000, 458857, (Object)string, l, (long)n);
    }

    public void downloadFinished(int n, long l, long l2, long l3) {
        log.log(10000000, 458858);
        if (l3 == 1L) {
            this.modelBank.adrImportPhoneAbortedChoice.setValue(this.modelBank.adrImportPhoneAbortedChoice.getValue() == 0 ? 1 : 0);
        }
    }

    public void downloadToProfileResult(int n, int n2) {
        log.log(10000000, 458859, (long)n, (long)n2);
    }

    public void selectActiveProfileResult(int n) {
    }

    public void restartDownloadResult(int n, int n2) {
        log.log(10000000, 458860, (long)n, (long)n2);
    }

    public void updateDownloadCount(long l, int n) {
        log.log(10000000, 458861, l, (long)n);
        if (n == 1) {
            this.modelBank.adrImportPhoneProgressLabel.setText(Long.toString(l));
        }
    }

    public void updateDeviceConnected(boolean bl, int n) {
        log.log(10000000, 458862, bl, (long)n);
        if (n == 1) {
            this.modelBank.adrDeviceConnectedChoice.setValue(bl ? 1 : 0);
            if (!bl && this.getHomeProfile() == 0L) {
                this.modelBank.adrImportPhoneProgressChoice.setStatus(1);
                this.modelBank.adrImportPhoneAbortedChoice.setValue(this.modelBank.adrImportPhoneAbortedChoice.getValue() == 0 ? 1 : 0);
            }
        }
    }

    public void setPINresult(int n) {
        log.log(10000000, 458863, (long)n);
    }

    public void savePINresult(int n) {
        log.log(10000000, 458864, (long)n);
    }

    public void setProfileNameResult(int n) {
        log.log(10000000, 458865, (long)n);
    }

    public void deleteProfilesResult(int n) {
        log.log(10000000, 458866, (long)n);
        this.modelBank.adrSetupDelete1DeleteYesButton.setStatus(1);
        this.triggerEntryMeter();
    }

    public void moveHomeProfileResult(int n) {
        log.log(10000000, 458867, (long)n);
        this.modelBank.adrSetupProfileCreateProfileButton.setStatus(1);
    }

    public void entryMeterResult(long l, long l2, long l3) {
        log.log(10000000, 458868, l, l2, l3);
        this.modelBank.adrCapacityLocalEntriesLabel.setText(l + " / " + this.maxNoLocalEntries);
        this.modelBank.adrCapacityPhoneEntriesLabel.setText(l2 + " / " + this.maxNoPhoneEntries);
        this.modelBank.adrCapacityTotalEntriesLabel.setText("" + l3 + " / " + this.maxPhoneCacheEntries);
        this.modelBank.adrCapacityLocalEntriesLabel.setStatus(1);
    }

    public void updateMaxLocalEntries(long l, int n) {
        log.log(10000000, 458869, l, (long)n);
        if (n == 1) {
            this.maxNoLocalEntries = l;
        }
    }

    public void updateMaxPhoneEntries(long l, int n) {
        log.log(10000000, 458870, l, (long)n);
        if (n == 1) {
            this.maxNoPhoneEntries = l;
        }
    }

    public void updateMaxPhoneCacheSize(long l, int n) {
        log.log(10000000, 458871, l, (long)n);
        if (n == 1) {
            this.maxPhoneCacheEntries = l;
        }
    }

    public void updateMaxTopDestEntries(long l, int n) {
    }

    public void asyncException(int n, String string, int n2) {
        log.log(10000, 458872, (Object)string, (long)n, (long)n2);
    }

    public static void handleDSIException(Exception exception, String string) {
        int n = 10000;
        if (exception instanceof DSIFatalException) {
            n = 1000;
        }
        log.log(n, string, (Throwable)exception);
    }

    private int findFreeProfile() {
        int n = -1;
        for (int i = 1; i < 10; ++i) {
            if (this.getProfileInfo(i) == null) {
                n = i;
                log.log(10000000, 458873, (long)n);
                break;
            }
        }
        return n;
    }

    public void setHomeIdResult(int n) {
    }

    public void updateNewDeviceConnected(String string, int n) {
    }

    public void updateDownloadCountMe(long l, int n) {
    }

    public void updateDownloadCountSim(long l, int n) {
    }
}

