/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.cardriverassistance.ACCCapabilities;
import org.dsi.ifc.cardriverassistance.AWVCapabilities;
import org.dsi.ifc.cardriverassistance.LDWCapabilities;
import org.dsi.ifc.cardriverassistance.MKECapabilities;
import org.dsi.ifc.cardriverassistance.SWACapabilities;

public interface DSICarDriverAssistanceListener
extends DSIListener {
    public void updateATTR_LDW_CAPABILITIES(LDWCapabilities var1, int var2);

    public void updateATTR_LDW_WARNING_TIME(int var1, int var2);

    public void updateATTR_LDW_STEERING_WHEEL_VIBRATION(int var1, int var2);

    public void updateATTR_LDW_SYSTEM(int var1, int var2);

    public void updateATTR_SWA_CAPABILITIES(SWACapabilities var1, int var2);

    public void updateATTR_SWA_SYSTEM(int var1, int var2);

    public void updateATTR_SWA_WARNING_TIME(int var1, int var2);

    public void updateATTR_SWA_BRIGHTNESS(int var1, int var2);

    public void updateATTR_SWA_FREQUENCE(int var1, int var2);

    public void updateATTR_ACC_CAPABILITIES(ACCCapabilities var1, int var2);

    public void updateATTR_ACC_GONG_VOLUME(int var1, int var2);

    public void updateATTR_ACC_TIME_GAP(int var1, int var2);

    public void updateATTR_ACC_DRIVING_PROGRAM(int var1, int var2);

    public void updateATTR_AWV_CAPABILITIES(AWVCapabilities var1, int var2);

    public void updateATTR_AWV_SYSTEM(int var1, int var2);

    public void updateATTR_AWV_WARNING(int var1, int var2);

    public void updateATTR_HCA_STEERING_WHEEL_VIBRATION(boolean var1, int var2);

    public void updateATTR_HCA_STEERING_WHEEL_INTERVENTION(int var1, int var2);

    public void updateATTR_MKE_CAPABILITIES(MKECapabilities var1, int var2);

    public void updateATTR_MKE_SYSTEM_ONOFF(boolean var1, int var2);
}

