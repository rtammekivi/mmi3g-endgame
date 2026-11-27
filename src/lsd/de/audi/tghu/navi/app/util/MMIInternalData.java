/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import java.util.HashMap;
import java.util.Iterator;
import java.util.Map;
import org.dsi.ifc.navigation.Location;

public class MMIInternalData {
    private static final String MMI_INTERNAL_DATA_SEPARATOR = "@@";
    private static final String MMI_INTERNAL_DATA_KEY_VALUE_SEPARATOR = "=";
    public static final String KEY_TITLE = "Title";
    public static final String KEY_PETROL = "Petrol";
    public static final String VALUE_PETROL_TRUE = "Y";
    private HashMap internalData;

    public MMIInternalData(String string) {
        this.init(string);
    }

    public MMIInternalData(HashMap hashMap) {
        this.internalData = hashMap;
    }

    public MMIInternalData(Location location) {
        this.init(location);
    }

    public void init(String string) {
        this.internalData = MMIInternalData.mmiInternalDataToHashMap(string);
    }

    public void init(Location location) {
        String string = location.getMmiInternalData();
        if (string == null || string.length() == 0) {
            this.internalData = new HashMap();
        } else {
            this.internalData = MMIInternalData.mmiInternalDataToHashMap(location.getMmiInternalData());
        }
    }

    public String setValue(String string, String string2) {
        return (String)this.internalData.put(string, string2);
    }

    public String removeKeyValuePair(String string) {
        return (String)this.internalData.remove(string);
    }

    public String getValue(String string) {
        return (String)this.internalData.get(string);
    }

    public void setInLocation(Location location) {
        location.setMmiInternalData(MMIInternalData.hashMapToMmiInternalData(this.internalData));
    }

    private static HashMap mmiInternalDataToHashMap(String string) {
        HashMap hashMap = new HashMap();
        String string2 = null;
        String string3 = null;
        int n = 0;
        int n2 = 0;
        while (true) {
            n2 = string.indexOf(MMI_INTERNAL_DATA_KEY_VALUE_SEPARATOR, n);
            if (n >= string.length() || n2 < n || n2 < 0) break;
            string2 = string.substring(n, n2);
            n = n2 + MMI_INTERNAL_DATA_KEY_VALUE_SEPARATOR.length();
            if ((n2 = string.indexOf(MMI_INTERNAL_DATA_SEPARATOR, n)) < 0) {
                n2 = string.length();
            }
            if (n >= string.length() || n2 < n || n2 < 0) break;
            string3 = string.substring(n, n2);
            hashMap.put(string2, string3);
            n = n2 + MMI_INTERNAL_DATA_SEPARATOR.length();
        }
        return hashMap;
    }

    private static String hashMapToMmiInternalData(Map map) {
        StringBuffer stringBuffer = new StringBuffer();
        Object object = null;
        int n = 0;
        Iterator iterator = map.keySet().iterator();
        while (iterator.hasNext()) {
            if (n++ > 0) {
                stringBuffer.append(MMI_INTERNAL_DATA_SEPARATOR);
            }
            object = iterator.next();
            stringBuffer.append(object);
            stringBuffer.append(MMI_INTERNAL_DATA_KEY_VALUE_SEPARATOR);
            stringBuffer.append(map.get(object));
        }
        return stringBuffer.toString();
    }
}

