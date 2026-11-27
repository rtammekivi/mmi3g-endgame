/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;

public class PhoneHMIApplication
implements HMIApplication,
I18NTarget {
    private static PhoneHMIApplication instance = null;
    private HMIService hmiService;
    private LogChannel hmi;
    private int popupID = -1;
    private int newPopupID = -1;

    static PhoneHMIApplication getInstance(LogChannel logChannel, HMIService hMIService) {
        if (instance == null) {
            instance = new PhoneHMIApplication(logChannel, hMIService);
        }
        return instance;
    }

    public static PhoneHMIApplication getInstance() {
        return instance;
    }

    private PhoneHMIApplication(LogChannel logChannel, HMIService hMIService) {
        this.hmi = logChannel;
        this.hmiService = hMIService;
        this.hmi.log(10000000, 197119);
    }

    void stop() {
        instance = null;
    }

    public String getText(int n) {
        return this.hmiService.getText(n);
    }

    public HMIModel getModel(int n) {
        return ModelAccess.getModel(n);
    }

    public int getId() {
        return 3;
    }

    public HMIModel[] getModels() {
        return null;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        this.hmi.log(10000000, 197120, (long)n);
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
        this.hmi.log(10000000, 197121, (long)n);
        if (!PhoneHMIApplication.isPhonePopup(n)) {
            return;
        }
        if (this.newPopupID != n && this.newPopupID != -1) {
            this.hmi.log(10000000, "popupVisible: id=%1 != newPopupID=%2, removing obsolete popup with id %1!", (long)n, (long)this.newPopupID);
            this.hmiService.removePopup(n);
        }
        this.newPopupID = -1;
        this.setPopupID(n);
    }

    public void popupHidden(int n) {
        this.hmi.log(10000000, 197123, (long)n);
        if (!PhoneHMIApplication.isPhonePopup(n)) {
            return;
        }
    }

    public void popupRemoved(int n) {
        this.hmi.log(10000000, 197124, (long)n);
        if (!PhoneHMIApplication.isPhonePopup(n)) {
            return;
        }
        this.hmi.log(10000000, 197125, (long)n);
        this.setPopupID(-1);
        if (n == 30003) {
            this.hmi.log(10000000, "popupRemoved: Disconnecting single popup removed, resuming SDS!");
            PhoneSDSProxy.getInstance().getSDSHandler().resumeSDS(true);
        }
    }

    public void screenVisible(int n) {
        this.hmi.log(10000000, 197126, (long)n);
    }

    public void screenHidden(int n) {
        this.hmi.log(10000000, 197127, (long)n);
    }

    void showPopup(int n, boolean bl) {
        this.hmi.log(10000000, 197128, bl, (long)n);
        if (!PhoneHMIApplication.isPhonePopup(n)) {
            this.hmi.log(10000, 197129, (long)n);
            return;
        }
        if (this.popupID == n && !bl) {
            this.hmi.log(10000000, 197130, (long)n);
            return;
        }
        if (n == this.hmiService.getCurrentPopup()) {
            this.hmi.log(10000000, 197131, (long)n);
            return;
        }
        if (PhoneHMIApplication.isPhonePopup(this.popupID)) {
            if (n == this.popupID) {
                this.hmi.log(10000000, "showPopup: Avoid removing popup with id %1 which is already shown!", (long)this.popupID);
            } else {
                CallListListener.getInstance().resetAllCursorPos();
                this.hmi.log(10000000, "showPopup: Removing current phone popup with id %1!", (long)this.popupID);
                this.hmiService.removePopup(this.popupID);
            }
        }
        if (PhoneHMIApplication.isDisconnectingPopup(n) && !PhoneHMIApplication.isIncomingPopup(this.popupID) && ModelAccess.getModels().isPhoneActiveChoice.getValue() == 0) {
            this.hmi.log(10000000, 197133);
            return;
        }
        this.hmi.log(10000000, 197134, (long)n);
        this.hmiService.showPopup(n);
        this.newPopupID = n;
    }

    void removeCurrentPopup() {
        this.hmi.log(10000000, 197135);
        int n = this.hmiService.getCurrentPopup();
        if (n == 70003) {
            this.hmi.log(10000000, 197136, (long)n);
            this.hmiService.removePopup(n);
            PhoneSDSProxy.getInstance().getSDSHandler().resetVideoContext();
            return;
        }
        if (PhoneHMIApplication.isPhonePopup(n)) {
            this.hmi.log(10000000, 197137, (long)n);
            this.setPopupID(n);
        }
        if (!PhoneHMIApplication.isPhonePopup(this.popupID)) {
            this.hmi.log(10000000, 197138);
            return;
        }
        CallListListener.getInstance().resetAllCursorPos();
        this.hmi.log(10000000, 197139, (long)this.popupID);
        this.hmiService.removePopup(this.popupID);
    }

    private static boolean isIncomingPopup(int n) {
        return n == 30009 || n == 30004 || n == 30006 || n == 30005 || n == 30007 || n == 30008;
    }

    private static boolean isDisconnectingPopup(int n) {
        return n == 30003 || n == 30002 || n == 30001;
    }

    private static boolean isDialingPopup(int n) {
        return n == 30010 || n == 30012 || n == 30011;
    }

    private static boolean isPhonePopup(int n) {
        return PhoneHMIApplication.isIncomingPopup(n) || PhoneHMIApplication.isDisconnectingPopup(n) || PhoneHMIApplication.isDialingPopup(n);
    }

    boolean isPhonePopupShown() {
        return PhoneHMIApplication.isPhonePopup(this.hmiService.getCurrentPopup());
    }

    public void setLanguage(int n) {
        this.hmi.log(10000000, 197140, (long)n);
        String string = I18NTarget.LANGUAGES[n].getCode();
        PhoneApplication.getInstance().setLanguage(string);
    }

    void setPopupID(int n) {
        this.popupID = n;
        this.hmi.log(10000000, 197141, (long)this.popupID);
    }
}

