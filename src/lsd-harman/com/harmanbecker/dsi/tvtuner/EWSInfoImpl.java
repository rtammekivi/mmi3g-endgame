/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.tvtuner.EWSTimeImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EWSTime;

public final class EWSInfoImpl
extends EWSInfo
implements DSIStreamElement {
    public EWSInfoImpl() {
    }

    public EWSInfoImpl(long l, EWSTime eWSTime, int n, int n2, short[] sArray) {
        super(l, eWSTime, n, n2, sArray);
    }

    public EWSInfoImpl(EWSInfo eWSInfo) {
        super(eWSInfo.id, eWSInfo.warningTime, eWSInfo.warningType, eWSInfo.affectedArea, eWSInfo.areaCodeList);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 15;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readLong();
        EWSTimeImpl eWSTimeImpl = new EWSTimeImpl();
        eWSTimeImpl.decodePayload(dataInputStream);
        this.warningTime = eWSTimeImpl;
        this.warningType = dataInputStream.readInt();
        this.affectedArea = dataInputStream.readInt();
        int n = dataInputStream.readInt();
        this.areaCodeList = new short[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.areaCodeList[i] = dataInputStream.readShort();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.id);
        if (null != this.warningTime) {
            EWSTimeImpl eWSTimeImpl;
            (eWSTimeImpl = new EWSTimeImpl(this.warningTime)).encodePayload(dataOutputStream);
        } else {
            EWSTimeImpl eWSTimeImpl;
            (eWSTimeImpl = new EWSTimeImpl(this.warningTime)).encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.warningType);
        dataOutputStream.writeInt(this.affectedArea);
        if (null != this.areaCodeList) {
            dataOutputStream.writeInt(this.areaCodeList.length);
            for (int i = 0; i < this.areaCodeList.length; ++i) {
                dataOutputStream.writeShort(this.areaCodeList[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

