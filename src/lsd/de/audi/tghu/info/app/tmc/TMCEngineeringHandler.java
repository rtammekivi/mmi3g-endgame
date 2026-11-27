/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCEngineeringRow;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCEngineeringHandler {
    private LogChannel logCh;
    private AppTMC tmcApp;
    private boolean isEngineeringModeActive = false;

    TMCEngineeringHandler(AppTMC appTMC, LogChannel logChannel) {
        this.logCh = logChannel;
        this.tmcApp = appTMC;
    }

    void checkShowingEngineeringData() {
        this.logCh.log(10000000, 327959, this.isEngineeringModeActive);
        TmcMessageExt tmcMessageExt = this.tmcApp.getOverviewList().getMessageOfDetailView();
        if (tmcMessageExt == null) {
            this.logCh.log(10000000, 327960);
            return;
        }
        if (this.isEngineeringModeActive) {
            this.logCh.log(10000000, 327961);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            infoModelBank.tmcDetalList.clear();
            TMCEngineeringRow tMCEngineeringRow = new TMCEngineeringRow("ID=" + tmcMessageExt.getMessageID() + " Dist=" + tmcMessageExt.getDistanceToEvent());
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            if (tmcMessageExt.isOnRoute()) {
                tMCEngineeringRow = new TMCEngineeringRow("on route " + tmcMessageExt.getUrgent());
            } else {
                tMCEngineeringRow = new TMCEngineeringRow("off route " + tmcMessageExt.getUrgent());
            }
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            tMCEngineeringRow = new TMCEngineeringRow("Country:  tmc=" + (char)tmcMessageExt.countryCodeTMC);
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            tMCEngineeringRow = new TMCEngineeringRow(tmcMessageExt.roadClass);
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            tMCEngineeringRow = new TMCEngineeringRow("RoadName=" + tmcMessageExt.roadName + " nr=" + tmcMessageExt.roadNumber);
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            StringBuffer stringBuffer = new StringBuffer(50);
            stringBuffer.append("EC: ");
            int[] nArray = tmcMessageExt.getEventCode();
            if (nArray != null && nArray.length != 0) {
                for (int i = 0; i < nArray.length; ++i) {
                    stringBuffer.append(nArray[i]);
                    if (!(i == nArray.length - 1)) {
                        stringBuffer.append("/");
                    }
                }
            }
            tMCEngineeringRow = new TMCEngineeringRow(stringBuffer.toString());
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            tMCEngineeringRow = new TMCEngineeringRow("Raw: " + tmcMessageExt.rawData);
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
            tMCEngineeringRow = new TMCEngineeringRow("Length of segment: " + tmcMessageExt.getAffectedRoadLength());
            infoModelBank.tmcDetalList.addRow(tMCEngineeringRow.getCells());
        } else {
            this.logCh.log(10000000, 327962);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            infoModelBank.tmcDetalList.clear();
        }
    }

    void updateIsEngineeringMode(boolean bl) {
        this.logCh.log(10000000, 327963, bl);
        this.isEngineeringModeActive = bl;
        this.checkShowingEngineeringData();
    }
}

