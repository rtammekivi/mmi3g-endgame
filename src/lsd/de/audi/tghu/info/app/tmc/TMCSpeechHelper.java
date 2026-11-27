// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import org.dsi.ifc.tmc.TmcMessageExt;
import org.dsi.ifc.tmc.DSITmc;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;

public class TMCSpeechHelper
{
    private LogChannel logger;
    private HMIService hmiService;
    private PhonemeHandler phonemeHandler;
    
    public TMCSpeechHelper(final HMIService hmiService, final LogChannel logger) {
        this.hmiService = hmiService;
        this.logger = logger;
        this.phonemeHandler = new PhonemeHandler(this.logger);
    }
    
    void setTmcDsi(final DSITmc tmcDsi) {
        this.phonemeHandler.setTmcDsi(tmcDsi);
    }
    
    void phonemesReceived(final Phoneme phoneme) {
    }
    
    String getStringForTTS(final TmcMessageExt tmcMessageExt) {
        if (tmcMessageExt == null) {
            this.logger.log(10000000, 328121);
            return "Es ist keine TMC Nachricht ausgew\u00e4hlt.";
        }
        this.logger.log(10000000, 328122, Thread.currentThread().getName());
        final StringBuffer sb = new StringBuffer();
        if (tmcMessageExt.getRoadName() != null && !tmcMessageExt.getRoadName().equals("")) {
            sb.append(tmcMessageExt.getRoadName());
            sb.append(", ");
        }
        if (tmcMessageExt.isIsArea()) {
            sb.append(this.hmiService.getText(57006));
            sb.append(" ");
        }
        else if (tmcMessageExt.isUrbanFlag()) {
            sb.append(this.hmiService.getText(57013));
            sb.append(" ");
        }
        sb.append(tmcMessageExt.getDirectionOfRoad1());
        sb.append(" ");
        if (tmcMessageExt.getDirectionOfRoad2() != null && !tmcMessageExt.getDirectionOfRoad2().equals("")) {
            sb.append(this.hmiService.getText(57003));
            sb.append(" ");
            sb.append(tmcMessageExt.getDirectionOfRoad2());
            sb.append(" ");
        }
        if (tmcMessageExt.getStartLocation() != null && !tmcMessageExt.getStartLocation().equals("") && tmcMessageExt.getEndLocation() != null && !tmcMessageExt.getEndLocation().equals("")) {
            sb.append(this.hmiService.getText(57001));
            sb.append(" ");
            sb.append(tmcMessageExt.getStartLocation());
            sb.append(" ");
            sb.append(this.hmiService.getText(57000));
            sb.append(" ");
            sb.append(tmcMessageExt.getEndLocation());
            sb.append(" ");
        }
        else if (tmcMessageExt.getStartLocation() != null && !tmcMessageExt.getStartLocation().equals("")) {
            sb.append(tmcMessageExt.getStartLocation());
            sb.append(" ");
        }
        else if (tmcMessageExt.getEndLocation() != null && !tmcMessageExt.getEndLocation().equals("")) {
            sb.append(tmcMessageExt.getEndLocation());
            sb.append(" ");
        }
        if (tmcMessageExt.isBidirectional) {
            sb.append(this.hmiService.getText(57002));
            sb.append(" ");
        }
        final String[] eventText = tmcMessageExt.getEventText();
        if (eventText.length > 1) {
            sb.append(": ");
            for (int i = 1; i < eventText.length; ++i) {
                sb.append(eventText[i]);
                if (i < eventText.length - 1) {
                    sb.append(", ");
                }
            }
        }
        sb.append(".");
        final String lowerCase = sb.toString().toLowerCase();
        this.logger.log(10000000, 328123, lowerCase);
        return lowerCase;
    }
    
    private void replaceWithPhonemes(final TmcMessageExt tmcMessageExt) {
        final Phoneme phoneme = this.phonemeHandler.getPhoneme((int)tmcMessageExt.getMessageID());
        if (phoneme == null) {
            return;
        }
        if (phoneme.getRoadName() != null && !phoneme.getRoadName().equals("")) {
            tmcMessageExt.roadName = phoneme.getRoadName();
        }
        if (phoneme.getDirectionOfRoad1() != null && !phoneme.getDirectionOfRoad1().equals("")) {
            tmcMessageExt.directionOfRoad1 = phoneme.getDirectionOfRoad1();
        }
        if (phoneme.getDirectionOfRoad2() != null && !phoneme.getDirectionOfRoad2().equals("")) {
            tmcMessageExt.directionOfRoad2 = phoneme.getDirectionOfRoad2();
        }
        if (phoneme.getStartLocation() != null && !phoneme.getStartLocation().equals("")) {
            tmcMessageExt.startLocation = phoneme.getStartLocation();
        }
        if (phoneme.getEndLocation() != null && !phoneme.getEndLocation().equals("")) {
            tmcMessageExt.endLocation = phoneme.getEndLocation();
        }
    }
    
    String getSeveralMessagesOnRouteString() {
        final String text = this.hmiService.getText(57004);
        this.logger.log(10000000, 328124, text);
        return text;
    }
    
    String getAvailableMessagesString() {
        return "Folgende Meldungen liegen vor.".toLowerCase();
    }
    
    String getOneMessageOnRouteString() {
        final String lowerCase = this.hmiService.getText(57012).toLowerCase();
        this.logger.log(10000000, 328125, lowerCase);
        return lowerCase;
    }
    
    String getNoMessagesOnRouteString() {
        final String lowerCase = this.hmiService.getText(57005).toLowerCase();
        this.logger.log(10000000, 328126, lowerCase);
        return lowerCase;
    }
}
