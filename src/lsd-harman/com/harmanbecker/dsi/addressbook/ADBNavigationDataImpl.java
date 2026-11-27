/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LocationImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.navigation.Location;

public final class ADBNavigationDataImpl
extends ADBNavigationData
implements DSIStreamElement {
    public ADBNavigationDataImpl() {
    }

    public ADBNavigationDataImpl(long l, long l2, boolean bl, Location location, long l3, String string, String string2, String string3) {
        super(l, l2, bl, location, l3, string, string2, string3);
    }

    public ADBNavigationDataImpl(ADBNavigationData aDBNavigationData) {
        super(aDBNavigationData.naviID, aDBNavigationData.naviType, aDBNavigationData.topDestination, aDBNavigationData.naviLocation, aDBNavigationData.version, aDBNavigationData.geoPosition, aDBNavigationData.street, aDBNavigationData.locality);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.naviID = dataInputStream.readLong();
        this.naviType = dataInputStream.readLong();
        this.topDestination = dataInputStream.readBoolean();
        LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dataInputStream);
        this.naviLocation = locationImpl;
        this.version = dataInputStream.readLong();
        try {
            this.geoPosition = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.geoPosition = "Invalid String";
        }
        try {
            this.street = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.street = "Invalid String";
        }
        try {
            this.locality = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.locality = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.naviID);
        dataOutputStream.writeLong(this.naviType);
        dataOutputStream.writeBoolean(this.topDestination);
        if (null != this.naviLocation) {
            LocationImpl locationImpl = new LocationImpl(this.naviLocation);
            locationImpl.encodePayload(dataOutputStream);
        } else {
            LocationImpl locationImpl = new LocationImpl(this.naviLocation);
            locationImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeLong(this.version);
        if (null != this.geoPosition) {
            dataOutputStream.writeUTF(this.geoPosition);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.street) {
            dataOutputStream.writeUTF(this.street);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.locality) {
            dataOutputStream.writeUTF(this.locality);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

