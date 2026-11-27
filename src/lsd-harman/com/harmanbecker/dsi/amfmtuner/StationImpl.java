/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.amfmtuner.Station;

public final class StationImpl
extends Station
implements DSIStreamElement {
    public StationImpl() {
    }

    public StationImpl(String string, long l, int n, short s, short s2, int n2, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        super(string, l, n, s, s2, n2, bl, bl2, bl3, bl4, bl5, bl6);
    }

    public StationImpl(Station station) {
        super(station.name, station.frequency, station.pi, station.receptionQuality, station.ptyCode, station.waveband, station.rds, station.tp, station.ta, station.tmc, station.scrollingPS, station.hd);
    }

    public short getComponentType() {
        return 3;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        this.frequency = dataInputStream.readLong();
        this.pi = dataInputStream.readInt();
        this.receptionQuality = dataInputStream.readShort();
        this.ptyCode = dataInputStream.readShort();
        this.waveband = dataInputStream.readInt();
        this.rds = dataInputStream.readBoolean();
        this.tp = dataInputStream.readBoolean();
        this.ta = dataInputStream.readBoolean();
        this.tmc = dataInputStream.readBoolean();
        this.scrollingPS = dataInputStream.readBoolean();
        this.hd = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.frequency);
        dataOutputStream.writeInt(this.pi);
        dataOutputStream.writeShort(this.receptionQuality);
        dataOutputStream.writeShort(this.ptyCode);
        dataOutputStream.writeInt(this.waveband);
        dataOutputStream.writeBoolean(this.rds);
        dataOutputStream.writeBoolean(this.tp);
        dataOutputStream.writeBoolean(this.ta);
        dataOutputStream.writeBoolean(this.tmc);
        dataOutputStream.writeBoolean(this.scrollingPS);
        dataOutputStream.writeBoolean(this.hd);
        return true;
    }
}

