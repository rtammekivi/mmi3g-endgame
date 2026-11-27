/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.version;

import de.audi.tghu.redengineering.app.EngineeringActivator;
import de.audi.tghu.tools.version.CheckSumGenerator;
import de.audi.tghu.tools.version.DSIVersionInfo;
import java.util.Arrays;
import java.util.Comparator;
import java.util.HashMap;
import org.dsi.ifc.admin.JDSIAdmin;
import org.dsi.ifc.base.DSIBase;

public class DSIVersionChecker {
    private static DSIVersionInfo versionInfo = new DSIVersionInfo();
    private static DSIVersionChecker instance;
    HashMap beckerBundle;
    HashMap ourBundle;
    CheckSumGenerator generator = new CheckSumGenerator();

    public static DSIVersionChecker getInstance() {
        if (instance == null) {
            instance = new DSIVersionChecker();
        }
        return instance;
    }

    private DSIVersionChecker() {
    }

    private void evaluateDSICheckSum() {
        DSIVersionChecker.versionInfo.checkSumManifest = System.getProperty("DSI-MD5-Digest");
        DSIVersionChecker.versionInfo.checkSumMatch = true;
    }

    private void evaluateDSIVersion() {
        DSIVersionChecker.versionInfo.dsiBundleVersion3Soft = System.getProperty("DSIVersion");
        DSIVersionChecker.versionInfo.dsiBuild = System.getProperty("DSI-Build-Version");
        DSIVersionChecker.versionInfo.versionMatch = true;
    }

    private void getDSISource() {
        DSIVersionChecker.versionInfo.dsiSource = System.getProperty("DSISource");
    }

    private void getReleaseLabel() {
        int n;
        DSIVersionChecker.versionInfo.jxeReleaseLabel = System.getProperty("ReleaseLabel");
        if (DSIVersionChecker.versionInfo.jxeReleaseLabel != null && (n = DSIVersionChecker.versionInfo.jxeReleaseLabel.length()) > 15) {
            int n2 = n - 15;
            DSIVersionChecker.versionInfo.jxeReleaseLabel = DSIVersionChecker.versionInfo.jxeReleaseLabel.substring(n2);
        }
    }

    private void getDsiInstanceInfo() {
        Object[] objectArray = EngineeringActivator.dsiInstances.toArray();
        try {
            Arrays.sort(objectArray, new Comp1());
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        DSIVersionChecker.versionInfo.dsiInstanceInfo = new String[objectArray.length][3];
        for (int i = 0; i < objectArray.length; ++i) {
            int n = 0;
            int n2 = 0;
            int n3 = 0;
            try {
                n = objectArray[i].getClass().getField("VERSION_MAJOR").getInt(null);
                n2 = objectArray[i].getClass().getField("VERSION_MINOR").getInt(null);
                n3 = objectArray[i].getClass().getField("VERSION_BUILD").getInt(null);
            }
            catch (IllegalArgumentException illegalArgumentException) {
                continue;
            }
            catch (SecurityException securityException) {
                continue;
            }
            catch (IllegalAccessException illegalAccessException) {
                continue;
            }
            catch (NoSuchFieldException noSuchFieldException) {
                continue;
            }
            String string = null;
            try {
                string = ((DSIBase)objectArray[i]).getName();
            }
            catch (NullPointerException nullPointerException) {
                continue;
            }
            if (string == null) continue;
            DSIVersionChecker.versionInfo.dsiInstanceInfo[i][0] = string.substring(string.lastIndexOf(".") + 1);
            DSIVersionChecker.versionInfo.dsiInstanceInfo[i][1] = "" + n + "." + n2 + "." + n3;
            try {
                DSIVersionChecker.versionInfo.dsiInstanceInfo[i][2] = ((DSIBase)objectArray[i]).getServiceAdapterVersion();
            }
            catch (Exception exception) {
                exception.printStackTrace();
                continue;
            }
        }
    }

    public DSIVersionInfo evaluate() {
        this.evaluateDSIVersion();
        this.evaluateDSICheckSum();
        this.getDSISource();
        this.getDsiInstanceInfo();
        this.getReleaseLabel();
        return versionInfo;
    }

    public DSIVersionInfo getVersionInfo() {
        return versionInfo;
    }

    private static class Comp1
    implements Comparator {
        private Comp1() {
        }

        public int compare(Object object, Object object2) {
            if (object == null) {
                return 1;
            }
            if (object2 == null) {
                return -1;
            }
            if (object instanceof JDSIAdmin) {
                return 1;
            }
            if (object2 instanceof JDSIAdmin) {
                return -1;
            }
            try {
                DSIBase dSIBase = (DSIBase)object;
                DSIBase dSIBase2 = (DSIBase)object2;
                String string = dSIBase.getName();
                String string2 = dSIBase2.getName();
                return string.compareToIgnoreCase(string2);
            }
            catch (ClassCastException classCastException) {
                if (object != null) {
                    System.out.println("Obj1: " + object);
                }
                if (object2 != null) {
                    System.out.println("Obj2: " + object2);
                }
                return -1;
            }
        }
    }
}

