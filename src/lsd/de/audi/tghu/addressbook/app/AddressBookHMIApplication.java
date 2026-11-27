/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.addressbook.app.AddressBookApplication;

public class AddressBookHMIApplication
implements HMIApplication,
I18NTarget {
    private static AddressBookHMIApplication instanceRef;
    private AddressBookApplication appAdr;

    private AddressBookHMIApplication() {
        instanceRef = this;
        this.appAdr = AddressBookApplication.getInstance();
    }

    public static AddressBookHMIApplication getInstance() {
        if (instanceRef == null) {
            return new AddressBookHMIApplication();
        }
        return instanceRef;
    }

    public int getId() {
        return 7;
    }

    public HMIModel getModel(int n) {
        return this.appAdr.getModelBank().getModel(n);
    }

    public HMIModel[] getModels() {
        return null;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void setLanguage(int n) {
        this.appAdr.triggerSetLanguage(I18NTarget.LANGUAGES[n].getCode());
    }
}

