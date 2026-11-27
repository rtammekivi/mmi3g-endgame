/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carparkingsystem;

import java.io.StringWriter;

public class ParkingSystemCapabilities {
    public int parkingSystemFront;
    public int parkingSystemRear;
    public int opticalParkingSystem;
    public int rearviewCamera;
    public int aPSMute;
    public int entertainmentVolume;
    public int sideviewCamera;

    public ParkingSystemCapabilities() {
        this.parkingSystemFront = 0;
        this.parkingSystemRear = 0;
        this.opticalParkingSystem = 0;
        this.rearviewCamera = 0;
        this.aPSMute = 0;
        this.entertainmentVolume = 0;
        this.sideviewCamera = 0;
    }

    public ParkingSystemCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.parkingSystemFront = n;
        this.parkingSystemRear = n2;
        this.opticalParkingSystem = n3;
        this.rearviewCamera = n4;
        this.aPSMute = n5;
        this.entertainmentVolume = n6;
        this.sideviewCamera = n7;
    }

    public int getParkingSystemFront() {
        return this.parkingSystemFront;
    }

    public int getParkingSystemRear() {
        return this.parkingSystemRear;
    }

    public int getOpticalParkingSystem() {
        return this.opticalParkingSystem;
    }

    public int getRearviewCamera() {
        return this.rearviewCamera;
    }

    public int getAPSMute() {
        return this.aPSMute;
    }

    public int getEntertainmentVolume() {
        return this.entertainmentVolume;
    }

    public int getSideviewCamera() {
        return this.sideviewCamera;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ParkingSystemCapabilities(");
        stringWriter.write(String.valueOf(this.parkingSystemFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.parkingSystemRear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.opticalParkingSystem));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearviewCamera));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aPSMute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entertainmentVolume));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sideviewCamera));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

