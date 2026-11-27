/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carsuspensioncontrol;

import java.io.StringWriter;

public class CharismaCapabilities {
    public int driveConcept;
    public int steering;
    public int suspensionControl;
    public int quattroSport;
    public int automaticGear;
    public int dynamicSteering;
    public int ambienceLight;
    public int activeSeat;
    public int steeringLight;
    public int sound;
    public int beltPretensioner;
    public int aCC;

    public CharismaCapabilities() {
        this.driveConcept = 0;
        this.steering = 0;
        this.suspensionControl = 0;
        this.quattroSport = 0;
        this.automaticGear = 0;
        this.dynamicSteering = 0;
        this.ambienceLight = 0;
        this.activeSeat = 0;
        this.steeringLight = 0;
        this.sound = 0;
        this.beltPretensioner = 0;
        this.aCC = 0;
    }

    public CharismaCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12) {
        this.driveConcept = n;
        this.steering = n2;
        this.suspensionControl = n3;
        this.quattroSport = n4;
        this.automaticGear = n5;
        this.dynamicSteering = n6;
        this.ambienceLight = n7;
        this.activeSeat = n8;
        this.steeringLight = n9;
        this.sound = n10;
        this.beltPretensioner = n11;
        this.aCC = n12;
    }

    public int getDriveConcept() {
        return this.driveConcept;
    }

    public int getSteering() {
        return this.steering;
    }

    public int getSuspensionControl() {
        return this.suspensionControl;
    }

    public int getQuattroSport() {
        return this.quattroSport;
    }

    public int getAutomaticGear() {
        return this.automaticGear;
    }

    public int getDynamicSteering() {
        return this.dynamicSteering;
    }

    public int getAmbienceLight() {
        return this.ambienceLight;
    }

    public int getActiveSeat() {
        return this.activeSeat;
    }

    public int getSteeringLight() {
        return this.steeringLight;
    }

    public int getSound() {
        return this.sound;
    }

    public int getBeltPretensioner() {
        return this.beltPretensioner;
    }

    public int getACC() {
        return this.aCC;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CharismaCapabilities(");
        stringWriter.write(String.valueOf(this.driveConcept));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.steering));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.suspensionControl));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.quattroSport));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.automaticGear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dynamicSteering));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ambienceLight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.activeSeat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.steeringLight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sound));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.beltPretensioner));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aCC));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

