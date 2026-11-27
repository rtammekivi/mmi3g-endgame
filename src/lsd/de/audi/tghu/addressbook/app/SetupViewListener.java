/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.ProfileManager;
import de.audi.tghu.addressbook.app.ProfileModelUpdater;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSProxy;
import java.util.HashMap;
import java.util.Map;

public class SetupViewListener
implements ButtonListener,
SpellerListener,
TimerListener,
ChoiceListener,
ListListener {
    AddressBookApplication appAdr;
    private ProfileManager profileManager;
    private AddressBookModelBank modelBank;
    private int adminPWTries;
    private String newPassword1;
    private LogChannel log;
    private long profileToBeReplaced;
    private Map replaceProfileWrongPWCount = new HashMap();

    public SetupViewListener() {
        this.appAdr = AddressBookApplication.getInstance();
        this.log = AddressBookApplication.getInstance().getLog();
        this.profileManager = ProfileManager.getInstance();
        this.modelBank = this.appAdr.getModelBank();
        this.modelBank.adrSetupMainSortSequenceChoice.setChoiceListener((ChoiceListener)this);
        this.modelBank.adrSetupMainPlaySpeechTagsButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupProfileDeleteAllButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupNameSpeller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupNameSpeller.setMaxLength((int)20);
        this.modelBank.adrSetupNameSpellerModelAsia.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupNameSpellerModelAsia.setMaxLength((int)20);
        this.modelBank.adrSetupPasswortNew1Speller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupPasswortNew1Speller.setMinLength((int)4);
        this.modelBank.adrSetupPasswortNew1Speller.setMaxLength((int)8);
        this.modelBank.adrSetupPasswortNew2Speller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupPasswortNew2Speller.setMinLength((int)4);
        this.modelBank.adrSetupPasswortNew2Speller.setMaxLength((int)8);
        this.modelBank.adrSetupProfileMainCreateProfileButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupProfileCreateProfileButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupProfileRepMainList.setMaxColumns((int)4);
        this.modelBank.adrSetupProfileRepMainList.setListListener((ListListener)this);
        this.modelBank.adrSetupProfileRepPassSpeller.setMinLength((int)4);
        this.modelBank.adrSetupProfileRepPassSpeller.setMaxLength((int)8);
        this.modelBank.adrSetupProfileRepPassSpeller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupProfileRepErr1Speller.setStatus((int)2);
        this.modelBank.adrSetupDelete1DeleteYesButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupDeleteAllMainProfilesList.setMaxColumns((int)4);
        this.modelBank.adrSetupDeleteAllMainProfilesList.setListListener((ListListener)this);
        this.modelBank.adrSetupProfilePassSpeller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrSetupProfilePassSpeller.setMaxLength((int)20);
        this.modelBank.adrSetupProfilePassErrSpeller.setStatus((int)2);
        this.modelBank.adrSetupSDSPlayList.setMaxColumns((int)4);
        this.modelBank.adrSetupSDSPlayList.setListListener((ListListener)this);
        this.modelBank.adrSetupSDSMainDeleteSingleButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupSDSDeleteAllYesButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrSetupSDSDeleteSingleList.setMaxColumns((int)4);
        this.modelBank.adrSetupSDSDeleteSingleList.setListListener((ListListener)this);
    }

    public void keyPressed(final int n) {
        switch (n) {
            case 70157: {
                this.profileManager.setNextHomeProfileChangeUserTriggered();
                this.profileManager.triggerDeleteProfiles(new long[] { this.profileManager.getActiveProfile() });
                this.appAdr.jumpToMainList();
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70159: {
                this.appAdr.setSetupSDSMode(0);
                this.appAdr.triggerStartView2nd(4);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70201: {
                for (int length = this.modelBank.adrSetupDeleteAllMainProfilesList.getLength(), i = 0; i < length; ++i) {
                    final IntegerListCell integerListCell = (IntegerListCell)this.modelBank.adrSetupDeleteAllMainProfilesList.getCell(i, 2);
                    integerListCell.setValue(0);
                    this.modelBank.adrSetupDeleteAllMainProfilesList.setCell(i, 2, integerListCell);
                }
                this.modelBank.adrSetupProfileMainDeleteStatusChoice.setValue(0);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70181: {
                this.appAdr.setSetupSDSMode(1);
                this.appAdr.triggerStartView2nd(4);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70178: {
                AddressBookSDSProxy.getInstance().getSDSHandler().veDelete(-1L);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70193: {
                this.modelBank.adrSetupProfielCreateNewProfileNameLabel.setText(this.profileManager.getProfileInfo(0L).getName());
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            case 70169: {
                this.profileManager.setNextHomeProfileChangeUserTriggered();
                this.modelBank.adrSetupProfileCreateOKProfileNameLabel.setText(this.profileManager.getProfileInfo(0L).getName());
                this.profileManager.triggerMoveHomeProfile(-1L);
                this.modelBank.getModel(n).fireEvent(0);
                break;
            }
            default: {
                this.log.log(100000, 458805, n);
                break;
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 70162: {
                this.profileManager.triggerSetProfileName((String)this.modelBank.adrSetupNameSpeller.getText());
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70209: {
                this.profileManager.triggerSetProfileName((String)this.modelBank.adrSetupNameSpellerModelAsia.getText());
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70165: {
                this.newPassword1 = this.modelBank.adrSetupPasswortNew1Speller.getText();
                this.modelBank.adrSetupPasswortNew2Speller.clear();
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70166: 
            String string = this.modelBank.adrSetupPasswortNew2Speller.getText();
            if (string.equals((Object)this.newPassword1)) {
                this.modelBank.adrSetupPasswortCheckChoice.setValue((int)1);
                this.modelBank.adrSetupPasswordConfirmationTextChoice.setValue((int)this.modelBank.adrSetupPasswordTextChoice.getValue());
                this.profileManager.triggerSetPIN((String)string);
            } else {
                this.modelBank.adrSetupPasswortCheckChoice.setValue((int)0);
            }
            this.modelBank.adrSetupPasswortNew1Speller.clear();
            this.modelBank.getModel((int)n).fireEvent((int)0);
            break;
            case 70171: 
            String string2 = null;
            if (SysApp.getInstance().getModelBank().carSystemProtectChoice.getValue() == 1) {
                string2 = SysApp.getInstance().getModelBank().vehicleIdLabel.getText().substring((int)(SysApp.getInstance().getModelBank().vehicleIdLabel.getText().length() - 7));
            }
            this.log.log((int)10000000, (int)458806, string2);
            if (string2 != null && this.modelBank.adrSetupProfilePassSpeller.getText().equals((Object)string2)) {
                this.modelBank.adrSetupProfilePassInputConditionChoice.setValue((int)0);
                this.adminPWTries = 0;
                long[] lArray = ProfileModelUpdater.getProfilesToBeDeleted((ListModelApp)this.modelBank.adrSetupDeleteAllMainProfilesList);
                if (lArray != null && lArray.length > 0) {
                    this.profileManager.triggerDeleteProfiles(lArray);
                }
            } else {
                ++this.adminPWTries;
                if (this.adminPWTries >= 3) {
                    this.modelBank.adrSetupProfilePassInputConditionChoice.setValue((int)2);
                    Timer timer = new Timer((String)"Setup_Profiles_LockTimer", (int)5, (LogChannel)ProfileManager.log, (TimerListener)this, (long)60000L, (boolean)true);
                    timer.start();
                } else {
                    this.modelBank.adrSetupProfilePassInputConditionChoice.setValue((int)1);
                }
            }
            this.modelBank.adrSetupProfilePassSpeller.setText((String)"");
            this.modelBank.getModel((int)n).fireEvent((int)0);
            break;
            case 70176: {
                if (this.modelBank.adrSetupProfileRepPassSpeller.getText().equals((Object)this.profileManager.getProfileInfo((long)this.profileToBeReplaced).pin)) {
                    this.modelBank.adrSetupProfileReplacePasswordChoice.setValue((int)0);
                    this.replaceProfileWrongPWCount.remove((Object)new Long((long)this.profileToBeReplaced));
                    this.profileManager.setNextHomeProfileChangeUserTriggered();
                    this.profileManager.triggerMoveHomeProfile((long)this.profileToBeReplaced);
                } else {
                    Integer n2 = (Integer)this.replaceProfileWrongPWCount.get((Object)new Long((long)this.profileToBeReplaced));
                    if (n2 == null) {
                        this.replaceProfileWrongPWCount.put((Object)new Long((long)this.profileToBeReplaced), (Object)new Integer((int)1));
                        this.modelBank.adrSetupProfileReplacePasswordChoice.setValue((int)1);
                    } else if (n2.intValue() >= 2) {
                        int n3 = this.modelBank.adrSetupProfileRepMainList.getLength();
                        for (int i = 0; i < n3; ++i) {
                            if (((LongListCell)this.modelBank.adrSetupProfileRepMainList.getCell((int)i, (int)2)).getValue() == this.profileToBeReplaced) {
                                ((IntegerListCell)this.modelBank.adrSetupProfileRepMainList.getCell((int)i, (int)1)).setValue((int)0);
                            }
                        }
                        Timer timer2 = new Timer((String)"Setup_Profiles_LockTimer", (int)5, (LogChannel)ProfileManager.log, (TimerListener)this, (long)60000L, (boolean)true);
                        timer2.start();
                        this.modelBank.adrSetupProfileReplacePasswordChoice.setValue((int)2);
                    } else {
                        this.replaceProfileWrongPWCount.put((Object)new Long((long)this.profileToBeReplaced), (Object)new Integer((int)(n2.intValue() + 1)));
                        this.modelBank.adrSetupProfileReplacePasswordChoice.setValue((int)1);
                    }
                }
                this.modelBank.adrSetupProfileRepPassSpeller.setText((String)"");
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70157: 
            case 70159: 
            case 70169: 
            case 70178: 
            case 70181: 
            case 70193: 
            case 70201: {
                break;
            }
            default: {
                this.log.log((int)10000, (int)458807, (long)((long)n));
            }
        }
    }

    public void fireTimer(final Timer timer) {
        this.modelBank.adrSetupProfilePassInputConditionChoice.setValue(0);
        this.adminPWTries = 0;
        this.replaceProfileWrongPWCount = new HashMap();
        for (int length = this.modelBank.adrSetupProfileRepMainList.getLength(), i = 0; i < length; ++i) {
            final IntegerListCell integerListCell = (IntegerListCell)this.modelBank.adrSetupProfileRepMainList.getCell(i, 1);
            integerListCell.setValue(1);
            this.modelBank.adrSetupProfileRepMainList.setCell(i, 1, integerListCell);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void itemSelected(int n, int n2, int n3) {
        int n4;
        switch (n) {
            case 70161: {
                n4 = n2 == 0 ? 0 : 1;
                this.appAdr.triggerSetSortOrder((int)n4);
                break;
            }
            case 70182:
                int n5 = ((IntegerListCell)this.modelBank.adrSetupSDSPlayList.getCell((int)n2, (int)2)).getValue();
                long l = ((LongListCell)this.modelBank.adrSetupSDSPlayList.getCell((int)n2, (int)3)).getValue();
                AddressBookSDSProxy.getInstance().getSDSHandler().veReadout((long)((long)n5), (long)l);
                break;
            case 70179:
                int n6 = ((IntegerListCell)this.modelBank.adrSetupSDSDeleteSingleList.getCell((int)n2, (int)2)).getValue();
                this.appAdr.triggerDeleteVoiceTags(new long[]{(long)n6});
                AddressBookSDSProxy.getInstance().getSDSHandler().veDelete((long)((long)n6));
                this.appAdr.triggerStartView2nd((int)4);
                break;
            case 70158:
                IntegerListCell integerListCell = (IntegerListCell)this.modelBank.adrSetupDeleteAllMainProfilesList.getCell((int)n2, (int)2);
                integerListCell.setValue((int)(integerListCell.getValue() == 0 ? 1 : 0));
                this.modelBank.adrSetupDeleteAllMainProfilesList.setCell((int)n2, (int)2, (ListCell)integerListCell);
                if (ProfileModelUpdater.getProfilesToBeDeleted((ListModelApp)this.modelBank.adrSetupDeleteAllMainProfilesList).length == 0) {
                    this.modelBank.adrSetupProfileMainDeleteStatusChoice.setValue((int)0);
                    break;
                }
                this.modelBank.adrSetupProfileMainDeleteStatusChoice.setValue((int)1);
                break;
            case 70175: {
                if (((IntegerListCell)this.modelBank.adrSetupProfileRepMainList.getCell((int)n2, (int)1)).getValue() == 1) {
                    this.profileToBeReplaced = ((LongListCell)this.modelBank.adrSetupProfileRepMainList.getCell((int)n2, (int)2)).getValue();
                    this.modelBank.getModel((int)n).fireEvent((int)0);
                }
                break;
            }
            default: {
                this.log.log((int)10000, (int)458808, (long)((long)n));
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }
}

