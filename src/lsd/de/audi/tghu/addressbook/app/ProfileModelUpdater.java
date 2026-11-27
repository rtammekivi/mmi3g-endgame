/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.ProfileManager;
import java.util.ArrayList;
import org.dsi.ifc.profilemanager.ProfileInfo;

public class ProfileModelUpdater {
    private static ProfileModelUpdater instanceRef;
    private AddressBookModelBank modelBank;
    private ProfileManager profileManager;

    private ProfileModelUpdater() {
        instanceRef = this;
        this.modelBank = AddressBookApplication.getInstance().getModelBank();
        this.profileManager = ProfileManager.getInstance();
    }

    public static ProfileModelUpdater getInstance() {
        if (instanceRef == null) {
            return new ProfileModelUpdater();
        }
        return instanceRef;
    }

    public void updateAllProfileInfo(ProfileInfo[] profileInfoArray) {
        ListModelApp listModelApp = this.modelBank.adrProfileMainList;
        listModelApp.clear();
        listModelApp.addRow(ProfileModelUpdater.createProfileListRow((int)0, (String)"", (int)2, (boolean)true, (long)0L));
        if (profileInfoArray.length > 1) {
            for (int i = 1; i < profileInfoArray.length; ++i) {
                boolean bl2 = profileInfoArray[i].pin != null && profileInfoArray[i].pin.length() > 0;
                boolean bl3 = bl2 || profileInfoArray[i].num == this.profileManager.getHomeProfile() || profileInfoArray[i].num == this.profileManager.getActiveProfile();
                boolean bl = this.profileManager.hasAccess((long)profileInfoArray[i].num) || profileInfoArray[i].num == this.profileManager.getHomeProfile() || profileInfoArray[i].num == this.profileManager.getActiveProfile() || this.profileManager.pinLocallyStored((long)profileInfoArray[i].num);
                listModelApp.addRow(ProfileModelUpdater.createProfileListRow((int)(bl ? 1 : 0), (String)profileInfoArray[i].name, (int)0, bl3, (long)profileInfoArray[i].num));
            }
        }
        ListModelApp listModelApp2 = this.modelBank.adrSetupDeleteAllMainProfilesList;
        listModelApp2.clear();
        if (this.profileManager.getActiveProfile() != 0L && this.profileManager.getHomeProfile() != 0L) {
            listModelApp2.addRow(ProfileModelUpdater.createDeleteProfilesListRow((String)"", (int)1, (boolean)false, (long)0L));
        }
        if (profileInfoArray.length > 1) {
            for (int n2 = 1; n2 < profileInfoArray.length; ++n2) {
                if (!(this.profileManager.getActiveProfile() == profileInfoArray[n2].num || this.profileManager.getHomeProfile() == profileInfoArray[n2].num)) {
                    listModelApp2.addRow(ProfileModelUpdater.createDeleteProfilesListRow((String)profileInfoArray[n2].name, (int)0, (boolean)false, (long)profileInfoArray[n2].num));
                }
            }
        }
        this.modelBank.adrSetupProfileMainDeleteStatusChoice.setValue((int)0);
        ListModelApp listModelApp3 = this.modelBank.adrSetupProfileRepMainList;
        listModelApp3.clear();
        if (profileInfoArray.length > 1) {
            for (int n = 1; n < profileInfoArray.length; ++n) {
                boolean bl = profileInfoArray[n].pin != null && profileInfoArray[n].pin.length() > 0;
                listModelApp3.addRow(ProfileModelUpdater.createReplaceProfileListRow((String)profileInfoArray[n].name, (boolean)bl, (long)profileInfoArray[n].num));
            }
        }
    }

    public void updateActiveProfileModels() {
        ProfileInfo profileInfo;
        String string;
        profileInfo = this.profileManager.getProfileInfo((long)this.profileManager.getActiveProfile());
        string = profileInfo == null ? "" : profileInfo.name;
        if (this.profileManager.getActiveProfile() == 0L) {
            this.modelBank.adrActiveProfileChoice.setValue((int)this.profileManager.getActiveProfileIndex());
            this.modelBank.adrActiveProfileLabel.setText((String)string);
        } else {
            this.modelBank.adrActiveProfileLabel.setText((String)string);
            this.modelBank.adrActiveProfileChoice.setValue((int)this.profileManager.getActiveProfileIndex());
        }
        this.modelBank.adrProfileMainList.setSelected((int)this.profileManager.getActiveProfileIndex());
        boolean bl = profileInfo != null && profileInfo.pin != null && profileInfo.pin.length() > 0;
        this.modelBank.adrSetupPasswordTextChoice.setValue((int)(bl ? 1 : 0));
    }

    public void updateHomeProfileModels() {
        ProfileInfo profileInfo = this.profileManager.getProfileInfo((long)this.profileManager.getHomeProfile());
        String string = profileInfo == null ? "" : profileInfo.name;
        this.modelBank.adrHomeProfileLabel.setText((String)string);
        this.modelBank.adrSetupNameSpeller.setText((String)string);
        this.modelBank.adrSetupNameSpellerModelAsia.setText((String)string);
        this.modelBank.adrHomeProfileChoice.setValue((int)this.profileManager.getHomeProfileIndex());
    }

    public static long[] getProfilesToBeDeleted(ListModelApp listModelApp) {
        java.util.List arrayList = new ArrayList(4);
        int length = listModelApp.getLength();
        for (int i = 0; i < length; i++) {
            if (((IntegerListCell) listModelApp.getCell(i, 2)).getValue() == 1) {
                arrayList.add(new Long(((LongListCell) listModelApp.getCell(i, 3)).getValue()));
            }
        }
        long[] jArr = new long[arrayList.size()];
        int size = arrayList.size();
        for (int i2 = 0; i2 < size; i2++) {
            jArr[i2] = ((Long) arrayList.get(i2)).longValue();
        }
        return jArr;
    }

    private static ListCell[] createProfileListRow(int n, String string, int n2, boolean bl, long l) {
        return new ListCell[]{new IntegerListCell((int)n), new TextListCell((String)string), new IntegerListCell((int)n2), new IntegerListCell((int)(bl ? 1 : 0)), new LongListCell((long)l)};
    }

    private static ListCell[] createDeleteProfilesListRow(String string, int n, boolean bl, long l) {
        return new ListCell[]{new TextListCell((String)string), new IntegerListCell((int)n), new IntegerListCell((int)(bl ? 1 : 0)), new LongListCell((long)l)};
    }

    private static ListCell[] createReplaceProfileListRow(String string, boolean bl, long l) {
        return new ListCell[]{new TextListCell((String)string), new IntegerListCell((int)(bl ? 1 : 0)), new LongListCell((long)l)};
    }
}

