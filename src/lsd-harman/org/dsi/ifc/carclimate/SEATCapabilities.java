/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class SEATCapabilities {
    public int seatheaterFront;
    public int seatheaterRear;
    public int seatVentilationFront;
    public int seatVentilationRear;

    public SEATCapabilities() {
        this.seatheaterFront = 0;
        this.seatheaterRear = 0;
        this.seatVentilationFront = 0;
        this.seatVentilationRear = 0;
    }

    public SEATCapabilities(int n, int n2, int n3, int n4) {
        this.seatheaterFront = n;
        this.seatheaterRear = n2;
        this.seatVentilationFront = n3;
        this.seatVentilationRear = n4;
    }

    public int getSeatheaterFront() {
        return this.seatheaterFront;
    }

    public int getSeatheaterRear() {
        return this.seatheaterRear;
    }

    public int getSeatVentilationFront() {
        return this.seatVentilationFront;
    }

    public int getSeatVentilationRear() {
        return this.seatVentilationRear;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SEATCapabilities(");
        stringWriter.write(String.valueOf(this.seatheaterFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatheaterRear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatVentilationFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatVentilationRear));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

