/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.readout.AppTMCReadOut;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;

public class InfoHMIApplication
implements HMIApplication,
ButtonListener,
I18NTarget {
    private List nextListeners;
    private List previousListeners;
    private AppTMC tmcApp;
    private AppTMCReadOut tmcAppReadOut;

    public InfoHMIApplication(AppTMC appTMC, AppTMCReadOut appTMCReadOut) {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.nextButton.setButtonListener(this);
        infoModelBank.previousButton.setButtonListener(this);
        this.nextListeners = new ArrayList();
        this.previousListeners = new ArrayList();
        this.tmcApp = appTMC;
        this.tmcAppReadOut = appTMCReadOut;
        this.addHkNextButtonListener(this.tmcApp.getHmiListener());
        this.addHkPreviousButtonListener(this.tmcApp.getHmiListener());
    }

    public void addHkNextButtonListener(ButtonListener buttonListener) {
        this.nextListeners.add(buttonListener);
    }

    public void addHkPreviousButtonListener(ButtonListener buttonListener) {
        this.previousListeners.add(buttonListener);
    }

    public int getId() {
        return 5;
    }

    public HMIModel getModel(int n) {
        return ModelAccess.getModels().getModel(n);
    }

    public HMIModel[] getModels() {
        return new HMIModel[0];
    }

    public ButtonModelGUI getVirtualButton(int n) {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        switch (n) {
            case 1: {
                return (ButtonModelGUI)((Object)infoModelBank.getModel(50006));
            }
            case 2: {
                return (ButtonModelGUI)((Object)infoModelBank.getModel(50005));
            }
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return new ButtonModelGUI[0];
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
        switch (n) {
            case 50001: {
                this.tmcAppReadOut.urgentPopupRemoved();
                return;
            }
        }
    }

    public void popupVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void screenVisible(int n) {
    }

    public void keyPressed(int n) {
        Iterator iterator = this.getIterator(n);
        while (iterator.hasNext()) {
            ((ButtonListener)iterator.next()).keyPressed(n);
        }
    }

    public void keyReleased(int n) {
        Iterator iterator = this.getIterator(n);
        while (iterator.hasNext()) {
            ((ButtonListener)iterator.next()).keyReleased(n);
        }
    }

    public void keyTyped(int n) {
        Iterator iterator = this.getIterator(n);
        while (iterator.hasNext()) {
            ((ButtonListener)iterator.next()).keyTyped(n);
        }
    }

    private Iterator getIterator(int n) {
        Iterator iterator = null;
        switch (n) {
            case 50005: {
                iterator = this.nextListeners.iterator();
                break;
            }
            case 50006: {
                iterator = this.previousListeners.iterator();
                break;
            }
            default:
        }
        return iterator;
    }

    public void setLanguage(int n) {
        this.tmcApp.setLanguage(n);
    }

    public void showPopup(int n) {
        switch (n) {
            case 50001: {
                Framework.getHMIService().showPopup(n);
                return;
            }
        }
    }

    public void removePopup(int n) {
        switch (n) {
            case 50001: {
                Framework.getHMIService().removePopup(n);
                return;
            }
        }
    }
}

