/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/gps -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 */
#include "CGpsReceiver.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
int isSentenceValid(const char *text) __asm__("FUN_08e7c078");
void reportReset(const char *tag) __asm__("FUN_08e791f4");
int getMagnitude(int value) __asm__("FUN_08049574");

extern const char fieldDelimiters[] __asm__("s_0986f12c");
extern const char binaryHeader[] __asm__("s_0986f130");
extern const char whiteSpace[] __asm__("s_0986f138");
extern const char textDelimiters[] __asm__("s_0986f148");
extern const char romVersion[] __asm__("s_0986f150");
extern const char externalVersion[] __asm__("s_0986f15c");
extern const char antarisName[] __asm__("s_0986f168");
extern const char chipName[] __asm__("s_0986f170");
extern const char antennaStatus[] __asm__("s_0986f178");
extern const char statusOk[] __asm__("s_0986f184");
extern const char statusOpen[] __asm__("s_0986f188");
extern const char statusShort[] __asm__("s_0986f190");
extern const char versionDelimiters[] __asm__("s_0986f198");
extern const char versionPrefix[] __asm__("s_0986f19c");
extern const char antennaText[] __asm__("s_0986f1a0");
extern const char antennaOk[] __asm__("s_0986f1ac");
extern const char antennaShorted[] __asm__("s_0986f1b0");
extern const char antennaOpen[] __asm__("s_0986f1b8");
extern const char antennaUnpowered[] __asm__("s_0986f1c0");
extern const char textFormatCommand[] __asm__("s_0986f1cc");
extern const char binaryFormatCommand[] __asm__("s_0986f1dc");
extern const char binarySolutionTag[] __asm__("s_0986f220");
extern const char visibleSatellitesTag[] __asm__("s_0986f228");
extern const char usedSatellitesTag[] __asm__("s_0986f230");
extern const char minimumTag[] __asm__("s_0986f238");
extern const char positionTag[] __asm__("s_0986f240");
extern const char courseTag[] __asm__("s_0986f248");
extern const char residualsTag[] __asm__("s_0986f250");
extern const char errorsTag[] __asm__("s_0986f258");
extern const char textTag[] __asm__("s_0986f260");
extern const char versionTag[] __asm__("s_0986f268");
extern const char signalTag[] __asm__("s_0986f270");
extern const char rangeResidualsTag[] __asm__("s_0986f274");
extern const char satelliteAmountTag[] __asm__("s_0986f27c");
extern const char positionAidTag[] __asm__("s_0986f280");
extern const char signalsTag[] __asm__("s_0986f284");
extern const char accuracyTag[] __asm__("s_0986f28c");
extern const char resetTag[] __asm__("s_0986f294");
extern const char ubxTag[] __asm__("s_0986f2a0");
extern const char bootLoaderTag[] __asm__("s_0986f2a4");
extern const char bootTag[] __asm__("s_0986f2ac");
extern const char completionFormat[] __asm__("s_0986f1f8");
extern const char debugCommand[] __asm__("s_0986f1ec");

inline void CGpsReceiver::clearSolution()
{
    memset(&m_solution, 0, sizeof(m_solution));
    for (unsigned i = 0; i < 16; i++)
        m_solution.m_averages[i] = 0;
    memset(m_usedSatellites, 0, sizeof(m_usedSatellites));
}

void CGpsReceiver::reset()
{
    m_listener = 0;
    memset(&m_solution, 0, sizeof(m_solution));
    memset(m_usedSatellites, 0, sizeof(m_usedSatellites));
    m_reportedAmount = 0;
    m_message = 0;
    m_source = 0;
    m_lastSource = 0;
    m_completed = 0;
    m_receiver = 0;
    m_version = 0;
    m_format = 0;
    m_wantedFormat = 2;
    m_repeats = 0;
    m_averageSignal = 0;
    m_signalAmount = 0;
    m_signalMessages = 0;
    m_antennaMessages = 0;
    clearSolution();
}

void CGpsReceiver::setSource(int source, CSentenceReader &reader)
{
    short hours = reader.readDigits(2);
    short minutes = reader.readDigits(2);
    float value = reader.readValue();
    short seconds = (short)value;
    short milliseconds = (short)((value - seconds) * 1000.0f);
    setSource(source, seconds * 1000 + minutes * 60000 + milliseconds + hours * 3600000);
    m_solution.m_hours = hours;
    m_solution.m_minutes = minutes;
    m_solution.m_seconds = seconds;
    m_solution.m_milliseconds = milliseconds;
    m_completed |= 1;
}

void CGpsReceiver::readResiduals(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(2, reader);
    reader.skipField();
    m_solution.m_hasResiduals = 1;
    m_solution.m_residualMaximum = 0;
    m_solution.m_residualSum = 0;
    m_solution.m_amount = m_solution.m_satelliteAmount;
    for (int i = 0; i < m_solution.m_satelliteAmount; i++) {
        m_solution.m_residuals[i] = reader.readNumber();
        if (getMagnitude(m_solution.m_residuals[i]) > m_solution.m_residualMaximum)
            m_solution.m_residualMaximum = getMagnitude(m_solution.m_residuals[i]);
        m_solution.m_residualSum += getMagnitude(m_solution.m_residuals[i]);
    }
    if (m_solution.m_satelliteAmount)
        m_solution.m_residualSum /= m_solution.m_satelliteAmount;
}

void CGpsReceiver::readErrors(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    m_solution.m_hasErrors = 1;
    setSource(3, reader);
    reader.skipField();
    reader.skipField();
    reader.skipField();
    reader.skipField();
    m_solution.m_errors[0] = (int)reader.readValue();
    m_solution.m_errors[1] = (int)reader.readValue();
    m_solution.m_errors[2] = (int)reader.readValue();
}

int CGpsReceiver::readBinaryBlock(CSentenceReader &reader, SGpsBinaryBlock *const block)
{
    if (!reader.skipText(binaryHeader))
        return 0;
    reader.setDelimiters(whiteSpace);
    memset(block, 0, sizeof(*block));
    block->m_kind = reader.readUnsignedByte(2);
    block->m_shifts[0] = reader.readByte(2);
    block->m_shifts[1] = reader.readByte(2);
    block->m_shifts[2] = reader.readByte(2);
    block->m_shifts[3] = reader.readByte(2);
    block->m_shifts[4] = reader.readByte(2);
    block->m_shifts[5] = reader.readByte(2);
    block->m_shifts[6] = reader.readByte(2);
    block->m_amplitudes[0] = reader.readLong(8);
    block->m_amplitudes[1] = reader.readLong(8);
    block->m_amplitudes[2] = reader.readLong(8);
    block->m_amplitudes[3] = reader.readLong(8);
    block->m_corrections[0] = reader.readShort(4);
    block->m_corrections[1] = reader.readShort(4);
    block->m_corrections[2] = reader.readShort(4);
    block->m_corrections[3] = reader.readShort(4);
    block->m_angles[0] = reader.readLong(8);
    block->m_angles[1] = reader.readLong(8);
    block->m_angles[2] = reader.readLong(8);
    block->m_rates[0] = reader.readShort(4);
    block->m_rates[1] = reader.readShort(4);
    block->m_rates[2] = reader.readShort(4);
    block->m_health = reader.readUnsignedByte(2);
    block->m_week = reader.readUnsignedByte(2);
    block->m_epoch = reader.readUnsignedShort(4);
    block->m_clock = reader.readUnsignedShort(4);
    m_completed = 63;
    if (reader.isValid())
        return 1;
    return 0;
}

void CGpsReceiver::readText(CSentenceReader &reader)
{
    reader.setDelimiters(textDelimiters);
    reader.skipField();
    reader.skipField();
    reader.skipField();
    reader.skipField();
    if (reader.skipText(romVersion)) {
        m_version = (int)(reader.readVersion() * 100.0f + 0.5f);
        if (!m_receiver && m_version < 4.0)
            m_receiver = 4;
    } else if (reader.skipText(externalVersion)) {
        m_version = (int)(reader.readVersion() * 100.0f + 0.5f);
        if (!m_receiver && m_version < 4.0)
            m_receiver = 4;
    } else if (reader.skipText(antarisName) && reader.skipText(chipName)) {
        switch (reader.readCharacter()) {
        case '0':
            m_receiver = 4;
            break;
        case 'x':
            m_receiver = 5;
            break;
        default:
            m_receiver = 0;
            break;
        }
        m_version = 0;
        m_source = 0;
        m_lastSource = 0;
        m_completed = 0;
    } else if (reader.skipText(antennaStatus)) {
        m_antennaMessages++;
        if (reader.skipText(statusOk))
            m_solution.m_antenna = 1;
        else if (reader.skipText(statusOpen))
            m_solution.m_antenna = 2;
        else if (reader.skipText(statusShort))
            m_solution.m_antenna = 3;
        else
            m_solution.m_antenna = 0;
    }
}

void CGpsReceiver::readPosition(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(4, reader);
    int degrees = reader.readDigits(2);
    float minutes = reader.readValue();
    float latitude = degrees + minutes / 60.0f;
    if (reader.readCharacter() == 'S')
        latitude = -latitude;
    degrees = reader.readDigits(3);
    minutes = reader.readValue();
    float longitude = degrees + minutes / 60.0f;
    if (reader.readCharacter() == 'W')
        longitude = -longitude;
    m_solution.m_latitude = (int)(latitude * 1000000.0f);
    m_solution.m_longitude = (int)(longitude * 1000000.0f);
    switch (reader.readNumber()) {
    default:
        m_solution.m_quality = 0;
        break;
    case 0:
        m_solution.m_quality = 1;
        break;
    case 1:
        m_solution.m_quality = 2;
        break;
    case 2:
        m_solution.m_quality = 3;
        break;
    case 6:
        m_solution.m_quality = 4;
        break;
    }
    m_solution.m_satelliteAmount = reader.readNumber();
    m_solution.m_horizontalDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    m_solution.m_altitude = (int)(reader.readValue() * 10.0f);
    reader.skipField();
    m_solution.m_geoidSeparation = (int)(reader.readValue() * 10.0f);
    reader.skipField();
    m_completed |= 34;
}

void CGpsReceiver::readUsedSatellites(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(5, 0);
    reader.readCharacter();
    switch (reader.readCharacter()) {
    case '2':
        m_solution.m_fixMode = 2;
        break;
    case '3':
        m_solution.m_fixMode = 3;
        m_solution.m_heightAccuracy = 32;
        break;
    }
    if (!m_antennaMessages && (m_solution.m_fixMode & 3) > 1)
        m_solution.m_antenna = 1;
    unsigned amount = 0;
    const char *text = reader.getRest();
    if (text) {
        while (*text) {
            if (*text++ == ',')
                amount++;
        }
        amount -= 2;
    }
    if (amount < 12)
        amount = 12;
    if (amount > 16)
        amount = 16;
    unsigned i;
    for (i = 0; i < amount; i++)
        m_usedSatellites[i] = reader.readNumber();
    for (; i < 16; i++)
        m_usedSatellites[i] = 0;
    m_solution.m_positionDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    m_solution.m_horizontalDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    m_solution.m_verticalDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    m_completed |= 4;
}

void CGpsReceiver::readVisibleSatellites(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    m_solution.m_hasSatellites = 1;
    int total = reader.readNumber();
    int number = reader.readNumber();
    m_solution.m_visibleAmount = reader.readNumber();
    int first = number * 4 - 4;
    if ((unsigned)first <= 8) {
        for (int i = first; i < first + 4; i++) {
            if (i < 16) {
                m_solution.m_satellites[i] = reader.readNumber();
                m_solution.m_elevations[i] = reader.readNumber();
                m_solution.m_azimuths[i] = reader.readNumber();
                m_solution.m_signals[i] = reader.readNumber();
                if (m_solution.m_satellites[i] > 0 || m_solution.m_signals[i] > 0 || m_solution.m_elevations[i] > 0)
                    m_solution.m_amount = i;
            }
        }
    }
    if (total == number) {
        setSource(6, 0);
        for (unsigned i = 0; i < 16; i++) {
            if (!m_usedSatellites[i])
                break;
            for (int j = 0; j < m_solution.m_amount; j++) {
                if (m_solution.m_satellites[j] == m_usedSatellites[i]) {
                    m_solution.m_isUsed[j] |= 1;
                    break;
                }
            }
        }
    }
}

void CGpsReceiver::readCourse(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(7, 0);
    m_solution.m_course = (short)(reader.readValue() * 10.0f + 0.5f);
    reader.skipField();
    reader.skipField();
    reader.skipField();
    reader.skipField();
    reader.skipField();
    m_solution.m_speed = (int)(reader.readValue() * 100.0f);
    m_completed |= 16;
}

void CGpsReceiver::readVersion(CSentenceReader &reader)
{
    reader.setDelimiters(versionDelimiters);
    reader.setLenient();
    reader.skipField();
    reader.skipField();
    setSource(8, 0);
    if (reader.skipText(versionPrefix)) {
        short version = (short)(reader.readValue() * 100.0f);
        m_version = version;
        m_solution.m_version = version;
        m_solution.m_receiver = m_receiver;
        m_solution.m_antenna = 0;
        if (reader.skipText(antennaText)) {
            if (reader.skipText(antennaOk))
                m_solution.m_antenna = 1;
            else if (reader.skipText(antennaShorted))
                m_solution.m_antenna = 3;
            else if (reader.skipText(antennaOpen))
                m_solution.m_antenna = 2;
        } else if (reader.skipText(antennaUnpowered)) {
            m_solution.m_antenna = 4;
        }
    }
}

void CGpsReceiver::requestFormat()
{
    if (m_version < 200 || m_version > 9999 || !m_format || m_wantedFormat == m_format || (m_receiver < 1 || m_receiver > 3))
        return;
    switch (m_wantedFormat) {
    case 4:
        sendCommand(textFormatCommand);
        break;
    case 1:
        sendCommand(binaryFormatCommand);
        break;
    case 2: {
        if (m_format != 1 && m_format != 2)
            sendCommand(binaryFormatCommand);
        int hasDebugging = (m_version >= 218 && m_version <= 299) | (m_version > 400);
        if (hasDebugging)
            sendCommand(debugCommand);
        break;
    }
    }
}

void CGpsReceiver::readRangeResiduals(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(9, 0);
    m_solution.m_hasResiduals = 1;
    m_solution.m_residualMaximum = 0;
    m_solution.m_residualSum = reader.readNumber();
    for (int i = 0; i < 12; i++) {
        m_solution.m_residuals[i] = reader.readNumber();
        if (getMagnitude(m_solution.m_residuals[i]) > m_solution.m_residualMaximum)
            m_solution.m_residualMaximum = getMagnitude(m_solution.m_residuals[i]);
    }
}

int CGpsReceiver::getSolution(SGpsSolution *const solution)
{
    int isComplete = 0;
    if (m_lastSource && m_lastSource == m_source) {
        if (!m_solution.m_day)
            return 0;
        memcpy(solution, &m_solution, sizeof(m_solution));
        if (!solution->m_version) {
            if (!m_version) {
                if (m_receiver == 4)
                    m_version = 300;
                else if (m_receiver == 5)
                    m_version = 500;
                else if (m_receiver == 0)
                    m_version = 10100;
            }
            solution->m_version = m_version;
        }
        if (!m_receiver && (m_format == 1 || m_format == 2)) {
            if (m_version >= 100 && m_version <= 199)
                m_receiver = 1;
            else if (m_version >= 200 && m_version <= 398)
                m_receiver = 2;
            else if (m_version >= 400 && m_version <= 499)
                m_receiver = 3;
        }
        if (solution->m_version > 0)
            m_version = solution->m_version;
        clearSolution();
        m_solution.m_version = m_version;
        m_solution.m_receiver = m_receiver;
        m_solution.m_antenna = solution->m_antenna;
        requestFormat();
        if (solution->m_hasSatellites) {
            if (!solution->m_amount)
                solution->m_amount = solution->m_satelliteAmount;
            if ((solution->m_fixMode & 3) > 1) {
                int maximum = 0;
                for (int i = 0; i < solution->m_amount; i++) {
                    if (solution->m_signals[i] > maximum)
                        maximum = solution->m_signals[i];
                }
                m_averageSignal = (m_averageSignal * m_signalAmount + maximum) / (m_signalAmount + 1);
                if (m_signalAmount < 10)
                    m_signalAmount++;
            }
            if (m_averageSignal >= 47.0f) {
                solution->m_signal = 3;
            } else if (m_averageSignal >= 45.0f) {
                solution->m_signal = 2;
            } else if (m_averageSignal >= 5.0f) {
                solution->m_signal = 1;
            } else {
                solution->m_signal = 0;
                m_signalAmount = 0;
            }
        }
        isComplete = m_completed == 63;
        if (!isComplete && m_listener)
            m_listener->log(3, completionFormat, m_completed);
        m_completed = 0;
    }
    return isComplete;
}

void CGpsReceiver::readSignal(CSentenceReader &reader)
{
    if (m_reportedAmount > 15)
        return;
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    reader.skipField();
    short satellite = reader.readShortNumber();
    reader.skipField();
    float average = reader.readValue();
    reader.skipField();
    short signal = reader.readShortNumber();
    reader.skipField();
    if (reader.readNumber()) {
        m_solution.m_satellites[m_reportedAmount] = satellite;
        m_solution.m_signals[m_reportedAmount] = signal;
        m_solution.m_averages[m_reportedAmount] = average;
        m_reportedAmount++;
        if (m_reportedAmount == m_solution.m_amount) {
            m_solution.m_hasSatellites = 1;
            setSource(11, 0);
        }
    }
}

void CGpsReceiver::readSignals(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    m_signalMessages++;
    m_solution.m_amount = reader.readShortNumber();
    if (m_solution.m_amount > 16)
        m_solution.m_amount = 16;
    for (int i = 0; i < m_solution.m_amount; i++) {
        m_solution.m_satellites[i] = reader.readShortNumber();
        m_solution.m_signals[i] = reader.readShortNumber();
        m_solution.m_averages[i] = reader.readValue();
    }
    m_solution.m_hasSatellites = 1;
    setSource(13, 0);
}

int CGpsReceiver::readSentence(CSentenceReader &reader, SGpsSolution *const solution, int message)
{
    if (!isSentenceValid(reader.getRest())) {
        clearSolution();
        m_completed = 0;
        return 0;
    }
    m_message = message;
    if (reader.skipText(binarySolutionTag)) {
        if (m_format != 2)
            m_format = 1;
        readBinarySolution(reader, &m_solution);
        return getSolution(solution);
    }
    if (reader.skipText(visibleSatellitesTag)) {
        readVisibleSatellites(reader);
        return getSolution(solution);
    }
    if (reader.skipText(usedSatellitesTag)) {
        readUsedSatellites(reader);
        return getSolution(solution);
    }
    if (reader.skipText(minimumTag)) {
        if (m_format <= 3)
            m_format = 4;
        readMinimum(reader);
        return getSolution(solution);
    }
    if (reader.skipText(positionTag)) {
        readPosition(reader);
        return getSolution(solution);
    }
    if (reader.skipText(courseTag)) {
        readCourse(reader);
        return getSolution(solution);
    }
    if (reader.skipText(residualsTag)) {
        readResiduals(reader);
        return getSolution(solution);
    }
    if (reader.skipText(errorsTag)) {
        readErrors(reader);
        return getSolution(solution);
    }
    if (reader.skipText(textTag)) {
        readText(reader);
        return 0;
    }
    if (reader.skipText(versionTag)) {
        readVersion(reader);
        return getSolution(solution);
    }
    if (reader.skipText(signalTag)) {
        readSignal(reader);
        return getSolution(solution);
    }
    if (reader.skipText(rangeResidualsTag)) {
        m_format = 2;
        readRangeResiduals(reader);
        return getSolution(solution);
    }
    if (reader.skipText(satelliteAmountTag)) {
        readSatelliteAmount(reader);
        return getSolution(solution);
    }
    if (reader.skipText(positionAidTag)) {
        m_source = 12;
        return getSolution(solution);
    }
    if (reader.skipText(signalsTag)) {
        readSignals(reader);
        return getSolution(solution);
    }
    if (reader.skipText(accuracyTag)) {
        readTimes(reader);
        return getSolution(solution);
    }
    if (reader.skipText(resetTag)) {
        reportReset(resetTag);
        return 0;
    }
    if (reader.skipText(ubxTag)) {
        if (m_format != 5)
            m_format = 5;
    } else if (reader.skipText(bootLoaderTag)) {
        m_format = 0;
        m_source = 0;
        m_lastSource = 0;
        m_completed = 0;
    } else if (reader.skipText(bootTag)) {
        m_format = 0;
        m_source = 0;
        m_lastSource = 0;
        m_completed = 0;
    }
    return 0;
}

void CGpsReceiver::readMinimum(CSentenceReader &reader)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    setSource(1, reader);
    int status = reader.readCharacter();
    int degrees = reader.readDigits(2);
    float minutes = reader.readValue();
    float latitude = degrees + minutes / 60.0f;
    if (reader.readCharacter() == 'S')
        latitude = -latitude;
    degrees = reader.readDigits(3);
    minutes = reader.readValue();
    float longitude = degrees + minutes / 60.0f;
    if (reader.readCharacter() == 'W')
        longitude = -longitude;
    m_solution.m_latitude = (int)(latitude * 1000000.0f);
    m_solution.m_longitude = (int)(longitude * 1000000.0f);
    if (reader.peekCharacter() != ',')
        m_solution.m_speed = (int)(reader.readValue() * 1.852f * 100.0f + 0.5f);
    else
        reader.skipField();
    if (reader.peekCharacter() != ',')
        m_solution.m_course = (short)(reader.readValue() * 10.0f + 0.5f);
    else
        reader.skipField();
    m_solution.m_day = reader.readDigits(2);
    m_solution.m_month = reader.readDigits(2);
    m_solution.m_year = reader.readNumber() + 2000;
    reader.skipField();
    reader.skipField();
    int mode = reader.readCharacter();
    if ((m_solution.m_fixMode <= 1) & (status == 'A')) {
        int isFixed = (mode == 'A') | (mode == 'D');
        if (isFixed)
            m_solution.m_fixMode = 2;
    }
    if (m_solution.m_hours > 23 || m_solution.m_minutes > 59 || m_solution.m_seconds > 59 || m_solution.m_day <= 0
        || m_solution.m_day > 31 || m_solution.m_month <= 0 || m_solution.m_month > 12 || m_solution.m_year <= 1994
        || m_solution.m_year > 2100)
        m_solution.m_fixMode = 0;
    m_completed |= 26;
}

void CGpsReceiver::readBinarySolution(CSentenceReader &reader, SGpsSolution *const solution)
{
    reader.setDelimiters(fieldDelimiters);
    reader.setLenient();
    reader.skipField();
    memset(solution, 0, sizeof(*solution));
    for (unsigned i = 0; i < 16; i++)
        solution->m_averages[i] = 0;
    solution->m_lastMessage = m_message;
    m_lastSource = m_source;
    m_source = 14;
    switch (reader.readNumber()) {
    default:
        solution->m_fixMode = 0;
        break;
    case 1:
        solution->m_fixMode = 1;
        break;
    case 2:
        solution->m_fixMode = 2;
        break;
    case 3:
        solution->m_fixMode = 3;
        break;
    case 4:
        solution->m_fixMode = 4;
        break;
    }
    switch (reader.readNumber()) {
    default:
        solution->m_antenna = 0;
        break;
    case 1:
        solution->m_antenna = 1;
        break;
    case 2:
        solution->m_antenna = 3;
        break;
    case 3:
        solution->m_antenna = 2;
        break;
    case 4:
        solution->m_antenna = 4;
        break;
    }
    solution->m_hours = reader.readDigits(2);
    solution->m_minutes = reader.readDigits(2);
    solution->m_seconds = reader.readDigits(2);
    solution->m_milliseconds = reader.readDigits(2) * 10;
    reader.readDigits(1);
    solution->m_day = reader.readDigits(2);
    solution->m_month = reader.readDigits(2);
    solution->m_year = reader.readDigits(4);
    reader.skipField();
    int hemisphere = reader.readCharacter();
    int degrees = reader.readDigits(2);
    float minutes = reader.readValue();
    float latitude = degrees + minutes / 60.0f;
    if (hemisphere == 'S')
        latitude = -latitude;
    hemisphere = reader.readCharacter();
    degrees = reader.readDigits(3);
    minutes = reader.readValue();
    float longitude = degrees + minutes / 60.0f;
    if (hemisphere == 'W')
        longitude = -longitude;
    solution->m_latitude = (int)(latitude * 1000000.0f);
    solution->m_longitude = (int)(longitude * 1000000.0f);
    solution->m_satelliteAmount = reader.readNumber();
    solution->m_visibleAmount = reader.readNumber();
    solution->m_speed = (int)(reader.readValue() * 1.852f * 100.0f + 0.5f);
    solution->m_course = (short)(reader.readValue() * 10.0f + 0.5f);
    solution->m_altitude = (int)(reader.readValue() * 10.0f + 0.5f);
    solution->m_positionDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    solution->m_horizontalDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    solution->m_verticalDilution = (short)(reader.readValue() * 10.0f + 0.5f);
    solution->m_geoidSeparation = (int)(reader.readValue() * 10.0f + 0.5f);
    solution->m_version = reader.readNumber();
    m_version = solution->m_version;
    solution->m_heightAccuracy = reader.readNumber();
    solution->m_receiver = m_receiver;
    if (solution->m_hours > 23 || solution->m_minutes > 59 || solution->m_seconds > 59 || solution->m_day <= 0
        || solution->m_day > 31 || solution->m_month <= 0 || solution->m_month > 12 || solution->m_year <= 1994
        || solution->m_year > 2100)
        solution->m_fixMode = 0;
    solution->m_time = solution->m_seconds * 1000 + solution->m_minutes * 60000 + solution->m_milliseconds
        + solution->m_hours * 3600000;
    m_completed = 63;
}
