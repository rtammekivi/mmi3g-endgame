/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;
import de.audi.atip.hmi.ILegalDisclaimer;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;

public class LegalDisclaimer
implements ILegalDisclaimer,
SpeedThresholdListener,
ButtonListener {
    private LogChannel logChannel;
    private boolean belowSpeedThreshold = true;
    private boolean disclaimerAcknowledged = false;

    public LegalDisclaimer(LogChannel logChannel) {
        this.logChannel = logChannel;
        SysApp.getInstance().registerCallback(this, 1);
        SysApp.getInstance().getModelBank().legalDisclaimerAcceptButton.setButtonListener(this);
    }

    public boolean isSpellerAccessAllowed() {
        return this.belowSpeedThreshold || this.disclaimerAcknowledged;
    }

    public boolean showDisclaimer() {
        boolean bl = true;
        if (!this.disclaimerAcknowledged) {
            SysApp.getInstance().getModelBank().legalDisclaimerApplicationChoice.setValue(StartupManager.getInstance().getLastmode());
            Framework.getHMIService().showPopup(16);
        } else {
            this.logChannel.log(10000000, "LegalDisclaimer#showDisclaimer() - disclaimer already acknowledged!");
            bl = false;
        }
        return bl;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("belowSpeedThreshold: ").append(this.belowSpeedThreshold).append('\n');
        stringBuffer.append("disclaimerAcknowledged: ").append(this.disclaimerAcknowledged).append('\n');
        return stringBuffer.toString();
    }

    public void belowLowerThreshold() {
        this.logChannel.log(10000000, "LegalDisclaimer#belowLowerThreshold()");
        this.belowSpeedThreshold = true;
    }

    public void exceedsUpperThreshold() {
        this.logChannel.log(10000000, "LegalDisclaimer#exceedsUpperThreshold()");
        this.belowSpeedThreshold = false;
    }

    public void keyPressed(int n) {
        this.logChannel.log(10000000, "LegalDisclaimer#keyPressed( %1 )", (long)n);
        if (n == 310) {
            this.disclaimerAcknowledged = true;
            Framework.getHMIService().removePopup(16);
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }
}

