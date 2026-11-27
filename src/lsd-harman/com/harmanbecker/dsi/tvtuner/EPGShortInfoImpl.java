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
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;

public final class EPGShortInfoImpl
extends EPGShortInfo
implements DSIStreamElement {
    public EPGShortInfoImpl() {
    }

    public EPGShortInfoImpl(long l, int n, String string, EPGShortProgramInfo ePGShortProgramInfo, EPGShortProgramInfo ePGShortProgramInfo2) {
        super(l, n, string, ePGShortProgramInfo, ePGShortProgramInfo2);
    }

    public EPGShortInfoImpl(EPGShortInfo ePGShortInfo) {
        super(ePGShortInfo.id, ePGShortInfo.tvtype, ePGShortInfo.stationName, ePGShortInfo.NowProgramInfo, ePGShortInfo.NextProgramInfo);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readLong();
        this.tvtype = dataInputStream.readInt();
        try {
            this.stationName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.stationName = "Invalid String";
        }
        EPGShortProgramInfoImpl ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl();
        ePGShortProgramInfoImpl.decodePayload(dataInputStream);
        this.NowProgramInfo = ePGShortProgramInfoImpl;
        EPGShortProgramInfoImpl ePGShortProgramInfoImpl2 = new EPGShortProgramInfoImpl();
        ePGShortProgramInfoImpl2.decodePayload(dataInputStream);
        this.NextProgramInfo = ePGShortProgramInfoImpl2;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        EPGShortProgramInfoImpl ePGShortProgramInfoImpl;
        dataOutputStream.writeLong(this.id);
        dataOutputStream.writeInt(this.tvtype);
        if (null != this.stationName) {
            dataOutputStream.writeUTF(this.stationName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.NowProgramInfo) {
            ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.NowProgramInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        } else {
            ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.NowProgramInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        }
        if (null != this.NextProgramInfo) {
            ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.NextProgramInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        } else {
            ePGShortProgramInfoImpl = new EPGShortProgramInfoImpl(this.NextProgramInfo);
            ePGShortProgramInfoImpl.encodePayload(dataOutputStream);
        }
        return true;
    }
}

