/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.mapviewer.CPRectImpl;
import com.harmanbecker.dsi.navigation.LocationImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.Location;

public final class CPPosInfoImpl
extends CPPosInfo
implements DSIStreamElement {
    public CPPosInfoImpl() {
    }

    public CPPosInfoImpl(int n, long l, Location location, CPRect cPRect, String string) {
        super(n, l, location, cPRect, string);
    }

    public CPPosInfoImpl(CPPosInfo cPPosInfo) {
        super(cPPosInfo.eInfoType, cPPosInfo.ObjectId, cPPosInfo.tLocation, cPPosInfo.displayPosition, cPPosInfo.infoTxt);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 16;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.eInfoType = dataInputStream.readInt();
        this.ObjectId = dataInputStream.readLong();
        LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dataInputStream);
        this.tLocation = locationImpl;
        CPRectImpl cPRectImpl = new CPRectImpl();
        cPRectImpl.decodePayload(dataInputStream);
        this.displayPosition = cPRectImpl;
        try {
            this.infoTxt = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.infoTxt = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.eInfoType);
        dataOutputStream.writeLong(this.ObjectId);
        if (null != this.tLocation) {
            LocationImpl dSIStreamElement;
            (dSIStreamElement = new LocationImpl(this.tLocation)).encodePayload(dataOutputStream);
        } else {
            LocationImpl dSIStreamElement;
            (dSIStreamElement = new LocationImpl(this.tLocation)).encodePayload(dataOutputStream);
        }
        if (null != this.displayPosition) {
            CPRectImpl dSIStreamElement;
            (dSIStreamElement = new CPRectImpl(this.displayPosition)).encodePayload(dataOutputStream);
        } else {
            CPRectImpl dSIStreamElement;
            (dSIStreamElement = new CPRectImpl(this.displayPosition)).encodePayload(dataOutputStream);
        }
        if (null != this.infoTxt) {
            dataOutputStream.writeUTF(this.infoTxt);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

