/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.tvtuner.TimeImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;
import org.dsi.ifc.tvtuner.Time;

public final class EPGShortProgramInfoImpl
extends EPGShortProgramInfo
implements DSIStreamElement {
    public EPGShortProgramInfoImpl() {
    }

    public EPGShortProgramInfoImpl(String string, Time time, Time time2) {
        super(string, time, time2);
    }

    public EPGShortProgramInfoImpl(EPGShortProgramInfo ePGShortProgramInfo) {
        super(ePGShortProgramInfo.programInfo, ePGShortProgramInfo.startTime, ePGShortProgramInfo.endTime);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.programInfo = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.programInfo = "Invalid String";
        }
        TimeImpl timeImpl = new TimeImpl();
        timeImpl.decodePayload(dataInputStream);
        this.startTime = timeImpl;
        TimeImpl timeImpl2 = new TimeImpl();
        timeImpl2.decodePayload(dataInputStream);
        this.endTime = timeImpl2;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        TimeImpl timeImpl;
        if (null != this.programInfo) {
            dataOutputStream.writeUTF(this.programInfo);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.startTime) {
            timeImpl = new TimeImpl(this.startTime);
            timeImpl.encodePayload(dataOutputStream);
        } else {
            timeImpl = new TimeImpl(this.startTime);
            timeImpl.encodePayload(dataOutputStream);
        }
        if (null != this.endTime) {
            timeImpl = new TimeImpl(this.endTime);
            timeImpl.encodePayload(dataOutputStream);
        } else {
            timeImpl = new TimeImpl(this.endTime);
            timeImpl.encodePayload(dataOutputStream);
        }
        return true;
    }
}

