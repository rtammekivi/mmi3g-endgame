/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.ManeuverElement;

public class TurnListElement {
    public long distance;
    public long eta;
    public ManeuverElement[] maneuver;
    public String turnToStreet;
    public String streetIconText;
    public int streetIconId;
    public int exitNumber;

    public TurnListElement() {
        this.distance = 0L;
        this.eta = 0L;
        this.maneuver = null;
        this.turnToStreet = null;
        this.streetIconText = null;
        this.streetIconId = 0;
        this.exitNumber = 0;
    }

    public TurnListElement(long l, long l2, ManeuverElement[] maneuverElementArray, String string, String string2, int n, int n2) {
        this.distance = l;
        this.eta = l2;
        this.maneuver = maneuverElementArray;
        this.turnToStreet = string;
        this.streetIconText = string2;
        this.streetIconId = n;
        this.exitNumber = n2;
    }

    public long getDistance() {
        return this.distance;
    }

    public long getEta() {
        return this.eta;
    }

    public ManeuverElement[] getManeuver() {
        return this.maneuver;
    }

    public String getTurnToStreet() {
        return this.turnToStreet;
    }

    public String getStreetIconText() {
        return this.streetIconText;
    }

    public int getStreetIconId() {
        return this.streetIconId;
    }

    public int getExitNumber() {
        return this.exitNumber;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TurnListElement(");
        stringWriter.write(String.valueOf(this.distance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.eta));
        stringWriter.write(",");
        if (null == this.maneuver) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.maneuver.length; ++i) {
                stringWriter.write(this.maneuver[i].toString());
            }
        }
        stringWriter.write(",");
        stringWriter.write(this.turnToStreet);
        stringWriter.write(",");
        stringWriter.write(this.streetIconText);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.streetIconId));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.exitNumber));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

