/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.proxies;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;

public class HMIApplicationProxy
implements HMIApplication {
    private HMIApplication hmiapp;

    public void registerBackend(HMIApplication hMIApplication) {
        this.hmiapp = hMIApplication;
    }

    public int getId() {
        return this.hmiapp.getId();
    }

    public HMIModel getModel(int n) {
        return this.hmiapp.getModel(n);
    }

    public HMIModel[] getModels() {
        return this.hmiapp.getModels();
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return this.hmiapp.getVirtualButton(n);
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return this.hmiapp.getVirtualButtons();
    }

    public void popupHidden(int n) {
        this.hmiapp.popupHidden(n);
    }

    public void popupRemoved(int n) {
        this.hmiapp.popupRemoved(n);
    }

    public void popupVisible(int n) {
        this.hmiapp.popupVisible(n);
    }

    public void screenHidden(int n) {
        this.hmiapp.screenHidden(n);
    }

    public void screenVisible(int n) {
        this.hmiapp.screenVisible(n);
    }

    public String toString() {
        return "HMIApplicationProxy";
    }
}

