/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.tvtuner.EPGShortProgramInfoImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;

public final class EPGFullProgramInfoImpl
extends EPGFullProgramInfo
implements DSIStreamElement {
    public EPGFullProgramInfoImpl() {
    }

    public EPGFullProgramInfoImpl(EPGShortProgramInfo ePGShortProgramInfo, int n, short s, short s2, int n2, String string, String string2, String string3, String string4) {
        super(ePGShortProgramInfo, n, s, s2, n2, string, string2, string3, string4);
    }

    public EPGFullProgramInfoImpl(EPGFullProgramInfo ePGFullProgramInfo) {
        super(ePGFullProgramInfo.shortInfo, ePGFullProgramInfo.contentGroup, ePGFullProgramInfo.contentDetail, ePGFullProgramInfo.parentalRating, ePGFullProgramInfo.payTVMode, ePGFullProgramInfo.epgPage1, ePGFullProgramInfo.epgPage2, ePGFullProgramInfo.epgPage3, ePGFullProgramInfo.epgPage4);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        EPGShortProgramInfoImpl ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl();
        ePGShortProgramInfoImpl.decodePayload(dataInputStream);
        this.shortInfo = ePGShortProgramInfoImpl;
        this.contentGroup = dataInputStream.readInt();
        this.contentDetail = dataInputStream.readShort();
        this.parentalRating = dataInputStream.readShort();
        this.payTVMode = dataInputStream.readInt();
        try {
            this.epgPage1 = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.epgPage1 = "Invalid String";
        }
        try {
            this.epgPage2 = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.epgPage2 = "Invalid String";
        }
        try {
            this.epgPage3 = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.epgPage3 = "Invalid String";
        }
        try {
            this.epgPage4 = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.epgPage4 = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.shortInfo) {
            EPGShortProgramInfoImpl ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.shortInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        } else {
            EPGShortProgramInfoImpl ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.shortInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.contentGroup);
        dataOutputStream.writeShort(this.contentDetail);
        dataOutputStream.writeShort(this.parentalRating);
        dataOutputStream.writeInt(this.payTVMode);
        if (null != this.epgPage1) {
            dataOutputStream.writeUTF(this.epgPage1);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.epgPage2) {
            dataOutputStream.writeUTF(this.epgPage2);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.epgPage3) {
            dataOutputStream.writeUTF(this.epgPage3);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.epgPage4) {
            dataOutputStream.writeUTF(this.epgPage4);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

