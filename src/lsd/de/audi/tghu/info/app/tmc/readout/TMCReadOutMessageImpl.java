/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCReadOutMessageImpl
implements TMCReadOutMessage {
    static final int READ_OUT_NEVER = -1;
    static final int READ_OUT_COMPLETELY = 3;
    static final int READ_OUT_ONCE = 1;
    private String roadName;
    private String roadNumber;
    private long messageId;
    private long distanceToAttentionPoint1;
    private long distanceToAttentionPoint2;
    private String[] eventText;
    private long distanceToTarget;
    private String readOutString;
    private long streetSignId;
    private int alreadReadOut = -1;
    private long versionInfo;
    private String directionOfRoad1;
    private String directionOfRoad2;
    private String startLocation;
    private String endLocation;
    private boolean isBidirectional;
    private boolean isArea;
    private boolean isUrban;

    public TMCReadOutMessageImpl(TmcMessageExt tmcMessageExt) {
        this.messageId = tmcMessageExt.getMessageID();
        this.roadName = tmcMessageExt.getRoadName();
        this.roadNumber = tmcMessageExt.getRoadNumber();
        this.distanceToAttentionPoint1 = tmcMessageExt.getAttentionPoint1();
        this.distanceToAttentionPoint2 = tmcMessageExt.getAttentionPoint2();
        this.eventText = tmcMessageExt.getEventText();
        this.distanceToTarget = tmcMessageExt.distanceToEvent;
        this.versionInfo = tmcMessageExt.getVersionInfo();
        this.streetSignId = tmcMessageExt.getStreetSignId();
        this.directionOfRoad1 = tmcMessageExt.getDirectionOfRoad1();
        this.directionOfRoad2 = tmcMessageExt.getDirectionOfRoad2();
        this.startLocation = tmcMessageExt.getStartLocation();
        this.endLocation = tmcMessageExt.getEndLocation();
        this.isBidirectional = tmcMessageExt.isBidirectional;
        this.isArea = tmcMessageExt.isArea;
        this.isUrban = tmcMessageExt.urbanFlag;
    }

    public String getRoadName() {
        return this.roadName;
    }

    public String getRoadNumber() {
        return this.roadNumber;
    }

    public long getMessageID() {
        return this.messageId;
    }

    public String getReadOutString() {
        return this.readOutString;
    }

    public void setReadOutString(String string) {
        this.readOutString = string;
    }

    public long getStreetSignId() {
        return this.streetSignId;
    }

    public int getReadOutState() {
        return this.alreadReadOut;
    }

    public void setReadOutState(int n) {
        this.alreadReadOut = n;
    }

    public long getDistanceToAttentionPoint1() {
        return this.distanceToAttentionPoint1;
    }

    public long getDistanceToAttentionPoint2() {
        return this.distanceToAttentionPoint2;
    }

    public String getDirectionOfRoad1() {
        return this.directionOfRoad1;
    }

    public String getDirectionOfRoad2() {
        return this.directionOfRoad2;
    }

    public String getEndLocation() {
        return this.endLocation;
    }

    public String getStartLocation() {
        return this.startLocation;
    }

    public long getDistanceToTarget() {
        return this.distanceToTarget;
    }

    public String[] getEventText() {
        return this.eventText;
    }

    public long getVersionInfo() {
        return this.versionInfo;
    }

    public boolean isBidirectional() {
        return this.isBidirectional;
    }

    public boolean isArea() {
        return this.isArea;
    }

    public boolean isUrban() {
        return this.isUrban;
    }

    public int hashCode() {
        return (int)(this.messageId ^ this.messageId >>> 32);
    }

    public boolean equals(Object object) {
        try {
            TMCReadOutMessageImpl tMCReadOutMessageImpl = (TMCReadOutMessageImpl)object;
            return this.messageId == tMCReadOutMessageImpl.getMessageID();
        }
        catch (Exception exception) {
            return false;
        }
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(200);
        stringBuffer.append(this.messageId);
        stringBuffer.append(", ");
        stringBuffer.append(this.getRoadName());
        stringBuffer.append(", ");
        stringBuffer.append(this.getDirectionOfRoad1());
        stringBuffer.append(", ");
        stringBuffer.append(this.getDirectionOfRoad2());
        stringBuffer.append(", ");
        stringBuffer.append("dist.to.target: ");
        stringBuffer.append(this.distanceToTarget);
        stringBuffer.append(", ");
        stringBuffer.append("dist.to.first.att.point: ");
        stringBuffer.append(this.distanceToAttentionPoint1);
        stringBuffer.append(", ");
        stringBuffer.append("dist.to.sec.att.point: ");
        stringBuffer.append(this.distanceToAttentionPoint2);
        stringBuffer.append(", ");
        stringBuffer.append("version.info: ");
        stringBuffer.append(this.versionInfo);
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }
}

