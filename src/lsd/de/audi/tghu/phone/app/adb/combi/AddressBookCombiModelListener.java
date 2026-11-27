/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.adb.combi;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.combi.AddressBookCombiHandler;

public class AddressBookCombiModelListener
implements ButtonListener,
ListListener {
    private AddressBookCombiHandler adbHandler;
    private PhoneModelBank modelBank = ModelAccess.getModels();
    private LogChannel log;

    public AddressBookCombiModelListener(LogChannel logChannel, AddressBookCombiHandler addressBookCombiHandler) {
        this.log = logChannel;
        this.adbHandler = addressBookCombiHandler;
        this.modelBank.combiAbookButton.setButtonListener(this);
        this.modelBank.combiAbookEntryTelNumberList.setMaxColumns(2);
        this.modelBank.combiAbookEntryTelNumberList.setListListener(this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 30128: {
                this.adbHandler.triggerStartView(1);
                this.modelBank.combiAbookButton.fireEvent(1);
                break;
            }
            default: {
                this.log.log(100000, 198103, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
        this.log.log(10000000, 198104, (long)n);
    }

    public void keyTyped(int n) {
        switch (n) {
            case 30128: {
                break;
            }
            default: {
                this.log.log(100000, 198105, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 30129: {
                String string = ADBUtils.getTelNumberFromTelNumberList(this.modelBank.combiAbookEntryTelNumberList, n2);
                PhoneApplication.getInstance().getDialingHandler().handleSelectedCombiNumber(string);
                this.modelBank.combiAbookEntryTelNumberList.fireEvent(1);
                break;
            }
            default: {
                this.log.log(100000, 198106, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        this.log.log(10000000, 198107, (long)n, (long)n2);
    }

    public void itemFocused(int n, int n2, int n3) {
        this.log.log(10000000, 198108, (long)n, (long)n2);
    }
}

