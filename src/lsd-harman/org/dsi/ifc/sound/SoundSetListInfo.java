/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class SoundSetListInfo {
    public boolean Normal;
    public boolean Front;
    public boolean Rear;
    public boolean SurroundFront;
    public boolean SurroundRear;
    public boolean All;
    public boolean Symmetric;
    public boolean Driver;
    public boolean ShowRoomMode;
    public boolean SurroundNormal;
    public boolean SurroundDriver;
    public boolean SurroundAll;

    public SoundSetListInfo() {
        this.Normal = false;
        this.Front = false;
        this.Rear = false;
        this.SurroundFront = false;
        this.SurroundRear = false;
        this.All = false;
        this.Symmetric = false;
        this.Driver = false;
        this.ShowRoomMode = false;
        this.SurroundNormal = false;
        this.SurroundDriver = false;
        this.SurroundAll = false;
    }

    public SoundSetListInfo(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12) {
        this.Normal = bl;
        this.Front = bl2;
        this.Rear = bl3;
        this.SurroundFront = bl4;
        this.SurroundRear = bl5;
        this.All = bl6;
        this.Symmetric = bl7;
        this.Driver = bl8;
        this.ShowRoomMode = bl9;
        this.SurroundNormal = bl10;
        this.SurroundDriver = bl11;
        this.SurroundAll = bl12;
    }

    public boolean isNormal() {
        return this.Normal;
    }

    public boolean isFront() {
        return this.Front;
    }

    public boolean isRear() {
        return this.Rear;
    }

    public boolean isSurroundFront() {
        return this.SurroundFront;
    }

    public boolean isSurroundRear() {
        return this.SurroundRear;
    }

    public boolean isAll() {
        return this.All;
    }

    public boolean isSymmetric() {
        return this.Symmetric;
    }

    public boolean isDriver() {
        return this.Driver;
    }

    public boolean isShowRoomMode() {
        return this.ShowRoomMode;
    }

    public boolean isSurroundNormal() {
        return this.SurroundNormal;
    }

    public boolean isSurroundDriver() {
        return this.SurroundDriver;
    }

    public boolean isSurroundAll() {
        return this.SurroundAll;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SoundSetListInfo(");
        stringWriter.write(String.valueOf(this.Normal));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Front));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Rear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SurroundFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SurroundRear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.All));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Symmetric));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Driver));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ShowRoomMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SurroundNormal));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SurroundDriver));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SurroundAll));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

