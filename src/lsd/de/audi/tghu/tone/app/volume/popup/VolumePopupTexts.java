package de.audi.tghu.tone.app.volume.popup;

import de.audi.atip.i18n.I18NTarget;

public class VolumePopupTexts {
    static final int FIRST = 7377;
    static final int UNAVAILABLE = 7385;
    private static final String[] ENGLISH = new String[]{"Entertainment volume", "Ring tone volume", "Volume of telephone call", "TP memo volume", "Volume of spoken cues", "Volume of TMC traffic messages", "Speech dialogue system volume", "Traffic programme volume", "currently unavailable"};
    private static final String[][] TEXTS = new String[][]{
        {"de", "Lautstärke Entertainment", "Lautstärke Rufton", "Lautstärke Telefongespräch", "Lautstärke TP-Memo", "Lautstärke Nav-Ansage", "Lautstärke TMC Verkehrsmeldung", "Lautstärke Sprachdialogsystem", "Lautstärke Verkehrsfunk", "zurzeit nicht verfügbar"},
        {"es", "Volumen Entertainment", "Volumen tono llamada", "Volumen de la conversación telefónica", "Volumen Memo TP", "Volumen de las indicaciones de navegación", "Volumen de las noticias de tráfico TMC", "Volumen sistema de manejo por voz", "Volumen de la información del tráfico", "no disponible de momento"},
        {"fr", "Volume divertissement", "Volume de la sonnerie", "Volume de la conversation", "Volume TP-info", "Volume instructions de navigation", "Volume messages routiers TMC", "Volume système à commande vocale", "Volume infos routières", "non disponible actuellement"},
        {"it", "Volume entertainment", "Volume suoneria", "Volume conversazione telefonica", "Volume memo TP", "Volume istruzioni navigazione", "Volume comunicato sul traffico TMC", "Volume sistema vocale interattivo", "Volume notiziari traffico", "non disponibile al momento"},
        {"nl", "Volume entertainment", "Volume beltoon", "Volume telefoongesprek", "Volume TP-memo", "Vol. gesproken nav.-aanwijzingen", "Volume TMC verkeersmelding", "Volume spraakbedieningssysteem", "Volume verkeersinformatie", "momenteel niet beschikbaar"},
        {"pt", "Volume Entertainment", "Volume do toque do telefone", "Volume da conversação telefónica", "Volume da memória TP", "Volume instruções de navegação", "Volume das informações de trânsito TMC", "Volume do sist. de comando por voz", "Volume das informações de trânsito", "de momento indisponível"},
        {"ru", "Развлекательная громкость", "Громкость сигнала вызова", "Громкость телефонного разговора", "Громкость TP-памяти", "Громкость навигационных сообщений", "Громкость дорожных сообщений TMC", "Громкость системы голосового управления", "Громкость дорожного вещания", "сейчас нет доступа"}};

    public static boolean contains(int textId) {
        return textId >= FIRST && textId <= UNAVAILABLE;
    }

    public static String get(int textId, int language) {
        String code = I18NTarget.LANGUAGES[language].getCode();
        for (int i = 0; i < TEXTS.length; ++i) {
            if (code.startsWith(TEXTS[i][0])) {
                return TEXTS[i][1 + textId - FIRST];
            }
        }
        return ENGLISH[textId - FIRST];
    }
}
