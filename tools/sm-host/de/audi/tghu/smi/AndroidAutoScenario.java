package de.audi.tghu.smi;

import de.audi.tghu.fwhmi.AndroidAutoLink;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;

class AndroidAutoScenario {
    static final int SHOW = 1080, HIDE = 1081, END = 1082, SOUND = 1083, TO_MEDIA = 1084, TO_TUNER = 1085;
    static int video = -1;
    static Object link;

    static void setup() {
        int[] ready = {64, 57, 58, 60, 54, 56, 53};
        for (int i = 0; i < ready.length; ++i) {
            SmTest.set(ready[i], 1);
        }
        SmTest.set(29, 1);
    }

    static void session(boolean on) throws Exception {
        Field f = AndroidAutoLink.class.getDeclaredField("instance");
        f.setAccessible(true);
        if (link == null) {
            Constructor c = AndroidAutoLink.class.getDeclaredConstructor(new Class[0]);
            c.setAccessible(true);
            link = c.newInstance(new Object[0]);
        }
        f.set(null, link);
        Field s = AndroidAutoLink.class.getDeclaredField("session");
        s.setAccessible(true);
        s.setBoolean(link, on);
    }

    static void lit(int key) throws Exception {
        Field f = AndroidAutoLink.class.getDeclaredField("litKey");
        f.setAccessible(true);
        f.setInt(link, key);
    }

    static int mod() {
        return SmTest.leaf() / 10000;
    }

    static boolean c(String s) {
        return SmTest.called(s);
    }

    static boolean video() {
        if (video == -1 && SmTest.screen == 37) {
            video = SmTest.leaf();
        }
        return SmTest.leaf() == video && SmTest.screen == 37;
    }

    static void run() throws Exception {
        session(true);
        int tuner = SmTest.leaf();
        SmTest.expect("start in the tuner", mod() == 1);

        SmTest.fire(SHOW);
        SmTest.expect("show over the tuner", video() && c("TunerActionProxy.hmiDeactivated") && !c("MediaActionProxy") && !c("TunerActionProxy.audioFocusLost") && c("kbd.setHKIlluminationExclusive[1, true]"));
        SmTest.fire(SHOW);
        SmTest.expect("show again", video() && SmTest.calls.size() == 1 && c("kbd.setHKIlluminationExclusive[1, true]"));
        lit(5);
        SmTest.fire(SHOW);
        SmTest.expect("NAV key with Android Auto shown", video() && SmTest.calls.size() == 1 && c("kbd.setHKIlluminationExclusive[5, true]"));
        SmTest.fire(TO_MEDIA);
        SmTest.expect("NAV stays lit when media takes the audio", video() && c("kbd.setHKIlluminationExclusive[5, true]"));
        SmTest.fire(TO_TUNER);
        lit(2);
        SmTest.fire(SHOW);
        SmTest.expect("MED key with Android Auto shown", video() && c("kbd.setHKIlluminationExclusive[2, true]"));
        SmTest.fire(101);
        lit(5);
        SmTest.fire(SHOW);
        SmTest.expect("NAV key over the tuner", video() && c("kbd.setHKIlluminationExclusive[5, true]") && !c("kbd.setHKIlluminationExclusive[1, true]"));
        lit(0);
        SmTest.fire(SHOW);
        SmTest.expect("HOME: the light follows the audio again", video() && c("kbd.setHKIlluminationExclusive[1, true]"));
        SmTest.fire(SOUND);
        SmTest.expect("sound menu", mod() == 10 && SmTest.screen != 37);
        int tone = SmTest.leaf();
        SmTest.fire(121);
        SmTest.expect("BACK out of the sound menu", video());
        SmTest.fire(SOUND);
        SmTest.fire(134);
        SmTest.expect("sound key again closes it", video());
        SmTest.fire(SOUND);
        SmTest.fire(SHOW);
        SmTest.expect("show while the sound menu is open", video());
        SmTest.fire(SOUND);
        SmTest.fire(TO_MEDIA);
        SmTest.expect("audio to media in the sound menu", SmTest.leaf() == tone && c("MediaActionProxy.takeAudio"));
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio to tuner in the sound menu", SmTest.leaf() == tone && c("TunerActionProxy.takeAudio") && c("FrameworkActionProxy.activeApplication[1]"));
        SmTest.fire(END);
        SmTest.expect("session end in the sound menu", SmTest.leaf() == tuner && c("TunerActionProxy.hmiActivated"));

        SmTest.fire(SHOW);
        SmTest.fire(TO_MEDIA);
        SmTest.expect("audio to media over the tuner", video() && c("TunerActionProxy.audioFocusLost") && c("TunerActionProxy.releaseAudio") && c("MediaActionProxy.takeAudio") && c("FrameworkActionProxy.activeApplication[2]") && c("kbd.setHKIlluminationExclusive[2, true]") && !c("hmiActivated"));
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio back to the tuner over the tuner", video() && c("MediaActionProxy.audioFocusLost") && c("MediaActionProxy.releaseAudio") && c("TunerActionProxy.takeAudio") && c("FrameworkActionProxy.activeApplication[1]") && c("kbd.setHKIlluminationExclusive[1, true]"));
        SmTest.fire(TO_MEDIA);
        SmTest.fire(HIDE);
        SmTest.expect("hide with the audio and the tuner under: media", mod() == 2 && c("MediaActionProxy.hmiActivated") && c("FrameworkActionProxy.activeApplication[2]"));
        int media = SmTest.leaf();
        SmTest.fire(SHOW);
        SmTest.expect("show over media", video() && c("kbd.setHKIlluminationExclusive[2, true]"));
        SmTest.fire(HIDE);
        SmTest.expect("hide over media", SmTest.leaf() == media);
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio to the tuner with media in front: the tuner", mod() == 1 && c("TunerActionProxy.hmiActivated") && c("MediaActionProxy.audioFocusLost") && !c("TunerActionProxy.takeAudio"));
        tuner = SmTest.leaf();
        SmTest.fire(TO_MEDIA);
        SmTest.expect("audio to media with the tuner in front: Android Auto", video() && c("MediaActionProxy.takeAudio") && c("FrameworkActionProxy.activeApplication[2]") && c("kbd.setHKIlluminationExclusive[2, true]"));
        SmTest.fire(END);
        SmTest.expect("session end over the tuner: the tuner", SmTest.leaf() == tuner && c("TunerActionProxy.hmiActivated") && c("MediaActionProxy.audioFocusLost"));

        SmTest.fire(104);
        int nav = SmTest.leaf();
        SmTest.expect("NAV", mod() == 4);
        SmTest.fire(TO_MEDIA);
        SmTest.expect("audio to media with the navigation in front", SmTest.leaf() == nav && c("MediaActionProxy.takeAudio") && c("FrameworkActionProxy.activeAudio[2]") && !c("activeApplication") && !c("kbd."));
        SmTest.fire(SHOW);
        SmTest.expect("show over the navigation with media audio", video() && c("kbd.setHKIlluminationExclusive[2, true]"));
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio to the tuner over the navigation", video() && c("TunerActionProxy.takeAudio") && c("FrameworkActionProxy.activeAudio[1]") && c("kbd.setHKIlluminationExclusive[5, true]"));
        SmTest.fire(TO_MEDIA);
        SmTest.fire(HIDE);
        SmTest.expect("hide over the navigation", SmTest.leaf() == nav);
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio to the tuner with the navigation in front", SmTest.leaf() == nav && c("TunerActionProxy.takeAudio") && c("FrameworkActionProxy.activeAudio[1]"));

        int[] keys = {101, 102, 103, 104, 105, 106, 107};
        for (int i = 0; i < keys.length; ++i) {
            SmTest.fire(SHOW);
            boolean bl = video();
            SmTest.fire(keys[i]);
            SmTest.expect("application key " + keys[i] + " from Android Auto", bl && SmTest.leaf() != video && SmTest.screen != 37);
        }
        SmTest.fire(101);
        tuner = SmTest.leaf();
        SmTest.fire(SHOW);
        SmTest.fire(111);
        SmTest.expect("SETUP from Android Auto over the tuner", SmTest.leaf() != video && SmTest.leaf() != tuner && SmTest.screen != 37);
        SmTest.fire(101);
        SmTest.fire(1008);
        SmTest.expect("Bluetooth settings (stock state 15)", SmTest.leaf() != tuner);
        SmTest.fire(SHOW);
        SmTest.expect("show over the Bluetooth settings", video());
        SmTest.fire(HIDE);
        SmTest.expect("hide: the application before the settings", mod() == 1);

        session(false);
        SmTest.fire(101);
        tuner = SmTest.leaf();
        SmTest.fire(TO_MEDIA);
        SmTest.expect("audio to media without a session, tuner in front", SmTest.leaf() == tuner && c("MediaActionProxy.takeAudio"));
        SmTest.fire(TO_TUNER);
        SmTest.expect("audio back", SmTest.leaf() == tuner && c("TunerActionProxy.takeAudio"));
        for (int i = 0; i < 300; ++i) {
            SmTest.fire(SHOW);
            SmTest.fire(SOUND);
            SmTest.fire(TO_MEDIA);
            SmTest.fire(i % 3 == 0 ? HIDE : i % 3 == 1 ? END : 121);
            SmTest.fire(TO_TUNER);
            SmTest.fire(keys[i % keys.length]);
        }
        SmTest.expect("300 rounds", true);
    }
}
