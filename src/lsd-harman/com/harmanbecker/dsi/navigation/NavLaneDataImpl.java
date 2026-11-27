/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavLaneData;

public final class NavLaneDataImpl
extends NavLaneData
implements DSIStreamElement {
    public NavLaneDataImpl() {
    }

    public NavLaneDataImpl(short s, byte by, boolean bl, byte by2, boolean bl2, byte by3, boolean bl3, byte by4, boolean bl4, byte by5, boolean bl5, byte by6, boolean bl6, short s2, short s3) {
        super(s, by, bl, by2, bl2, by3, bl3, by4, bl4, by5, bl5, by6, bl6, s2, s3);
    }

    public NavLaneDataImpl(NavLaneData navLaneData) {
        super(navLaneData.laneType, navLaneData.direction1, navLaneData.multiDirection1, navLaneData.direction2, navLaneData.multiDirection2, navLaneData.direction3, navLaneData.multiDirection3, navLaneData.direction4, navLaneData.multiDirection4, navLaneData.direction5, navLaneData.multiDirection5, navLaneData.direction6, navLaneData.multiDirection6, navLaneData.recommendation, navLaneData.laneshape);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 18;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.laneType = dataInputStream.readShort();
        this.direction1 = dataInputStream.readByte();
        this.multiDirection1 = dataInputStream.readBoolean();
        this.direction2 = dataInputStream.readByte();
        this.multiDirection2 = dataInputStream.readBoolean();
        this.direction3 = dataInputStream.readByte();
        this.multiDirection3 = dataInputStream.readBoolean();
        this.direction4 = dataInputStream.readByte();
        this.multiDirection4 = dataInputStream.readBoolean();
        this.direction5 = dataInputStream.readByte();
        this.multiDirection5 = dataInputStream.readBoolean();
        this.direction6 = dataInputStream.readByte();
        this.multiDirection6 = dataInputStream.readBoolean();
        this.recommendation = dataInputStream.readShort();
        this.laneshape = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.laneType);
        dataOutputStream.writeByte(this.direction1);
        dataOutputStream.writeBoolean(this.multiDirection1);
        dataOutputStream.writeByte(this.direction2);
        dataOutputStream.writeBoolean(this.multiDirection2);
        dataOutputStream.writeByte(this.direction3);
        dataOutputStream.writeBoolean(this.multiDirection3);
        dataOutputStream.writeByte(this.direction4);
        dataOutputStream.writeBoolean(this.multiDirection4);
        dataOutputStream.writeByte(this.direction5);
        dataOutputStream.writeBoolean(this.multiDirection5);
        dataOutputStream.writeByte(this.direction6);
        dataOutputStream.writeBoolean(this.multiDirection6);
        dataOutputStream.writeShort(this.recommendation);
        dataOutputStream.writeShort(this.laneshape);
        return true;
    }
}

