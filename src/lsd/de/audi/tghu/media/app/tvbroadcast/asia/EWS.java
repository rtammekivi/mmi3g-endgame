/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.asia;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EWSTime;

public class EWS {
    private static final int LEAVE_POPUP = 1;
    private static final int DONT_LEAVE_POPUP = 0;
    private static final int HMI_EWS_TYPE_UNDEF = -1;
    private static final int HMI_EWS_TYPE_TIDALWAVE = 0;
    private static final int HMI_EWS_TYPE_EARTHQUAKE = 1;
    private final TVAsia tv;
    private final Object mutex = new Object();
    private EWSInfo[] ewsList;
    private int nextEWSIndex = -1;
    private final ListModelApp areaCodeList;
    private final LabelModelApp timeLabel;
    private final ChoiceModelApp typeChoice;
    private final ChoiceModelApp exitChoice;

    public EWS(TVAsia tVAsia) {
        this.tv = tVAsia;
        this.areaCodeList = this.tv.mmb.tvEWSAreaCodeList;
        this.timeLabel = this.tv.mmb.tvEWSTimeLabel;
        this.typeChoice = this.tv.mmb.tvEWSTypeChoice;
        this.exitChoice = this.tv.mmb.tvEWSExitChoice;
        this.areaCodeList.setMaxColumns(1);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void updateEWSInfoList(EWSInfo[] eWSInfoArray) {
        synchronized (this.mutex) {
            this.ewsList = eWSInfoArray;
            this.nextEWSIndex = -1;
            this.showNextEWSPopup();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void popupEntered() {
        this.tv.logger.hmi.log(10000000, "EWS.popupEntered()");
        synchronized (this.mutex) {
            this.showNextEWSPopup();
        }
    }

    public void popupLeft() {
        this.tv.logger.hmi.log(10000000, "EWS.popupLeft()");
    }

    private void showNextEWSPopup() {
        ++this.nextEWSIndex;
        this.exitChoice.setValue(this.nextEWSIndex + 1 < this.ewsList.length ? 0 : 1);
        if (this.nextEWSIndex >= this.ewsList.length) {
            this.tv.logger.main.log(1000000, "EWS.showNextEWSPopup() [%1] No EWS info found --> remove popup", (long)this.nextEWSIndex);
            return;
        }
        EWSInfo eWSInfo = this.ewsList[this.nextEWSIndex];
        this.tv.logger.main.log(1000000, "EWS.showNextEWSPopup() [%2] %1", (Object)eWSInfo, (long)this.nextEWSIndex);
        int n = this.getHMIType(eWSInfo.warningType);
        if (n == -1) {
            this.tv.logger.main.log(1000000, "EWS.showNextEWSPopup() type:%1 ignore call", (long)eWSInfo.warningType);
            this.showNextEWSPopup();
            return;
        }
        this.timeLabel.setText(this.toString(eWSInfo.warningTime));
        this.typeChoice.setValue(n);
        this.areaCodeList.clear();
        this.areaCodeList.setMaxRows(eWSInfo.areaCodeList.length);
        for (int i = 0; i < eWSInfo.areaCodeList.length; ++i) {
            this.areaCodeList.addRow(new IntegerListCell(this.getHMIAreaCode(eWSInfo.areaCodeList[i])));
        }
        ATIPServices.getHMIService().showPopup(20007);
    }

    private String toString(EWSTime eWSTime) {
        if (eWSTime == null || eWSTime.Hour == 99 || eWSTime.Minute == 99 || eWSTime.Hour < 0 || eWSTime.Minute < 0 || eWSTime.Hour > 23 || eWSTime.Minute > 59) {
            return "";
        }
        return eWSTime.Hour + ":" + (eWSTime.Minute < 10 ? "0" + eWSTime.Minute : Integer.toString(eWSTime.Minute));
    }

    private int getHMIType(int n) {
        switch (n) {
            case 2: {
                return 1;
            }
            case 3: {
                return 0;
            }
        }
        return -1;
    }

    private int getHMIAreaCode(int n) {
        int n2;
        switch (n) {
            case 845: {
                n2 = 0;
                break;
            }
            case 1445: {
                n2 = 1;
                break;
            }
            case 1834: {
                n2 = 2;
                break;
            }
            case 2261: {
                n2 = 3;
                break;
            }
            case 1689: {
                n2 = 4;
                break;
            }
            case 1363: {
                n2 = 5;
                break;
            }
            case 363: {
                n2 = 6;
                break;
            }
            case 1127: {
                n2 = 7;
                break;
            }
            case 1492: {
                n2 = 8;
                break;
            }
            case 1880: {
                n2 = 9;
                break;
            }
            case 2758: {
                n2 = 10;
                break;
            }
            case 3660: {
                n2 = 11;
                break;
            }
            case 430: {
                n2 = 12;
                break;
            }
            case 3177: {
                n2 = 13;
                break;
            }
            case 3640: {
                n2 = 14;
                break;
            }
            case 2443: {
                n2 = 15;
                break;
            }
            case 1611: {
                n2 = 16;
                break;
            }
            case 455: {
                n2 = 17;
                break;
            }
            case 2732: {
                n2 = 18;
                break;
            }
            case 1388: {
                n2 = 19;
                break;
            }
            case 1230: {
                n2 = 20;
                break;
            }
            case 1337: {
                n2 = 21;
                break;
            }
            case 1702: {
                n2 = 22;
                break;
            }
            case 2349: {
                n2 = 23;
                break;
            }
            case 3402: {
                n2 = 24;
                break;
            }
            case 2514: {
                n2 = 25;
                break;
            }
            case 2661: {
                n2 = 26;
                break;
            }
            case 2650: {
                n2 = 27;
                break;
            }
            case 2406: {
                n2 = 28;
                break;
            }
            case 732: {
                n2 = 29;
                break;
            }
            case 3300: {
                n2 = 30;
                break;
            }
            case 1434: {
                n2 = 31;
                break;
            }
            case 3250: {
                n2 = 32;
                break;
            }
            case 1652: {
                n2 = 33;
                break;
            }
            case 2707: {
                n2 = 34;
                break;
            }
            case 918: {
                n2 = 35;
                break;
            }
            case 3363: {
                n2 = 36;
                break;
            }
            case 795: {
                n2 = 37;
                break;
            }
            case 693: {
                n2 = 38;
                break;
            }
            case 2865: {
                n2 = 39;
                break;
            }
            case 2968: {
                n2 = 40;
                break;
            }
            case 3682: {
                n2 = 41;
                break;
            }
            case 2484: {
                n2 = 42;
                break;
            }
            case 413: {
                n2 = 43;
                break;
            }
            case 739: {
                n2 = 44;
                break;
            }
            case 1581: {
                n2 = 45;
                break;
            }
            case 2393: {
                n2 = 46;
                break;
            }
            case 2603: {
                n2 = 47;
                break;
            }
            case 2215: {
                n2 = 48;
                break;
            }
            case 3213: {
                n2 = 49;
                break;
            }
            case 3356: {
                n2 = 50;
                break;
            }
            case 3397: {
                n2 = 51;
                break;
            }
            case 882: {
                n2 = 52;
                break;
            }
            default: {
                n2 = 53;
            }
        }
        this.tv.logger.hmi.log(10000000, "EWS.getHMIAreaCode( %1 ) --> %2", (long)n, (long)n2);
        return n2;
    }
}

