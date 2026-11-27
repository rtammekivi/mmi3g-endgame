/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.tvtuner.EPGFullProgramInfoImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;

public final class EPGFullInfoImpl
extends EPGFullInfo
implements DSIStreamElement {
    public EPGFullInfoImpl() {
    }

    public EPGFullInfoImpl(long l, int n, EPGFullProgramInfo ePGFullProgramInfo, EPGFullProgramInfo ePGFullProgramInfo2) {
        super(l, n, ePGFullProgramInfo, ePGFullProgramInfo2);
    }

    public EPGFullInfoImpl(EPGFullInfo ePGFullInfo) {
        super(ePGFullInfo.id, ePGFullInfo.tvtype, ePGFullInfo.NowProgramInfo, ePGFullInfo.NextProgramInfo);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readLong();
        this.tvtype = dataInputStream.readInt();
        EPGFullProgramInfoImpl ePGFullProgramInfoImpl = new EPGFullProgramInfoImpl();
        ePGFullProgramInfoImpl.decodePayload(dataInputStream);
        this.NowProgramInfo = ePGFullProgramInfoImpl;
        EPGFullProgramInfoImpl ePGFullProgramInfoImpl2 = new EPGFullProgramInfoImpl();
        ePGFullProgramInfoImpl2.decodePayload(dataInputStream);
        this.NextProgramInfo = ePGFullProgramInfoImpl2;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        EPGFullProgramInfoImpl ePGFullProgramInfoImpl;
        dataOutputStream.writeLong(this.id);
        dataOutputStream.writeInt(this.tvtype);
        if (null != this.NowProgramInfo) {
            ePGFullProgramInfoImpl = new EPGFullProgramInfoImpl(this.NowProgramInfo);
            ePGFullProgramInfoImpl.encodePayload(dataOutputStream);
        } else {
            ePGFullProgramInfoImpl = new EPGFullProgramInfoImpl(this.NowProgramInfo);
            ePGFullProgramInfoImpl.encodePayload(dataOutputStream);
        }
        if (null != this.NextProgramInfo) {
            ePGFullProgramInfoImpl = new EPGFullProgramInfoImpl(this.NextProgramInfo);
            ePGFullProgramInfoImpl.encodePayload(dataOutputStream);
        } else {
            ePGFullProgramInfoImpl = new EPGFullProgramInfoImpl(this.NextProgramInfo);
            ePGFullProgramInfoImpl.encodePayload(dataOutputStream);
        }
        return true;
    }
}

