/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.jdsi;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import java.util.HashMap;
import org.dsi.ifc.admin.JDSIAdmin;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class JDSIManager {
    private static final String LOG_CH_JDSIMANAGER = "Fw.JDSI.Admin";
    private static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    private static JDSIManager instance = null;
    private static final int MAX_INSTANCES = 10;
    private HashMap jdsiServices = new HashMap(20);
    private JDSIAdmin dsiService = null;
    private LogChannel logJDSIManager = null;
    private LogChannel logBenchmark = null;

    private JDSIManager() {
        this.logJDSIManager = Framework.getLogChannel("Fw.JDSI.Admin");
        this.logBenchmark = Framework.getLogChannel("Ext.Benchmark");
    }

    public static JDSIManager getInstance() {
        if (instance == null) {
            instance = new JDSIManager();
        }
        return instance;
    }

    void setJDSIAdmin(JDSIAdmin jDSIAdmin) {
        this.dsiService = jDSIAdmin;
    }

    private JDSIAdmin getJdsiAdmin() {
        return this.dsiService;
    }

    private synchronized int[] getJDSIInstances(String string) {
        int[] nArray = (int[])(Object)this.jdsiServices.get(string);
        if (nArray == null) {
            nArray = new int[10];
            this.jdsiServices.put(string, nArray);
        }
        return nArray;
    }

    public boolean startDSIService(String string, int n) {
        this.logJDSIManager.log(1000000, 2032585, (Object)string, (long)n);
        this.logBenchmark.log(1000000, 2032585, (Object)string, (long)n);
        JDSIAdmin jDSIAdmin = this.getJdsiAdmin();
        if (jDSIAdmin != null) {
            try {
                int[] nArray = this.getJDSIInstances(string);
                if (nArray[n] == 0) {
                    if (!Framework.isListenerRegistered(string, n)) {
                        this.logJDSIManager.log(100000, 2032586, (Object)string, (long)n);
                    }
                    jDSIAdmin.startService(string, n);
                } else {
                    this.logJDSIManager.log(1000000, 2032587, (Object)string, (long)n);
                }
                nArray[n]++;
                return true;
            }
            catch (DSIFatalException dSIFatalException) {
                this.logJDSIManager.log(10000, 2032588, (Object)string, (Throwable)dSIFatalException);
                return false;
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logJDSIManager.log(10000, 2032588, (Object)string, (Throwable)dSINonFatalException);
                if (Framework.checkService(string, n)) {
                    this.getJDSIInstances(string)[n]++;
                    this.logJDSIManager.log(10000, 2032589, (Object)string, (Throwable)dSINonFatalException);
                    return true;
                }
                return false;
            }
        }
        this.logJDSIManager.log(10000, 2032590, (Object)string);
        return false;
    }
}

