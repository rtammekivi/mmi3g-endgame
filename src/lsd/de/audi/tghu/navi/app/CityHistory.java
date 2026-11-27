/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.util.LastCity;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.Location;

public class CityHistory {
    public static final int MAX_LAST_CITY_COUNT_HIGH = 200;
    public static final int MAX_LAST_CITY_COUNT_BASIC = 50;
    private static CityHistory cityHistory;
    private ArrayList lastCities;
    private LogChannel logChannel = Navigation.getLogChannel();
    private final int maxLastCityCount;

    private CityHistory() {
        this.lastCities = new ArrayList();
        this.maxLastCityCount = Util.isBasic() ? 50 : 200;
    }

    public static CityHistory getInstance() {
        if (cityHistory == null) {
            cityHistory = new CityHistory();
        }
        return cityHistory;
    }

    public void addLastCity(Location location, boolean bl) {
        this.logChannel.log(10000000, "CityHistory#addLastCity( %2, %1 )", bl, (Object)LocationFormatter.formatLocationShort(location));
        LastCity lastCity = null;
        try {
            lastCity = new LastCity(location, bl);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            this.logChannel.log(100000, 262355, (Object)LocationFormatter.formatLocationShort(location), (Throwable)illegalArgumentException);
            return;
        }
        LastCity lastCity2 = null;
        int n = this.lastCities.size();
        for (int i = 0; i < n; ++i) {
            LastCity lastCity3 = (LastCity)this.lastCities.get(i);
            if (lastCity3.equals(lastCity)) {
                lastCity2 = lastCity3;
                break;
            }
        }
        if (lastCity2 != null) {
            this.lastCities.remove(lastCity2);
        }
        if (this.lastCities.size() >= this.maxLastCityCount) {
            this.lastCities.remove(this.lastCities.size() - 1);
        }
        this.lastCities.add(0, lastCity);
        this.saveState();
    }

    public ArrayList getLastCities() {
        return this.lastCities;
    }

    public ArrayList getAllMatchingLastCities(final String s, final boolean b) {
        if (this.lastCities == null || this.lastCities.size() == 0) {
            return null;
        }
        final ArrayList list = new ArrayList();
        for (int size = this.lastCities.size(), i = 0; i < size; ++i) {
            final LastCity lastCity = (LastCity)this.lastCities.get(i);
            final Location location = lastCity.getLocation();
            if (location.getCountryAbbreviation().equals(s)) {
                if (b) {
                    if (lastCity.hasStreets()) {
                        list.add(location);
                    }
                }
                else {
                    list.add(location);
                }
            }
        }
        return list;
    }

    public ArrayList getMatchingLastCities(final String s, final String s2) {
        if (Util.isEmpty(s) || this.lastCities == null || this.lastCities.size() == 0) {
            return null;
        }
        final ArrayList list = new ArrayList();
        for (int size = this.lastCities.size(), i = 0; i < size; ++i) {
            final LastCity lastCity = (LastCity)this.lastCities.get(i);
            if (lastCity.matches(s, s2)) {
                list.add(lastCity.getLocation());
            }
        }
        return list;
    }

    public void deleteLastCityHistory() {
        this.lastCities.clear();
        this.saveState();
    }

    public void loadState() {
        try {
            this.lastCities.clear();
            int n = 0;
            StorageManager storageManager = Framework.getStorageManager();
            String[] stringArray = storageManager.getStringArray(StorageNaviKeys.PATH_M_LC);
            if (stringArray != null) {
                for (int i = 0; i < stringArray.length && n < this.maxLastCityCount; ++i) {
                    try {
                        LastCity lastCity = new LastCity(stringArray[i]);
                        this.lastCities.add(lastCity);
                        ++n;
                        continue;
                    }
                    catch (IllegalArgumentException illegalArgumentException) {
                        this.logChannel.log(100000, 262356, (Throwable)illegalArgumentException);
                    }
                }
            }
        }
        catch (Exception exception) {
            this.logChannel.log(100000, 262356, (Throwable)exception);
            this.lastCities.clear();
        }
        if (this.lastCities.size() > 0) {
            this.logChannel.log(1000000, 262357, (Object)this);
        } else {
            this.logChannel.log(10000000, "CityHistory#loadState() - city history not available yet!");
        }
    }

    void saveState() {
        try {
            StorageManager storageManager = Framework.getStorageManager();
            int n = this.lastCities.size();
            String[] stringArray = new String[n];
            for (int i = 0; i < n; ++i) {
                LastCity lastCity = (LastCity)this.lastCities.get(i);
                stringArray[i] = lastCity.toStorage();
            }
            storageManager.setStringArray(StorageNaviKeys.PATH_M_LC, stringArray);
        }
        catch (Exception exception) {
            this.logChannel.log(100000, 262358, (Throwable)exception);
        }
    }

    public String toString() {
        int n = this.lastCities.size();
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < n; ++i) {
            LastCity lastCity = (LastCity)this.lastCities.get(i);
            stringBuffer.append(lastCity.toStorage());
            stringBuffer.append('\n');
        }
        return stringBuffer.toString();
    }
}

