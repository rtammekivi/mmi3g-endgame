/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.sysapp.CarCodingEEPROM;
import de.audi.atip.sysapp.SysConst;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.Reader;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.Iterator;
import java.util.Properties;
import java.util.StringTokenizer;

public class SysConstManager {
    private static final String EOLFLAG_RANGE_TAG = "RANGE_";
    private static final String sysconstPath = "resources/sysconst/";
    private static final int NAMESPACE_ID = StorageUtils.getNamespaceHash((String)"de.audi.atip.sysapp");
    protected static final int[] PERSISTENT_EOLFLAG_PATH = new int[]{NAMESPACE_ID, 1, 1};
    protected static final int[] PERSISTENT_CONST_PATH = new int[]{NAMESPACE_ID, 1, 2};
    protected static final int[] PERSISTENT_TIME_PATH = new int[]{NAMESPACE_ID, 1, 3};
    protected static final int[] PERSISTENT_SPEED_PATH = new int[]{NAMESPACE_ID, 1, 4};
    private StorageManager sm;
    private LogChannel log;
    private CarCodingEEPROM carCodingOptions = null;
    private int hfpActivation = -1;

    protected final void setStorageManager(StorageManager storageManager) {
        this.sm = storageManager;
    }

    private final StorageManager getStorageManager() {
        return this.sm;
    }

    CarCodingEEPROM getCarCodingOptions() {
        if (this.carCodingOptions == null) {
            this.carCodingOptions = new CarCodingEEPROM((LogChannel)this.log);
        }
        return this.carCodingOptions;
    }

    public void init(StorageManager storageManager, boolean bl) {
        this.setStorageManager((StorageManager)storageManager);
        this.log = Framework.getLogChannel((String)"Fw.SysApp");
        this.resetSysConstants();
        try {
            boolean bl2 = false;
            this.readSysConstants();
            if (bl) {
                bl2 |= this.readCarCodingOptions();
                bl2 |= this.readMediaCodingOptions();
                bl2 |= this.readSDSOptions();
                if (bl2 |= !this.updateToDateCheck()) {
                    this.log.log((int)100000, (int)2031845);
                    this.initFromProperties();
                }
            }
        }
        catch (NoSuchDataException noSuchDataException) {
            this.initFromProperties();
        }
    }

    private boolean readCarCodingOptions() {
        boolean bl = false;
        int n = -1;
        int n2 = -1;
        int n3 = -1;
        int n4 = -1;
        int n5 = -1;
        int n6 = -1;
        int n7 = -1;
        int n8 = -1;
        this.getCarCodingOptions();
        n = this.carCodingOptions.getEOLFlagSteeringWheel();
        n2 = this.carCodingOptions.getEOLFlagVehicleLine();
        n3 = this.carCodingOptions.getEOLFlagVehicleType();
        n4 = this.carCodingOptions.getEOLFlagVehicleSubType();
        n5 = this.carCodingOptions.getEOLFlagMFL();
        n6 = this.carCodingOptions.getEOLFlagSDS();
        n7 = this.carCodingOptions.getEOLFlagNav();
        n8 = this.carCodingOptions.getEOLFlagHWVersion();
        this.hfpActivation = this.carCodingOptions.getEOLFlagHFPActivation();
        int n9 = this.carCodingOptions.getEOLFlagBTActivation();
        int n10 = this.carCodingOptions.getEOLFlagNADActivation();
        if ((n8 == 12 || n8 == 2 || n8 == 3) && this.hfpActivation == 0) {
            n6 = 0;
        }
        int[] nArray;
        bl = (nArray = SysConst.getSysConstData())[54] != n || nArray[49] != n2 || nArray[30] != n3 || nArray[27] != n4 || nArray[52] != n8 || nArray[55] != this.hfpActivation || nArray[43] != n9 || nArray[56] != n10 || nArray[47] != n5 || nArray[33] != n6 || nArray[23] != n7;
        nArray[54] = n;
        nArray[49] = n2;
        nArray[30] = n3;
        nArray[27] = n4;
        nArray[52] = n8;
        nArray[55] = this.hfpActivation;
        nArray[43] = n9;
        nArray[56] = n10;
        nArray[47] = n5;
        nArray[33] = n6;
        nArray[23] = n7;
        if (n3 == 3 || n3 == 4) {
            nArray[61] = 1;
        } else {
            nArray[61] = 0;
        }
        return bl;
    }

    private boolean readMediaCodingOptions() {
        int[] nArray = SysConst.getSysConstData();
        this.getCarCodingOptions();
        int n2 = this.carCodingOptions.getAMIFlags();
        boolean bl = (n2 & 1) != 1;
        boolean bl2 = (n2 & 4) != 4 || bl;
        boolean bl3 = (n2 & 2) != 2;
        String string = System.getProperty((String)"media.config.bt", (String)"notinstalled");
        if (string.length() > 0) {
            if (string.equalsIgnoreCase((String)"installed")) {
                bl3 = true;
            } else if (string.equalsIgnoreCase((String)"notinstalled")) {
                bl3 = false;
            }
        }
        int n;
        boolean bl4 = ((n = this.carCodingOptions.getMediaImportFlags()) & 1) == 1;
        boolean bl5 = (n & 2) == 2;
        int n3 = this.carCodingOptions.getMediaAPTImportFlags();
        boolean bl6 = (n3 & 1) != 1;
        boolean bl7 = (n3 & 2) != 2;
        nArray[42] = bl2 ? 1 : 0;
        nArray[60] = bl ? 1 : 0;
        nArray[59] = bl3 ? 1 : 0;
        nArray[57] = bl5 && bl7 ? 1 : 0;
        nArray[58] = bl4 && bl6 ? 1 : 0;
        return false;
    }

    private boolean readSDSOptions() {
        this.log.log((int)10000000, (String)"SysConstManager#readSDSOptions(): trying to read SDS options");
        String string = System.getProperty((String)"sds.force.enabled", (String)"false");
        boolean bl = false;
        int[] nArray;
        if (string.length() > 0 && string.equalsIgnoreCase((String)"true") && (nArray = SysConst.getSysConstData())[33] != 1) {
            nArray[33] = 1;
            this.log.log((int)10000000, (String)"SysConstManager#readSDSOptions(): setting EOL flag SDS present");
            bl = true;
        }
        return bl;
    }

    private final boolean updateToDateCheck() {
        HashMap hashMap = this.readNameIdMap();
        HashMap hashMap2 = this.readSysRanges((String)"variant.properties", (HashMap)hashMap);
        int[] nArray = SysConst.getSysConstData();
        Properties properties = this.readProperties((String)"resources/sysconst/variant.properties");
        Enumeration enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            String string2 = properties.getProperty((String)string);
            if (!string.startsWith((String)EOLFLAG_RANGE_TAG)) {
                try {
                    int n = this.rangeCheck((String)string, (HashMap)hashMap2, (int)Integer.parseInt((String)string2));
                    if (n != nArray[((Integer)hashMap.get((Object)string)).intValue()]) {
                        this.log.log((int)100000, (int)2031846, (Object)string, (long)((long)n), (long)((long)nArray[((Integer)hashMap.get((Object)string)).intValue()]));
                        return false;
                    }
                }
                catch (NullPointerException nullPointerException) {
                    Framework.getErrorManager().handleError((Throwable)nullPointerException, (String)("Up to date Check of System Constants failed! Cannot access SysConst: " + string + "(id=" + hashMap.get((Object)string) + ") !"), (int)0, (int)3, (int)1);
                }
                catch (NumberFormatException numberFormatException) {
                    Framework.getErrorManager().handleError((Throwable)numberFormatException, (String)("Up to date Check of System Constants failed! Cannot access SysConst: " + string + "(id=" + hashMap.get((Object)string) + ") !"), (int)0, (int)3, (int)1);
                }
                catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                    Framework.getErrorManager().handleError((Throwable)arrayIndexOutOfBoundsException, (String)("Up to date Check of System Constants failed! Problem with id=" + hashMap.get((Object)string)), (int)0, (int)3, (int)1);
                }
            }
        }
        this.log.log((int)1000000, (int)2031847);
        return true;
    }

    private final void initFromProperties() {
        this.resetSysConstants();
        this.initSysConstants();
        this.storeSysConstants((boolean)true);
    }

    private final void storeIntArrayPartition(int[] nArray, int[] nArray2, int n, int n2) {
        int n3 = n2 - n + 1;
        int[] nArray3 = new int[n3];
        System.arraycopy((Object)nArray2, (int)n, (Object)nArray3, (int)0, (int)n3);
        this.getStorageManager().setIntArray(nArray, nArray3);
    }

    private final void readIntArrayPartition(int[] nArray, int[] nArray2, int n, int n2) {
        int[] nArray3 = this.getStorageManager().getIntArray(nArray);
        int n4 = n2 - n + 1;
        int n3 = 0;
        if (nArray3 != null) {
            for (; n3 < n4 && n3 < nArray3.length; ++n3) {
                nArray2[n + n3] = nArray3[n3];
            }
        }
        while (n3 < n4) {
            nArray2[n + n3] = 0;
            ++n3;
        }
    }

    private final void storeEOLFlags() {
        this.storeIntArrayPartition(PERSISTENT_EOLFLAG_PATH, SysConst.getSysConstData(), (int)1, (int)62);
    }

    private final void readEOLFlags() {
        this.readIntArrayPartition(PERSISTENT_EOLFLAG_PATH, SysConst.getSysConstData(), (int)1, (int)62);
    }

    private final void storeConstants() {
        this.storeIntArrayPartition(PERSISTENT_CONST_PATH, SysConst.getSysConstData(), (int)101, (int)104);
    }

    private final void readConstants() {
        this.readIntArrayPartition(PERSISTENT_CONST_PATH, SysConst.getSysConstData(), (int)101, (int)104);
    }

    private final void storeTimeValues() {
        this.storeIntArrayPartition(PERSISTENT_TIME_PATH, SysConst.getSysConstData(), (int)201, (int)210);
    }

    private final void readTimeValues() {
        this.readIntArrayPartition(PERSISTENT_TIME_PATH, SysConst.getSysConstData(), (int)201, (int)210);
    }

    private final void storeSpeedThresholds() {
        this.storeIntArrayPartition(PERSISTENT_SPEED_PATH, SysConst.getSysConstData(), (int)301, (int)302);
    }

    private final void readSpeedThresholds() {
        this.readIntArrayPartition(PERSISTENT_SPEED_PATH, SysConst.getSysConstData(), (int)301, (int)302);
    }

    public final void storeSysConstants(boolean bl) {
        try {
            if (bl) {
                this.storeEOLFlags();
            }
            this.storeConstants();
            this.storeTimeValues();
            this.storeSpeedThresholds();
        }
        catch (Exception exception) {
            this.log.log((int)100000, (int)2031848, (Throwable)exception);
        }
    }

    public final void initSysConstants() {
        this.log.log((int)1000000, (int)2031849);
        HashMap hashMap = this.readNameIdMap();
        HashMap hashMap2 = this.readSysRanges((String)"variant.properties", (HashMap)hashMap);
        this.readSysConstFile((String)"sysconst.properties", (HashMap)hashMap, (HashMap)hashMap2);
        this.readSysConstFile((String)"variant.properties", (HashMap)hashMap, (HashMap)hashMap2);
        this.readCarCodingOptions();
        this.readMediaCodingOptions();
        this.rangeCheckAll((HashMap)hashMap, (HashMap)hashMap2);
        this.applySysConstConfig((HashMap)hashMap, (HashMap)hashMap2);
        this.readSDSOptions();
    }

    public final void readSysConstants() {
        this.readEOLFlags();
        this.readConstants();
        this.readTimeValues();
        this.readSpeedThresholds();
    }

    public final void resetSysConstants() {
        SysConst.reset();
    }

    protected ClassLoader getResourceClassLoader() {
        return this.getClass().getClassLoader() != null ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }

    private void applySysConstConfig(HashMap map, HashMap map2) {
        BufferedReader bufferedReader;
        String line;
        String strNextToken;
        int i;
        int sysConst;
        String strNextToken2;
        StringTokenizer stringTokenizer;
        boolean z = false;
        try {
            bufferedReader = new BufferedReader(new InputStreamReader(getResourceClassLoader().getResourceAsStream("resources/sysconst/sysconst.config")));
            while (!z) {
                line = bufferedReader.readLine();
                if (line != null) {
                    if (line.length() > 0 && !line.startsWith("#")) {
                        stringTokenizer = new StringTokenizer(line);
                        if (stringTokenizer.countTokens() >= 3) {
                            strNextToken = stringTokenizer.nextToken();
                            i = Integer.parseInt(stringTokenizer.nextToken());
                            sysConst = SysConst.getSysConst(((Integer) map.get(strNextToken)).intValue());
                            strNextToken2 = stringTokenizer.nextToken();
                            if (i == sysConst) {
                                readSysConstFile(strNextToken2, map, map2);
                            }
                        }
                    }
                } else {
                    z = true;
                }
            }
        } catch (Exception e) {
            Framework.getErrorManager().handleError(e, "Unable to initialize System Constants! Reading sysconst.config failed!", 0, 3, 1);
        }
    }

    private int[] convertInts(String string) {
        StringTokenizer stringTokenizer = new StringTokenizer((String)string, (String)",");
        int[] nArray = new int[stringTokenizer.countTokens()];
        for (int i = 0; i < nArray.length; ++i) {
            nArray[i] = Integer.parseInt((String)stringTokenizer.nextToken());
        }
        return nArray;
    }

    Properties readProperties(String string) {
        InputStream inputStream = this.getResourceClassLoader().getResourceAsStream((String)string);
        if (inputStream != null) {
            try {
                Properties properties = new Properties();
                properties.load((InputStream)inputStream);
                inputStream.close();
                return properties;
            }
            catch (IOException iOException) {
                Framework.getErrorManager().handleError((Throwable)iOException, (String)("Unable to initialize System Constants! Cannot read resource " + string), (int)0, (int)3, (int)1);
            }
        } else {
            Framework.getErrorManager().handleError(null, (String)("Unable to initialize System Constants! Cannot read resource " + string), (int)0, (int)3, (int)1);
        }
        return new Properties();
    }

    private int rangeCheck(String string, HashMap hashMap, int n) {
        int[] nArray = (int[])(Object)hashMap.get((Object)string);
        if (nArray != null && nArray.length > 0) {
            this.log.log((int)1000000, (int)2031850, (Object)string, (Object)nArray, (long)((long)n));
            for (int i = 0; i < nArray.length; ++i) {
                if (n == nArray[i]) {
                    return n;
                }
            }
            this.log.log((int)100000, (int)2031851, (Object)string, (long)((long)n), (long)((long)nArray[0]));
            return nArray[0];
        }
        return n;
    }

    private boolean rangeCheckAll(HashMap hashMap, HashMap hashMap2) {
        int[] nArray = SysConst.getSysConstData();
        Iterator iterator = hashMap2.keySet().iterator();
        boolean bl = false;
        {
            String string;
            int n;
            int n2;
            while (iterator.hasNext()) {
                string = (String)iterator.next();
                n = ((Integer)hashMap.get((Object)string)).intValue();
                try {
                    n2 = this.rangeCheck((String)string, (HashMap)hashMap2, (int)nArray[n]);
                    if (n2 != nArray[n]) {
                        this.log.log((int)1000, (int)2031852, (Object)string, (long)((long)nArray[n]), (long)((long)n2));
                        nArray[n] = n2;
                        bl = true;
                    }
                }
                catch (NullPointerException nullPointerException) {
                    Framework.getErrorManager().handleError((Throwable)nullPointerException, (String)("Realignment of System Constants failed! Cannot access SysConst: " + string + "(id=" + n + ") !"), (int)0, (int)3, (int)1);
                    break;
                }
                catch (NumberFormatException numberFormatException) {
                    Framework.getErrorManager().handleError((Throwable)numberFormatException, (String)("Realignment of System Constants failed! Cannot access SysConst: " + string + "(id=" + n + ") !"), (int)0, (int)3, (int)1);
                    break;
                }
                catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                    Framework.getErrorManager().handleError((Throwable)arrayIndexOutOfBoundsException, (String)("Realignment of System Constants failed! Problem with id=" + n), (int)0, (int)3, (int)1);
                    break;
                }
            }
        }
        if (bl) {
            Framework.getErrorManager().handleError(null, (String)"Some System Constants were out-of-range and have been reset! For Details see last recent CRITICAL logs.", (int)0, (int)3, (int)1);
        }
        return bl;
    }

    protected HashMap readNameIdMap() {
        HashMap hashMap = new HashMap();
        Properties properties = this.readProperties((String)"resources/sysconst/map.properties");
        Enumeration enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            hashMap.put((Object)string, (Object)Integer.valueOf((String)properties.getProperty((String)string)));
        }
        return hashMap;
    }

    private HashMap readSysRanges(final String s, final HashMap hashMap) {
        final HashMap hashMap2 = new HashMap();
        final Properties properties = this.readProperties("resources/sysconst/" + s);
        final Enumeration keys = properties.keys();
        while (keys.hasMoreElements()) {
            String s2 = (String)keys.nextElement();
            final String property = properties.getProperty(s2);
            if (s2.startsWith("RANGE_")) {
                s2 = s2.substring("RANGE_".length());
                if (hashMap.containsKey(s2)) {
                    try {
                        hashMap2.put(s2, this.convertInts(property));
                    }
                    catch (final Exception ex) {
                        this.log.log(100000, 2031853, s2, ex);
                    }
                }
            }
        }
        return hashMap2;
    }

    private void readSysConstFile(String string, HashMap hashMap, HashMap hashMap2) {
        int[] nArray = SysConst.getSysConstData();
        Properties properties = this.readProperties((String)(sysconstPath + string));
        this.log.log((int)1000000, (int)2031854, (Object)string);
        Enumeration enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            String string2 = (String)enumeration.nextElement();
            String string3 = properties.getProperty((String)string2);
            if (!string2.startsWith((String)EOLFLAG_RANGE_TAG)) {
                try {
                    int n;
                    n = this.rangeCheck((String)string2, (HashMap)hashMap2, (int)Integer.parseInt((String)string3));
                    nArray[((Integer)hashMap.get((Object)string2)).intValue()] = n;
                }
                catch (NullPointerException nullPointerException) {
                    Framework.getErrorManager().handleError((Throwable)nullPointerException, (String)("Unable to initialize System Constants! Initialize SysConst: " + string2 + "(id=" + hashMap.get((Object)string2) + ") to " + string3 + " failed!"), (int)0, (int)3, (int)1);
                }
                catch (NumberFormatException numberFormatException) {
                    Framework.getErrorManager().handleError((Throwable)numberFormatException, (String)("Unable to initialize System Constants! Initialize SysConst: " + string2 + "(id=" + hashMap.get((Object)string2) + ") to " + string3 + " failed!"), (int)0, (int)3, (int)1);
                }
                catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                    Framework.getErrorManager().handleError((Throwable)arrayIndexOutOfBoundsException, (String)("Unable to initialize System Constants! Problem with id=" + hashMap.get((Object)string2)), (int)0, (int)3, (int)1);
                }
            }
        }
    }
}

