/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.StationInfo;

public final class StationInfoImpl
extends StationInfo
implements DSIStreamElement {
    public StationInfoImpl() {
    }

    public StationInfoImpl(short s, short s2, String string, String string2, int n, short s3) {
        super(s, s2, string, string2, n, s3);
    }

    public StationInfoImpl(StationInfo stationInfo) {
        super(stationInfo.StationNumber, stationInfo.SID, stationInfo.ShortLabel, stationInfo.FullLabel, stationInfo.Subsription, stationInfo.CategoryNumber);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.StationNumber = dataInputStream.readShort();
        this.SID = dataInputStream.readShort();
        try {
            this.ShortLabel = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortLabel = "Invalid String";
        }
        try {
            this.FullLabel = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.FullLabel = "Invalid String";
        }
        this.Subsription = dataInputStream.readInt();
        this.CategoryNumber = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.StationNumber);
        dataOutputStream.writeShort(this.SID);
        if (null != this.ShortLabel) {
            dataOutputStream.writeUTF(this.ShortLabel);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.FullLabel) {
            dataOutputStream.writeUTF(this.FullLabel);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.Subsription);
        dataOutputStream.writeShort(this.CategoryNumber);
        return true;
    }
}

