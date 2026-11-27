/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.SwdlApp;
import org.osgi.framework.Bundle;
import org.osgi.framework.BundleContext;

public class BundlesInfo
implements ListListener,
ButtonListener {
    private BundleContext mBundleContext;
    private Bundle[] mBundle;
    private int mBundleIndex;
    private ListModelApp mDetectedBundlesList;
    private LabelModelApp mBundleNameLabel;
    private LabelModelApp mBundleStateLabel;
    static String bundleDiag;

    public BundlesInfo(BundleContext bundleContext) {
        this.mBundleContext = bundleContext;
        this.mDetectedBundlesList = SwdlApp.modelPool.swdlAppConfigBundlesList;
    }

    public void updateDetectedBundles() {
        this.mBundle = this.mBundleContext.getBundles();
        int n = this.mBundle.length;
        this.mDetectedBundlesList.clear();
        this.mDetectedBundlesList.setMaxRows(n);
        this.mDetectedBundlesList.setMaxColumns(2);
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("BundleList;");
        String string;
        String string2;
        for (int i = 0; i < n; ++i) {
            if (i != 0) {
                stringBuffer.append(";");
            }
            string = this.stripBundleName(this.mBundle[i]);
            string2 = this.getState(this.mBundle[i]);
            ListCell[] listCellArray = new TextListCell[2];
            listCellArray[0] = new TextListCell(string);
            listCellArray[1] = new TextListCell(string2);
            this.mDetectedBundlesList.addRow(listCellArray);
            stringBuffer.append(string);
            stringBuffer.append(" --> ");
            stringBuffer.append(string2);
        }
        bundleDiag = stringBuffer.toString();
    }

    public void itemSelected(int n, int n2, int n3) {
        this.mBundleIndex = n2;
        this.mBundleNameLabel.setText(this.stripBundleName(this.mBundle[this.mBundleIndex]));
        this.mBundleStateLabel.setText(this.getState(this.mBundle[this.mBundleIndex]));
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    private String stripBundleName(Bundle bundle) {
        String string = bundle.getLocation();
        int n = string.lastIndexOf(47) + 1;
        int n2 = string.lastIndexOf(".jar");
        if (n2 == -1) {
            n2 = string.length();
        }
        return string.substring(n, n2);
    }

    private String getState(Bundle bundle) {
        switch (bundle.getState()) {
            case 1: {
                return "rem";
            }
            case 2: {
                return "ins";
            }
            case 4: {
                return "res";
            }
            case 8: {
                return "sta";
            }
            case 16: {
                return "sto";
            }
            case 32: {
                return "act";
            }
        }
        return "ukn";
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }
}

