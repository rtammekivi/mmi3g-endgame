/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.power.PowerStatistics;
import de.audi.tghu.redengineering.app.EngineeringApp;
import java.util.Date;

public class OnOffMenu {
    private PowerStatistics statistics;
    private String blank = " ";
    private String nL = "\n";
    private String number = "1";
    private String offDate = "01.01.2007";
    private String offTime = "0:00";
    private String onDate = "01.01.2007";
    private String shutdownEvent = "unknown";
    private String toOnFromState = "OFF";
    private String transitionToOffFrom = "STANDBY";
    private String wakeupEvent = "unknown";

    OnOffMenu() {
    }

    private void fillModel() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this.number);
        stringBuffer.append(this.blank);
        stringBuffer.append(this.onDate);
        stringBuffer.append(this.nL);
        stringBuffer.append("Transition to ON from state: ");
        stringBuffer.append(this.nL);
        stringBuffer.append(this.toOnFromState);
        stringBuffer.append(this.nL);
        stringBuffer.append("Wakeupevent: ");
        stringBuffer.append(this.wakeupEvent);
        stringBuffer.append(this.nL);
        stringBuffer.append("Transition to OFF from state: ");
        stringBuffer.append(this.nL);
        stringBuffer.append(this.transitionToOffFrom);
        stringBuffer.append(this.nL);
        stringBuffer.append(this.offDate);
        stringBuffer.append(this.blank);
        stringBuffer.append(this.offTime);
        stringBuffer.append(this.nL);
        stringBuffer.append("Shutdownevent: ");
        stringBuffer.append(this.shutdownEvent);
        EngineeringApp.modelPool.swdlEngModeOnOffLabel.setText(stringBuffer.toString());
    }

    public void hmiActivated() {
        this.statistics = Framework.getPowerManager().getPowerStatistics();
        this.number = Long.toString(this.statistics.getBootcount());
        this.getPreOnState();
        this.getPreOffState();
        this.getBootTime();
        this.fillModel();
    }

    public void setNumber(String string) {
        this.number = string;
    }

    public void setOffDate(String string) {
        this.offDate = string;
    }

    public void setOffTime(String string) {
        this.offTime = string;
    }

    public void setShutdownEvent(String string) {
        this.shutdownEvent = string;
    }

    public void setWakeupEvent(String string) {
        this.wakeupEvent = string;
    }

    private void getPreOffState() {
        this.transitionToOffFrom = Framework.getPowerManager().getPowerStateNameById(this.statistics.getLastState());
    }

    private void getPreOnState() {
        this.toOnFromState = Framework.getPowerManager().getPowerStateNameById(this.statistics.getPreOnState());
    }

    private void getBootTime() {
        long l = this.statistics.getBoottime();
        Date date = new Date(l);
        DateMetric dateMetric = new DateMetric(date, 2);
        this.onDate = dateMetric.format();
    }
}

