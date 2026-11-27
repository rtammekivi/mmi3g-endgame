/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LocationImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.NavPoiInfo;

public final class NavPoiInfoImpl
extends NavPoiInfo
implements DSIStreamElement {
    public NavPoiInfoImpl() {
    }

    public NavPoiInfoImpl(long l, long l2, Location[] locationArray) {
        super(l, l2, locationArray);
    }

    public NavPoiInfoImpl(NavPoiInfo navPoiInfo) {
        super(navPoiInfo.distance, navPoiInfo.remainingTime, navPoiInfo.poiLocations);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 36;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.distance = dataInputStream.readLong();
        this.remainingTime = dataInputStream.readLong();
        int n = dataInputStream.readInt();
        this.poiLocations = new Location[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                LocationImpl locationImpl = new LocationImpl();
                locationImpl.decodePayload(dataInputStream);
                this.poiLocations[i] = locationImpl;
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.distance);
        dataOutputStream.writeLong(this.remainingTime);
        if (null != this.poiLocations) {
            dataOutputStream.writeInt(this.poiLocations.length);
            for (int i = 0; i < this.poiLocations.length; ++i) {
                LocationImpl locationImpl = new LocationImpl(this.poiLocations[i]);
                locationImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

