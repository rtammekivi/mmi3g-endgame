/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.diagnose;

import com.harmanbecker.diagnose.DiagnoseManager;
import com.harmanbecker.jdsi.JDSIComponentList;
import org.dsi.info.DSIInfo;

public class Diagnose {
    public static void main(String[] stringArray) {
        Diagnose diagnose = new Diagnose();
        diagnose.execute(stringArray);
    }

    private void execute(String[] stringArray) {
        this.showDsiInfo();
        this.showServiceAdapters();
        this.showFunctionCatalog();
    }

    private void showServiceAdapters() {
        System.out.println();
        System.out.println("--- Service Adapters ---");
        DiagnoseManager diagnoseManager = new DiagnoseManager();
        JDSIComponentList jDSIComponentList = new JDSIComponentList(diagnoseManager);
        jDSIComponentList.addServices();
    }

    private void showDsiInfo() {
        DSIInfo dSIInfo = new DSIInfo();
        System.out.println();
        System.out.println("--- DSI Info ---");
        System.out.println(" build compiler            : " + dSIInfo.getBuildCompiler());
        System.out.println(" build date and time       : " + dSIInfo.getBuildDateTimeString());
        System.out.println(" build user                : " + dSIInfo.getBuildUser());
        System.out.println(" core version              : " + dSIInfo.getCoreVersionString());
        System.out.println(" generator version         : " + dSIInfo.getGeneratorVersionString());
    }

    private void showFunctionCatalog() {
        System.out.println();
        System.out.println("--- Function Catalog ---");
        System.out.println(" " + DSIInfo.getFunctionCatalogContent());
    }
}

