/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.handler.AbstractClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.sound.AmplifierInfo;
import org.dsi.ifc.sound.DSISound;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.sound.InputGainOffsetInfo;
import org.dsi.ifc.sound.RangeInfo;
import org.dsi.ifc.sound.SoundSetListInfo;

public class SoundHandler
extends AbstractClient
implements DSISoundListener {
    private DSISound dsiSound;

    public SoundHandler(LogChannel logChannel) {
        super(logChannel, IEClient.IE_FILE_AUDIO);
    }

    public String toString() {
        return "SoundHandler";
    }

    public int getID() {
        return 1;
    }

    public void registerDSI(DSIGlobal dSIGlobal) {
        this.dsiSound = (DSISound)dSIGlobal;
    }

    public void unregisterDSI() {
        this.dsiSound = null;
    }

    public void startExport(IETask iETask) {
        this.setTask(iETask);
        this.lc.log(10000000, 0x110066, (Object)this.file, 0L);
        try {
            this.dsiSound.createExportFile(this.file, 0);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114215);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114216, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void startImport(IETask iETask) {
        this.setTask(iETask);
        this.lc.log(10000000, 1114217, (Object)this.file, 0L);
        try {
            this.dsiSound.importFile(this.file, 0);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114218);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114219, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void updateCreateExportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114220, (Object)String.valueOf(bl), (long)n);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114221, (Object)String.valueOf(bl), (long)n);
        }
    }

    public void updateImportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114222, (Object)String.valueOf(bl), (long)n);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114223, (Object)String.valueOf(bl), (long)n);
        }
    }

    public void inputGainOffsetRange(int n, RangeInfo rangeInfo) {
    }

    public void menuVolEntRange(int n, RangeInfo rangeInfo) {
    }

    public void surroundOnOff(int n, boolean bl) {
    }

    public void menuVolumeRange(int n, RangeInfo rangeInfo) {
    }

    public void updateActiveAmplifiers(AmplifierInfo amplifierInfo, int n) {
    }

    public void updateBalance(int n, short s, int n2) {
    }

    public void updateBalanceRange(RangeInfo rangeInfo, int n) {
    }

    public void updateBass(int n, short s, int n2) {
    }

    public void updateBassRange(RangeInfo rangeInfo, int n) {
    }

    public void updateCurrentConnection(int n, int n2) {
    }

    public void updateDynSoundControl(int n, short s, int n2) {
    }

    public void updateFader(int n, short s, int n2) {
    }

    public void updateFaderRange(RangeInfo rangeInfo, int n) {
    }

    public void updateInputGainOffset(InputGainOffsetInfo inputGainOffsetInfo, int n) {
    }

    public void updateLoweringEntertainment(int n, int n2, short s, int n3) {
    }

    public void updateMutePinState(boolean bl, int n) {
    }

    public void updateSoundSet(int n, int n2, int n3) {
    }

    public void updateSoundSetList(SoundSetListInfo soundSetListInfo, int n) {
    }

    public void updateSubwoofer(int n, short s, int n2) {
    }

    public void updateSubwooferRange(RangeInfo rangeInfo, int n) {
    }

    public void updateSurrLevelRange(RangeInfo rangeInfo, int n) {
    }

    public void updateSurroundLevel(int n, short s, int n2) {
    }

    public void updateTreble(int n, short s, int n2) {
    }

    public void updateTrebleRange(RangeInfo rangeInfo, int n) {
    }

    public void updateVolLevelRange(RangeInfo rangeInfo, int n) {
    }

    public void updateVolume(int n, short s, int n2) {
    }

    public void updateVolumeLeveling(int n, short s, int n2) {
    }

    public void updateVolumeRange(RangeInfo rangeInfo, int n) {
    }

    public void updateCurrentMicGainLevel(short s, int n) {
    }

    public void updateMicGainRange(RangeInfo rangeInfo, int n) {
    }
}

