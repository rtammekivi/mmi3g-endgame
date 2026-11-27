/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.combi;

import de.audi.atip.hmi.combi.AbstractCombiElement;
import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiIntegerElement;
import de.audi.atip.hmi.combi.CombiRGIElement;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.log.LogChannel;

public class CombiElementBank {
    private static CombiElementBank combiElementBank;
    private CombiTextElement statusTopComplete;
    private CombiTextElement statusTopCenter;
    private CombiTextElement statusBottomComplete;
    private CombiTextElement statusBottomCenter;
    private CombiTextElement receptionBarElement;
    private boolean receptionBarElementAvailable;
    private CombiCursorBarElement cursorBarElement;
    private CombiTextElement listHeader;
    private CombiTextElement listElement1;
    private CombiTextElement listElement2;
    private CombiTextElement listElement3;
    private CombiTextElement listElement4;
    private CombiRGIElement rgiElement;
    private CombiTextElement navStreetName;
    private CombiTextElement navDistToManeuver;
    private CombiTextElement navDistToDestination;
    private CombiTextElement navTimeToArrival;
    private CombiIntegerElement navDistanceBar;
    private CombiIntegerElement style;

    private CombiElementBank() {
        this.initialize();
    }

    private final void initialize() {
        this.statusTopComplete = new CombiTextElement();
        this.statusTopCenter = new CombiTextElement();
        this.statusBottomCenter = new CombiTextElement();
        this.statusBottomComplete = new CombiTextElement();
        this.receptionBarElement = new CombiTextElement();
        this.receptionBarElementAvailable = false;
        this.cursorBarElement = new CombiCursorBarElement();
        this.listHeader = new CombiTextElement();
        this.listElement1 = new CombiTextElement();
        this.listElement2 = new CombiTextElement();
        this.listElement3 = new CombiTextElement();
        this.listElement4 = new CombiTextElement();
        this.rgiElement = new CombiRGIElement();
        this.navStreetName = new CombiTextElement();
        this.navDistToManeuver = new CombiTextElement();
        this.navDistToDestination = new CombiTextElement();
        this.navTimeToArrival = new CombiTextElement();
        this.navDistanceBar = new CombiIntegerElement();
        this.navDistanceBar.value = -1;
        this.style = new CombiIntegerElement();
        this.style.value = -1;
    }

    public static final synchronized CombiElementBank getInstance() {
        if (combiElementBank == null) {
            combiElementBank = new CombiElementBank();
        }
        return combiElementBank;
    }

    public final int size() {
        return 21;
    }

    public final AbstractCombiElement getCombiElementAt(int n) {
        switch (n) {
            case 9: {
                return this.statusTopComplete;
            }
            case 11: {
                return this.statusTopCenter;
            }
            case 13: {
                return this.statusBottomComplete;
            }
            case 15: {
                return this.statusBottomCenter;
            }
            case 0: {
                return this.listHeader;
            }
            case 1: {
                return this.listElement1;
            }
            case 2: {
                return this.listElement2;
            }
            case 3: {
                return this.listElement3;
            }
            case 4: {
                return this.listElement4;
            }
            case 5: {
                return this.navStreetName;
            }
            case 7: {
                return this.navDistToDestination;
            }
            case 6: {
                return this.navDistToManeuver;
            }
            case 8: {
                return this.navTimeToArrival;
            }
            case 12: {
                return this.receptionBarElement;
            }
            case 18: {
                return this.navDistanceBar;
            }
            case 17: {
                return this.rgiElement;
            }
            case 19: {
                return this.cursorBarElement;
            }
            case 20: {
                return this.style;
            }
        }
        return null;
    }

    public final CombiTextElement getTextElementAt(int n) {
        switch (n) {
            case 9: {
                return this.statusTopComplete;
            }
            case 11: {
                return this.statusTopCenter;
            }
            case 12: {
                return this.receptionBarElement;
            }
            case 13: {
                return this.statusBottomComplete;
            }
            case 15: {
                return this.statusBottomCenter;
            }
            case 0: {
                return this.listHeader;
            }
            case 1: {
                return this.listElement1;
            }
            case 2: {
                return this.listElement2;
            }
            case 3: {
                return this.listElement3;
            }
            case 4: {
                return this.listElement4;
            }
            case 5: {
                return this.navStreetName;
            }
            case 6: {
                return this.navDistToManeuver;
            }
            case 7: {
                return this.navDistToDestination;
            }
            case 8: {
                return this.navTimeToArrival;
            }
        }
        System.err.println("CombiElementBank.getTextElementAt - Invalid logical ID: " + n);
        return null;
    }

    public final CombiRGIElement getRGIElement() {
        return this.rgiElement;
    }

    public final CombiIntegerElement getIntegerElementAt(int n) {
        switch (n) {
            case 18: {
                return this.navDistanceBar;
            }
            case 20: {
                return this.style;
            }
        }
        System.err.println("CombiElementBank.getIntegerElementAt - Invalid logical ID: " + n);
        return null;
    }

    public final CombiCursorBarElement getCursorBarElement() {
        return this.cursorBarElement;
    }

    public final boolean isReceptionBarElementAvailable() {
        return this.receptionBarElementAvailable;
    }

    public final void setReceptionBarElementAvailable(boolean bl) {
        this.receptionBarElementAvailable = bl;
    }

    public final void resetCombiElements(int n) {
        this.statusTopComplete.reset();
        this.statusTopCenter.reset();
        this.statusBottomCenter.reset();
        this.statusBottomComplete.reset();
        this.receptionBarElement.reset();
        switch (n) {
            case 1: {
                this.rgiElement.reset();
                this.navStreetName.reset();
                this.navDistToManeuver.reset();
                this.navDistToDestination.reset();
                this.navTimeToArrival.reset();
                this.navDistanceBar.reset();
                break;
            }
            case 2: {
                this.cursorBarElement.reset();
                this.listHeader.reset();
                this.listElement1.reset();
                this.listElement2.reset();
                this.listElement3.reset();
                this.listElement4.reset();
                break;
            }
            default:
        }
    }

    public final void invalidateAllCombiElements() {
        this.statusTopComplete.dirty = false;
        this.statusTopCenter.dirty = false;
        this.statusBottomCenter.dirty = false;
        this.statusBottomComplete.dirty = false;
        this.receptionBarElement.dirty = false;
        this.cursorBarElement.dirty = false;
        this.listHeader.dirty = false;
        this.listElement1.dirty = false;
        this.listElement2.dirty = false;
        this.listElement3.dirty = false;
        this.listElement4.dirty = false;
        this.rgiElement.dirty = false;
        this.navStreetName.dirty = false;
        this.navDistToManeuver.dirty = false;
        this.navDistToDestination.dirty = false;
        this.navTimeToArrival.dirty = false;
        this.navDistanceBar.dirty = false;
        this.style.dirty = false;
    }

    public final boolean containsDirtyCombiElements() {
        boolean bl = false;
        bl |= this.statusTopComplete.dirty;
        bl |= this.statusTopCenter.dirty;
        bl |= this.statusBottomComplete.dirty;
        bl |= this.statusBottomCenter.dirty;
        bl |= this.receptionBarElement.dirty;
        bl |= this.cursorBarElement.dirty;
        bl |= this.listHeader.dirty;
        bl |= this.listElement1.dirty;
        bl |= this.listElement2.dirty;
        bl |= this.listElement3.dirty;
        bl |= this.listElement4.dirty;
        bl |= this.rgiElement.dirty;
        bl |= this.navStreetName.dirty;
        bl |= this.navDistToManeuver.dirty;
        bl |= this.navDistToDestination.dirty;
        bl |= this.navTimeToArrival.dirty;
        bl |= this.navDistanceBar.dirty;
        return bl |= this.style.dirty;
    }

    public final void logDirtyElements(LogChannel logChannel, int n) {
        logChannel.log(n, 1966084, this.receptionBarElementAvailable);
        if (this.style.dirty) {
            logChannel.log(n, 1966085, (Object)this.style);
        }
        if (this.statusTopComplete.dirty) {
            logChannel.log(n, 1966086, (Object)this.statusTopComplete);
        }
        if (this.statusTopCenter.dirty) {
            logChannel.log(n, 1966087, (Object)this.statusTopCenter);
        }
        if (this.statusBottomComplete.dirty) {
            logChannel.log(n, 1966088, (Object)this.statusBottomComplete);
        }
        if (this.statusBottomCenter.dirty) {
            logChannel.log(n, 1966089, (Object)this.statusBottomCenter);
        }
        if (this.receptionBarElement.dirty) {
            logChannel.log(n, 1966090, (Object)this.receptionBarElement);
        }
        if (this.style.value == 5) {
            logChannel.log(n, 1966091);
            if (this.rgiElement.dirty) {
                logChannel.log(n, 1966092, (Object)this.rgiElement);
            }
            if (this.navStreetName.dirty) {
                logChannel.log(n, 1966093, (Object)this.navStreetName);
            }
            if (this.navDistToManeuver.dirty) {
                logChannel.log(n, 0x1E000E, (Object)this.navDistToManeuver);
            }
            if (this.navDistToDestination.dirty) {
                logChannel.log(n, 1966095, (Object)this.navDistToDestination);
            }
            if (this.navTimeToArrival.dirty) {
                logChannel.log(n, 0x1E0010, (Object)this.navTimeToArrival);
            }
            if (this.navDistanceBar.dirty) {
                logChannel.log(n, 0x1E0011, (Object)this.navDistanceBar);
            }
        } else {
            logChannel.log(n, 1966098);
            if (this.cursorBarElement.dirty) {
                logChannel.log(n, 1966099, (Object)this.cursorBarElement);
            }
            if (this.listHeader.dirty) {
                logChannel.log(n, 1966100, (Object)this.listHeader);
            }
            if (this.listElement1.dirty) {
                logChannel.log(n, 1966101, (Object)this.listElement1);
            }
            if (this.listElement2.dirty) {
                logChannel.log(n, 1966102, (Object)this.listElement2);
            }
            if (this.listElement3.dirty) {
                logChannel.log(n, 1966103, (Object)this.listElement3);
            }
            if (this.listElement4.dirty) {
                logChannel.log(n, 1966104, (Object)this.listElement4);
            }
        }
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("STATUS:\n");
        stringBuffer.append("style: ").append(this.style.value).append("\t dirty: ").append(this.style.dirty).append("\n");
        stringBuffer.append("statusTopComplete: ").append(this.statusTopComplete.text).append("\t dirty: ").append(this.statusTopComplete.dirty).append("\n");
        stringBuffer.append("statusTopCenter: ").append(this.statusTopCenter.text).append("\t dirty: ").append(this.statusTopCenter.dirty).append("\n");
        stringBuffer.append("statusBottomComplete: ").append(this.statusBottomComplete.text).append("\t dirty: ").append(this.statusBottomComplete.dirty).append("\n");
        stringBuffer.append("statusBottomCenter: ").append(this.statusBottomCenter.text).append("\t dirty: ").append(this.statusBottomCenter.dirty).append("\n");
        stringBuffer.append("receptionBarElement: ").append(this.receptionBarElement.text).append("\t dirty: ").append(this.receptionBarElement.dirty).append("\n");
        stringBuffer.append("receptionBarElementAvailable: ").append(this.receptionBarElementAvailable).append("\n");
        stringBuffer.append("\n");
        stringBuffer.append("NAVI:\n");
        stringBuffer.append("rgiElement: ").append(this.rgiElement.rgiStream).append("\t dirty: ").append(this.rgiElement.dirty).append("\n");
        stringBuffer.append("navStreetName: ").append(this.navStreetName.text).append("\t dirty: ").append(this.navStreetName.dirty).append("\n");
        stringBuffer.append("navDistToManeuver: ").append(this.navDistToManeuver.text).append("\t dirty: ").append(this.navDistToManeuver.dirty).append("\n");
        stringBuffer.append("navDistToDestination: ").append(this.navDistToDestination.text).append("\t dirty: ").append(this.navDistToDestination.dirty).append("\n");
        stringBuffer.append("navTimeToArrival: ").append(this.navTimeToArrival.text).append("\t dirty: ").append(this.navTimeToArrival.dirty).append("\n");
        stringBuffer.append("navDistanceBar: ").append(this.navDistanceBar.value).append("\t dirty: ").append(this.navDistanceBar.dirty).append("\n");
        stringBuffer.append("\n");
        stringBuffer.append("LIST:\n");
        stringBuffer.append("cursorBarElement: ").append(this.cursorBarElement.position).append("\t dirty: ").append(this.cursorBarElement.dirty).append("\n");
        stringBuffer.append("listHeader: ").append(this.listHeader.text).append("\t dirty: ").append(this.listHeader.dirty).append("\n");
        stringBuffer.append("listElement1: ").append(this.listElement1.text).append("\t dirty: ").append(this.listElement1.dirty).append("\n");
        stringBuffer.append("listElement2: ").append(this.listElement2.text).append("\t dirty: ").append(this.listElement2.dirty).append("\n");
        stringBuffer.append("listElement3: ").append(this.listElement3.text).append("\t dirty: ").append(this.listElement3.dirty).append("\n");
        stringBuffer.append("listElement4: ").append(this.listElement4.text).append("\t dirty: ").append(this.listElement4.dirty).append("\n");
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }
}

