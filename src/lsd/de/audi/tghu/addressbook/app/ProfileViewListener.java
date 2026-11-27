/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.ProfileManager;
import java.util.HashMap;
import java.util.Iterator;

public class ProfileViewListener
implements ButtonListener,
SpellerListener,
TimerListener,
ListListener,
TooltipListener {
    AddressBookApplication appAdr;
    private ProfileManager profileManager;
    private AddressBookModelBank modelBank;
    private long profileToBeActivated;
    private int profilePinTries;
    private HashMap profileLockTimers = new HashMap();

    public ProfileViewListener() {
        this.appAdr = AddressBookApplication.getInstance();
        this.profileManager = ProfileManager.getInstance();
        this.modelBank = this.appAdr.getModelBank();
        this.modelBank.adrProfileMainList.setMaxColumns((int)5);
        this.modelBank.adrProfileMainList.setListListener((ListListener)this);
        this.modelBank.adrProfileMainTooltip.setMaxColumns((int)1);
        this.modelBank.adrProfileMainTooltip.setListener((TooltipListener)this);
        this.modelBank.adrProfilePassInputMainSpeller.setSpellerListener((SpellerListener)this);
        this.modelBank.adrProfilePassInputMainSpeller.setMinLength((int)4);
        this.modelBank.adrProfilePassInputMainSpeller.setMaxLength((int)8);
        this.modelBank.adrProfilePassInputErr1Speller.setStatus((int)2);
        this.modelBank.adrProfilePassStore1StoreYesButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrMemMainMemoryCapButton.setButtonListener((ButtonListener)this);
        this.modelBank.adrMemMainImportPhonebookButton.setButtonListener((ButtonListener)this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 70150: {
                this.profileManager.triggerSavePIN();
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70136: {
                this.profileManager.triggerEntryMeter();
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            case 70135: {
                if (this.modelBank.adrImportPhoneProgressChoice.getStatus() == 1) {
                    this.profileManager.triggerRestartDownload();
                }
                this.modelBank.getModel((int)n).fireEvent((int)0);
                break;
            }
            default: {
                ProfileManager.log.log((int)10000, (int)458800, (long)((long)n));
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 70149: {
                if (this.modelBank.adrProfilePassInputMainSpeller.getText().equals((Object)this.profileManager.getPIN((long)this.profileToBeActivated))) {
                    this.modelBank.adrProfileWaitSyncChoice.setStatus((int)0);
                    this.profileManager.triggerSelectActiveProfile((long)this.profileToBeActivated);
                    this.modelBank.adrProfilePassInputConditionChoice.setValue((int)0);
                    this.profileManager.storeLocalPIN((long)this.profileToBeActivated);
                } else {
                    ++this.profilePinTries;
                    if (this.profilePinTries >= 3) {
                        this.modelBank.adrProfilePassInputConditionChoice.setValue((int)2);
                        this.lockProfile((long)this.profileToBeActivated);
                    } else {
                        this.modelBank.adrProfilePassInputConditionChoice.setValue((int)1);
                    }
                }
                this.modelBank.getModel((int)n).fireEvent((int)0);
                this.modelBank.adrProfilePassInputMainSpeller.clear();
                break;
            }
            case 70135: 
            case 70136: 
            case 70150: {
                break;
            }
            default: {
                ProfileManager.log.log((int)10000, (int)458801, (long)((long)n));
            }
        }
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void fireTimer(Timer timer) {
        Iterator iterator = this.profileLockTimers.keySet().iterator();
        while (iterator.hasNext()) {
            Long l = (Long)iterator.next();
            Timer timer2 = (Timer)this.profileLockTimers.get((Object)l);
            if (timer2 == timer) {
                this.setProfileStatus((long)l.longValue(), (boolean)true);
                this.profileLockTimers.remove((Object)l);
                return;
            }
        }
        ProfileManager.log.log((int)10000, (int)458802);
    }

    public void cancelTimer(Timer timer) {
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 70145: {
                if (((IntegerListCell)this.modelBank.adrProfileMainList.getCell((int)n2, (int)3)).getValue() == 1) {
                    long l = ((LongListCell)this.modelBank.adrProfileMainList.getCell((int)n2, (int)4)).getValue();
                    this.switchToProfile((long)l, (int)n);
                }
                break;
            }
            default: {
                ProfileManager.log.log((int)10000, (int)458803, (long)((long)n));
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void tooltipDataRequested(int n, int n2, int n3, boolean bl) {
        switch (n) {
            case 70146: {
                if (((IntegerListCell)this.modelBank.adrProfileMainList.getCell((int)n3, (int)3)).getValue() == 0) {
                    this.modelBank.adrProfileMainTooltip.setData(new ListRow[]{new ListRow(new ListCell[]{new IntegerListCell((int)0)}){

                        public boolean equals(Object object) {
                            return false;
                        }
                    }});
                }
                break;
            }
            default: {
                ProfileManager.log.log((int)10000, (int)458804, (long)((long)n));
            }
        }
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
    }

    public void tooltipVisible(int n, int n2) {
    }

    public void tooltipHidden(int n, int n2) {
    }

    private void switchToProfile(long l, int n) {
        if (this.profileManager.getActiveProfile() == l) {
            return;
        }
        if (l == this.profileManager.getHomeProfile() || this.profileManager.hasAccess((long)l) || l == 0L || this.profileManager.pinLocallyStored((long)l)) {
            this.profileManager.triggerSelectActiveProfile((long)l);
            this.modelBank.adrProfileChangedPasswordRequiredChoice.setValue((int)1);
            this.modelBank.getModel((int)n).fireEvent((int)0);
        } else {
            this.profileToBeActivated = l;
            this.profilePinTries = 0;
            this.modelBank.adrProfileChangedPasswordRequiredChoice.setValue((int)0);
            this.modelBank.getModel((int)n).fireEvent((int)0);
        }
    }

    private void lockProfile(long l) {
        this.setProfileStatus((long)l, (boolean)false);
        Timer timer = new Timer((String)("Profile_" + l + "_LockTimer"), (int)5, (LogChannel)ProfileManager.log, (TimerListener)this, (long)60000L, (boolean)true);
        this.profileLockTimers.put((Object)new Long((long)l), (Object)timer);
        timer.start();
    }

    private void setProfileStatus(final long n, final boolean value) {
        final ListModelApp adrProfileMainList = this.modelBank.adrProfileMainList;
        for (int length = adrProfileMainList.getLength(), i = 0; i < length; ++i) {
            if (((LongListCell)adrProfileMainList.getCell(i, 4)).getValue() == n) {
                final IntegerListCell integerListCell = (IntegerListCell)adrProfileMainList.getCell(i, 3);
                integerListCell.setValue(value ? 1 : 0);
                adrProfileMainList.setCell(i, 3, integerListCell);
                break;
            }
        }
    }
}

