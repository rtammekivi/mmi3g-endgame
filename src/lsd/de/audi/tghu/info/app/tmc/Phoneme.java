/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

public class Phoneme {
    private String roadName;
    private String directionOfRoad1;
    private String directionOfRoad2;
    private String startLocation;
    private String endLocation;

    public Phoneme(String string, String string2, String string3, String string4, String string5) {
        this.roadName = string;
        this.directionOfRoad1 = string2;
        this.directionOfRoad2 = string3;
        this.startLocation = string4;
        this.endLocation = string5;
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

    public String getRoadName() {
        return this.roadName;
    }

    public String getStartLocation() {
        return this.startLocation;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("[");
        stringBuffer.append(this.roadName);
        stringBuffer.append(", ");
        stringBuffer.append(this.directionOfRoad1);
        stringBuffer.append(", ");
        stringBuffer.append(this.directionOfRoad2);
        stringBuffer.append(", ");
        stringBuffer.append(this.startLocation);
        stringBuffer.append(", ");
        stringBuffer.append(this.endLocation);
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

