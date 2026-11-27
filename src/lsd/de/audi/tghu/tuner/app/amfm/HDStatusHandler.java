// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.amfm;

import de.audi.tghu.tuner.app.AbstractListHandler;
import org.dsi.ifc.amfmtuner.RadioText;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.AbstractTuner;
import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;

public class HDStatusHandler
{
    private Station station;
    private Station blockedStation;
    private AdditionalStationInfo blockedAddStInfo;
    private AdditionalStationInfo hdInfo;
    private HDPSDInfo hdPSDInfo;
    private boolean newHDTuneRunning;
    private short programRequested;
    
    public HDStatusHandler() {
        this.station = new Station();
        this.blockedStation = null;
        this.blockedAddStInfo = null;
        this.hdInfo = new AdditionalStationInfo();
        this.hdPSDInfo = new HDPSDInfo();
        this.newHDTuneRunning = false;
        this.programRequested = 0;
        this.hdInfo = new AdditionalStationInfo();
        this.hdInfo.programsAvailable = 1;
        this.hdInfo.programPlaying = 1;
    }
    
    public void setHDInfo(final AdditionalStationInfo hdInfo, final boolean b, final boolean b2) {
        if (b) {
            AbstractTuner.logTunerAmFmHD.log(10000000, "HDStatusHandler: setHDInfo set blocked info");
            this.blockedAddStInfo = new AdditionalStationInfo(hdInfo.digitalAudioPlaying, hdInfo.digitalAudioAvailable, hdInfo.programPlaying, hdInfo.programsAvailable, hdInfo.digitalQuality, hdInfo.stationName, hdInfo.artistName, hdInfo.albumTitle, hdInfo.songTitle);
            hdInfo.digitalAudioAvailable = true;
            hdInfo.digitalAudioPlaying = true;
            if (this.programRequested > 0 && hdInfo.programPlaying != this.programRequested) {
                hdInfo.programPlaying = this.programRequested;
            }
            else {
                this.programRequested = 0;
            }
        }
        else {
            this.programRequested = 0;
        }
        if (this.hdInfo.programPlaying == 0) {
            this.hdInfo.programPlaying = 1;
        }
        if (this.newHDTuneRunning) {
            if (!hdInfo.isDigitalAudioPlaying() && hdInfo.getProgramPlaying() == 1 && hdInfo.getProgramsAvailable() > 1) {
                hdInfo.programsAvailable = 1;
            }
            else if (hdInfo.isDigitalAudioPlaying()) {
                this.newHDTuneRunning = false;
            }
        }
        if (hdInfo.programPlaying > 1 && !hdInfo.digitalAudioPlaying) {
            TunerStatus.volumeLockFm = true;
        }
        else {
            TunerStatus.volumeLockFm = false;
        }
        TunerProxyManager.getInstance().getAmFmTuner().updateVolumelock();
        boolean b3 = false;
        if (hdInfo.programsAvailable != this.hdInfo.programsAvailable || hdInfo.programPlaying != this.hdInfo.programPlaying || hdInfo.digitalAudioAvailable != this.hdInfo.digitalAudioAvailable || hdInfo.digitalAudioPlaying != this.hdInfo.digitalAudioPlaying) {
            b3 = true;
        }
        if (this.blockedStation != null) {
            this.station = this.blockedStation;
            this.blockedStation = null;
        }
        this.hdInfo = hdInfo;
        this.doUpdate(b3, b2);
        this.updateRadioText();
    }
    
    private void doUpdate(final boolean b, final boolean b2) {
        ((GUIHandlerAMFM)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).setHDStationInfo(this.station, this.hdInfo, b2);
        if (AbstractTuner.getBandState().getActiveTuner() == 1) {
            ((LabelModelApp)AbstractTuner.getModelPool().getModel(10169)).setText(" " + this.getPlayingHDExtension() + " ");
            AbstractTuner.getStorage().storeLastFmHdChannel(this.hdInfo.programPlaying);
        }
        else if (AbstractTuner.getBandState().getActiveTuner() == 2) {
            if (this.hdInfo.digitalAudioPlaying) {
                ((LabelModelApp)AbstractTuner.getModelPool().getModel(10169)).setText(" HD");
            }
            else {
                ((LabelModelApp)AbstractTuner.getModelPool().getModel(10169)).setText("");
            }
        }
        if (this.hdInfo.digitalAudioPlaying) {
            ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10170)).setValue(1);
        }
        else if (this.getPlayingChannel() == 1) {
            ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10170)).setValue(0);
        }
        else {
            ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10170)).setValue(2);
        }
    }
    
    public void setStation(final Station blockedStation) {
        if (blockedStation.frequency != this.station.frequency) {
            this.newHDTuneRunning = true;
        }
        this.blockedStation = blockedStation;
    }
    
    public boolean hasSubchanels() {
        return this.hdInfo.programsAvailable > 1;
    }
    
    public AdditionalStationInfo getAddStInfo() {
        return this.hdInfo;
    }
    
    public Station getStation() {
        return this.station;
    }
    
    public int getPlayingChannel() {
        int programPlaying = this.hdInfo.getProgramPlaying();
        if (programPlaying == 0) {
            programPlaying = 1;
        }
        return programPlaying;
    }
    
    public String getPlayingHDExtension() {
        if (this.hdInfo.digitalAudioPlaying || this.hdInfo.programPlaying > 1) {
            switch (this.hdInfo.programPlaying) {
                case 1: {
                    return "HD1";
                }
                case 2: {
                    return "HD2";
                }
                case 4: {
                    return "HD3";
                }
                case 8: {
                    return "HD4";
                }
                case 16: {
                    return "HD5";
                }
                case 32: {
                    return "HD6";
                }
                case 64: {
                    return "HD7";
                }
                case 128: {
                    return "HD8";
                }
            }
            return "";
        }
        return "";
    }
    
    public void resetHD() {
        this.hdInfo = new AdditionalStationInfo(false, false, (short)1, (short)1, (short)0, "", "", "", "");
        this.hdPSDInfo = new HDPSDInfo();
        ((LabelModelApp)AbstractTuner.getModelPool().getModel(10169)).setText("");
        ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10170)).setValue(0);
    }
    
    public void setPSDInfo(final HDPSDInfo hdPSDInfo) {
        this.hdPSDInfo = hdPSDInfo;
        this.updateRadioText();
    }
    
    private void updateRadioText() {
        String s = "";
        if (this.hdInfo.getArtistName() != null) {
            s = this.hdInfo.getArtistName() + "\n";
        }
        if (this.hdInfo.getSongTitle() != null) {
            s = s + this.hdInfo.getSongTitle() + "\n";
        }
        if (this.hdInfo.getAlbumTitle() != null) {
            s = s + this.hdInfo.getAlbumTitle() + "\n";
        }
        if (this.hdPSDInfo.getGenre() != null) {
            s = s + this.hdPSDInfo.getGenre() + "\n";
        }
        if (this.hdPSDInfo.getShortDescription() != null) {
            s = s + this.hdPSDInfo.getShortDescription() + "\n";
        }
        if (this.hdPSDInfo.getComrDescription() != null) {
            s = s + this.hdPSDInfo.getComrDescription() + "\n";
        }
        final RadioText radioText = new RadioText(this.station.getPi(), s);
        ((GUIHandlerAMFM)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).setRadioText(radioText);
        AbstractTuner.getMemoryTTH().updateHDTooltip();
    }
    
    public void resetRadioText() {
        this.hdInfo.artistName = "";
        this.hdInfo.songTitle = "";
        this.hdInfo.albumTitle = "";
        this.hdInfo.stationName = "";
        this.hdPSDInfo.genre = "";
        this.hdPSDInfo.shortDescription = "";
        this.hdPSDInfo.comrDescription = "";
        this.hdPSDInfo.genre = "";
        ((GUIHandlerAMFM)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).resetRadioText();
    }
    
    public boolean isNextHDAvailable(final boolean b) {
        if (b) {
            int n = 2 * this.hdInfo.programPlaying;
            do {
                if ((this.hdInfo.programsAvailable & n) == n) {
                    return true;
                }
            } while ((n <<= 1) <= 256);
        } else if (this.hdInfo.programPlaying > 1) {
            return true;
        }
        return false;
    }
    
    public void doUpdate() {
        if (this.blockedAddStInfo != null) {
            AbstractTuner.logTunerAmFmHD.log(1000000, "HDStatusHandler: doUpdate from Timer");
            this.setHDInfo(this.blockedAddStInfo, false, false);
            this.blockedAddStInfo = null;
        }
        else {
            AbstractTuner.logTunerAmFmHD.log(1000000, "HDStatusHandler: doUpdate from Timer -> nothing to do");
        }
    }
    
    public void setHdStation(final Station station, final int n) {
        AbstractTuner.logTunerAmFmHD.log(1000000, "HDStatusHandler: setHdStation %1", station);
        if (((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10167)).getValue() == 0) {
            if (AbstractListHandler.compareStation(station, this.station)) {
                this.hdInfo.programsAvailable |= n;
                this.hdInfo.programPlaying = (short)n;
                this.hdInfo.digitalAudioAvailable = true;
                this.hdInfo.digitalAudioPlaying = true;
                this.setStation(station);
                this.setHDInfo(this.hdInfo, false, true);
            }
            else {
                this.setStation(station);
                this.setHDInfo(new AdditionalStationInfo(true, true, (short)n, (short)(n | 0x1), (short)42, "", "", "", ""), false, true);
            }
        }
    }
    
    public void setNonHdStation(final Station station) {
        if (((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10167)).getValue() == 0) {
            if (AbstractListHandler.compareStation(station, this.station)) {
                this.hdInfo.programsAvailable = 1;
                this.hdInfo.programPlaying = 1;
                this.hdInfo.digitalAudioAvailable = false;
                this.hdInfo.digitalAudioPlaying = false;
                this.setStation(station);
                this.setHDInfo(this.hdInfo, false, true);
            }
            else {
                this.setStation(station);
                this.setHDInfo(new AdditionalStationInfo(false, false, (short)1, (short)1, (short)42, "", "", "", ""), false, true);
            }
        }
    }
    
    public void setProgramRequested(final short programRequested) {
        if (((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10167)).getValue() == 0) {
            this.programRequested = programRequested;
        }
    }
}
