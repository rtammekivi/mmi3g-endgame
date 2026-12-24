/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c */
#include "CSensorPhalanx.h"

extern const char wordInitialize[] __asm__("s_09a1c5cc");
extern const char wordFactor[] __asm__("s_09a1c5d8");
extern const char wordBias[] __asm__("s_09a1c5e0");
extern const char wordWheelScale[] __asm__("s_09a1c5e8");
extern const char wordPosition[] __asm__("s_09a1c5f0");
extern const char pointDelimiters[] __asm__("s_09a1c5f4");
extern const char normalDelimiters[] __asm__("s_09a1c5fc");
extern const char wordHeading[] __asm__("s_09a1c604");
extern const char wordDirection[] __asm__("s_09a1c60c");
extern const char wordCount[] __asm__("s_09a1c614");
extern const char wordValues[] __asm__("s_09a1c61c");
extern const char wordCoefficients[] __asm__("s_09a1c624");
extern const char textUnknown[] __asm__("s_09a1c62c");
extern const char wordLoad[] __asm__("s_09a1c63c");
extern const char wordReset[] __asm__("s_09a1c648");
extern const char wordReverse[] __asm__("s_09a1c64c");
extern const char textReverse[] __asm__("s_09a1c660");
extern const char wordNormal[] __asm__("s_09a1c674");
extern const char textNormal[] __asm__("s_09a1c684");
extern const char wordUseTemperature[] __asm__("s_09a1c69c");
extern const char textUseTemperature[] __asm__("s_09a1c6ac");
extern const char wordEstimateTemperature[] __asm__("s_09a1c6c8");
extern const char textEstimateTemperature[] __asm__("s_09a1c6dc");
extern const char wordDisableTemperature[] __asm__("s_09a1c6fc");
extern const char textDisableTemperature[] __asm__("s_09a1c710");
extern const char wordReject[] __asm__("s_09a1c730");
extern const char textReject[] __asm__("s_09a1c748");

class CSentenceReader {
public:
    const char *getRest() const __asm__("FUN_08e7d968");
    int hasWord(const char *word) __asm__("FUN_08e7de38");
    int isValid() const __asm__("FUN_08e78818");
    int isEnd() const __asm__("FUN_08e7d950");
    float readValue() __asm__("FUN_08e78890");
    int readNumber() __asm__("FUN_08e78850");
    int readCoordinate() __asm__("FUN_08ee88c8");
    int readCharacter() __asm__("FUN_08e7db90");
    void setDelimiters(const char *delimiters) __asm__("FUN_08e7d870");
    char *readField(char *buffer, int size) __asm__("FUN_08e7dd4c");
    void skipField() __asm__("FUN_08e7d9f4");
};

int CSensorTelegramSource::execute(CSentenceReader *reader)
{
    enum { BufferSize = 256 };

    const char *text = reader->getRest();
    if (reader->hasWord(wordInitialize)) {
        char buffer[BufferSize];
        float factor = 0.0f;
        float bias = 0.0f;
        float wheelScale = 0.0f;
        int latitude = 0;
        int longitude = 0;
        int heading = 0;
        int direction = 0;
        float c3 = 0.0f;
        float c2 = 0.0f;
        float c1 = 0.0f;
        float c0 = 0.0f;
        int from = 0;
        int temperature = 0;
        int to = 0;
        int count = 0;
        int scaleCount = 0;
        int positionCount = 0;
        int temperatureCount = 0;
        while (reader->isValid() && !reader->isEnd()) {
            if (reader->hasWord(wordFactor)) {
                factor = reader->readValue();
                scaleCount++;
            } else if (reader->hasWord(wordBias)) {
                bias = reader->readValue();
                scaleCount++;
            } else if (reader->hasWord(wordWheelScale)) {
                wheelScale = reader->readValue();
            } else if (reader->hasWord(wordPosition)) {
                reader->setDelimiters(pointDelimiters);
                latitude = reader->readCoordinate();
                longitude = reader->readCoordinate();
                positionCount++;
                reader->setDelimiters(normalDelimiters);
            } else if (reader->hasWord(wordHeading)) {
                heading = reader->readNumber() / 10;
                positionCount++;
            } else if (reader->hasWord(wordDirection)) {
                direction = (short)reader->readNumber();
            } else if (reader->hasWord(wordCount)) {
                count = reader->readNumber();
                temperatureCount++;
            } else if (reader->hasWord(wordValues)) {
                from = (short)reader->readNumber();
                to = (short)reader->readNumber();
                temperature = (short)reader->readNumber();
                temperatureCount++;
            } else if (reader->hasWord(wordCoefficients)) {
                c0 = reader->readValue();
                c1 = reader->readValue();
                c2 = reader->readValue();
                c3 = reader->readValue();
                temperatureCount++;
            } else {
                const char *word = reader->readField(buffer, BufferSize);
                sensorPhalanx()->trace(TRACE_WARNING, textUnknown, word);
                reader->skipField();
            }
        }
        sensorPhalanx()->clear();
        sensorPhalanx()->m_quality.setDirection(direction);
        if (wheelScale != 0.0f) {
            sensorPhalanx()->m_calibration.resetScales(wheelScale);
            sensorPhalanx()->m_calibration.initializeCovariance(0);
        }
        if (positionCount == 2)
            sensorPhalanx()->m_calibration.setPosition(latitude, longitude, heading);
        if (scaleCount == 2)
            sensorPhalanx()->m_calibration.setScales(factor, bias, 0);
        if (temperatureCount == 3)
            sensorPhalanx()->m_calibration.compensation().setCoefficients(count, temperature, from, to, c0, c1, c2, c3);
        return 0;
    }
    if (reader->hasWord(wordLoad)) {
        sensorPhalanx()->clear();
        sensorPhalanx()->readSimulation(text);
        return 0;
    }
    if (reader->hasWord(wordReset)) {
        if (reader->isValid() && reader->readCharacter() == 'S')
            sensorPhalanx()->clear();
        return 1;
    }
    if (reader->hasWord(wordReverse)) {
        CSensorPhalanx *phalanx = sensorPhalanx();
        phalanx->m_4244 = 1;
        phalanx->setReverse(1);
        sensorPhalanx()->trace(TRACE_WARNING, textReverse);
        return 0;
    }
    if (reader->hasWord(wordNormal)) {
        CSensorPhalanx *phalanx = sensorPhalanx();
        phalanx->m_4244 = 0;
        phalanx->setReverse(0);
        sensorPhalanx()->trace(TRACE_INFO, textNormal);
        return 0;
    }
    if (reader->hasWord(wordUseTemperature)) {
        sensorPhalanx();
        sensorPhalanx()->trace(TRACE_INFO, textUseTemperature);
        return 0;
    }
    if (reader->hasWord(wordEstimateTemperature)) {
        sensorPhalanx();
        sensorPhalanx()->trace(TRACE_INFO, textEstimateTemperature);
        return 0;
    }
    if (reader->hasWord(wordDisableTemperature)) {
        sensorPhalanx();
        sensorPhalanx()->trace(TRACE_INFO, textDisableTemperature);
        return 0;
    }
    if (reader->hasWord(wordReject))
        sensorPhalanx()->trace(TRACE_INFO, textReject, reader->getRest());
    return 0;
}
