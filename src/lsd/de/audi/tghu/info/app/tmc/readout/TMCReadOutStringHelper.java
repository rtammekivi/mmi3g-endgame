// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc.readout;

import de.audi.tghu.info.app.tmc.TMCCalculationHelper;
import de.audi.atip.hmi.HMIService;

public class TMCReadOutStringHelper
{
    private static final String SPACE = " ";
    private static final String NULL_EVENT = "null event";
    private HMIService hmiService;
    
    public TMCReadOutStringHelper(final HMIService hmiService) {
        this.hmiService = hmiService;
    }
    
    void createStringForOnRouteMsgFirstAttentionPoint(final TMCReadOutMessageImpl tmcReadOutMessageImpl, final long n) {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(this.hmiService.getText(57007));
        sb.append(" ");
        sb.append(TMCCalculationHelper.calculateDistance(n - tmcReadOutMessageImpl.getDistanceToTarget()));
        sb.append(" ");
        if (tmcReadOutMessageImpl.getEventText().length < 1) {
            sb.append("null event");
        }
        else {
            sb.append(tmcReadOutMessageImpl.getEventText()[0]);
        }
        sb.append(" ");
        sb.append(this.hmiService.getText(57009));
        sb.append(" ");
        sb.append(tmcReadOutMessageImpl.getRoadNumber());
        sb.append(".");
        tmcReadOutMessageImpl.setReadOutString(sb.toString().toLowerCase());
    }
    
    void createStringForOnRouteMsgSecondAttentionPoint(final TMCReadOutMessageImpl tmcReadOutMessageImpl, final long n) {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(this.hmiService.getText(57010));
        sb.append(" ");
        if (tmcReadOutMessageImpl.getEventText().length < 1) {
            sb.append("null event");
        }
        else {
            sb.append(tmcReadOutMessageImpl.getEventText()[0]);
        }
        sb.append(" ");
        sb.append(this.hmiService.getText(57011));
        sb.append(".");
        tmcReadOutMessageImpl.setReadOutString(sb.toString().toLowerCase());
    }
    
    void createStringForOnRoadMsg(final TMCReadOutMessageImpl tmcReadOutMessageImpl) {
        final StringBuffer sb = new StringBuffer(150);
        if (tmcReadOutMessageImpl.getRoadName() != null && !tmcReadOutMessageImpl.getRoadName().equals("")) {
            sb.append(tmcReadOutMessageImpl.getRoadName());
            sb.append(", ");
        }
        if (tmcReadOutMessageImpl.isArea()) {
            sb.append(this.hmiService.getText(57006));
            sb.append(" ");
        }
        else if (tmcReadOutMessageImpl.isUrban()) {
            sb.append(this.hmiService.getText(57013));
            sb.append(" ");
        }
        sb.append(tmcReadOutMessageImpl.getDirectionOfRoad1());
        sb.append(" ");
        if (tmcReadOutMessageImpl.getDirectionOfRoad2() != null && !tmcReadOutMessageImpl.getDirectionOfRoad2().equals("")) {
            sb.append(this.hmiService.getText(57003));
            sb.append(" ");
            sb.append(tmcReadOutMessageImpl.getDirectionOfRoad2());
            sb.append(" ");
        }
        if (tmcReadOutMessageImpl.getStartLocation() != null && !tmcReadOutMessageImpl.getStartLocation().equals("") && tmcReadOutMessageImpl.getEndLocation() != null && !tmcReadOutMessageImpl.getEndLocation().equals("")) {
            sb.append(this.hmiService.getText(57001));
            sb.append(" ");
            sb.append(tmcReadOutMessageImpl.getStartLocation());
            sb.append(" ");
            sb.append(this.hmiService.getText(57000));
            sb.append(" ");
            sb.append(tmcReadOutMessageImpl.getEndLocation());
            sb.append(" ");
        }
        else if (tmcReadOutMessageImpl.getStartLocation() != null && !tmcReadOutMessageImpl.getStartLocation().equals("")) {
            sb.append(tmcReadOutMessageImpl.getStartLocation());
            sb.append(" ");
        }
        else if (tmcReadOutMessageImpl.getEndLocation() != null && !tmcReadOutMessageImpl.getEndLocation().equals("")) {
            sb.append(tmcReadOutMessageImpl.getEndLocation());
            sb.append(" ");
        }
        if (tmcReadOutMessageImpl.isBidirectional()) {
            sb.append(this.hmiService.getText(57002));
            sb.append(" ");
        }
        final String[] eventText = tmcReadOutMessageImpl.getEventText();
        if (eventText.length > 1) {
            sb.append(": ");
            for (int i = 1; i < eventText.length; ++i) {
                sb.append(eventText[i]);
                if (i < eventText.length - 1) {
                    sb.append(", ");
                }
            }
        }
        sb.append(".");
        tmcReadOutMessageImpl.setReadOutString(sb.toString().toLowerCase());
    }
}
