/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CHBMessageStream;

enum PhoneValue0 { phoneValue0Max = 0x7fffffff };
enum PhoneValue40 { phoneValue40Max = 0x7fffffff };
enum PhoneValue52 { phoneValue52Max = 0x7fffffff };
enum PhoneValue216 { phoneValue216Max = 0x7fffffff };
enum PhoneValue256 { phoneValue256Max = 0x7fffffff };
enum PhoneValue264 { phoneValue264Max = 0x7fffffff };
enum PhoneValue268 { phoneValue268Max = 0x7fffffff };
enum PhoneValue272 { phoneValue272Max = 0x7fffffff };
enum PhoneValue276 { phoneValue276Max = 0x7fffffff };
enum PhoneValue280 { phoneValue280Max = 0x7fffffff };
enum PhoneValue284 { phoneValue284Max = 0x7fffffff };
enum PhoneValue288 { phoneValue288Max = 0x7fffffff };
enum PhoneValue292 { phoneValue292Max = 0x7fffffff };
enum PhoneValue384 { phoneValue384Max = 0x7fffffff };
enum PhoneValue388 { phoneValue388Max = 0x7fffffff };
enum PhoneValue392 { phoneValue392Max = 0x7fffffff };
enum PhoneValue396 { phoneValue396Max = 0x7fffffff };
enum PhoneValue400 { phoneValue400Max = 0x7fffffff };
enum PhoneValue420 { phoneValue420Max = 0x7fffffff };
enum PhoneValue424 { phoneValue424Max = 0x7fffffff };

class CCallList {
public:
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_084d9c2c");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_084da334");

private:
    int m_0[4];
};

class CNetworkOperator {
    int m_0[5];
};

class CNameVersion {
    int m_0[2];
};

class CSupplementaryService {
    int m_0[40];
};

class CUssdMessage {
    int m_0[9];
};

class CRingtoneProperties {
public:
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_084d9c90");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_084da3a8");

private:
    int m_0[8];
};

class CHBPairList {
public:
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_0806c720");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_0806c67c");

private:
    int m_0[4];
};

class CHBString {
    int m_0;
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue0 &value) __asm__("FUN_084d959e");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue0 &value) __asm__("FUN_084d9580");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNetworkOperator &value) __asm__("FUN_08f7c220");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNetworkOperator &value) __asm__("FUN_08f7c274");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue40 &value) __asm__("FUN_084d968e");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue40 &value) __asm__("FUN_084d9670");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CNameVersion &value) __asm__("FUN_08f7c2c8");
CHBMessageStream &operator>>(CHBMessageStream &stream, CNameVersion &value) __asm__("FUN_08f7c2f8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue52 &value) __asm__("FUN_084d95da");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue52 &value) __asm__("FUN_084d95bc");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CSupplementaryService &value) __asm__("FUN_08f7ca5c");
CHBMessageStream &operator>>(CHBMessageStream &stream, CSupplementaryService &value) __asm__("FUN_08f7ce98");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue216 &value) __asm__("FUN_084d9706");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue216 &value) __asm__("FUN_084d96e8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CUssdMessage &value) __asm__("FUN_08f7c328");
CHBMessageStream &operator>>(CHBMessageStream &stream, CUssdMessage &value) __asm__("FUN_08f7c390");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue256 &value) __asm__("FUN_0805edb2");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue256 &value) __asm__("FUN_0805ed94");
CHBMessageStream &operator<<(CHBMessageStream &stream, const int &value) __asm__("FUN_0806232e");
CHBMessageStream &operator>>(CHBMessageStream &stream, int &value) __asm__("FUN_08062310");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue264 &value) __asm__("FUN_084d98e6");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue264 &value) __asm__("FUN_084d98c8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue268 &value) __asm__("FUN_084d9922");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue268 &value) __asm__("FUN_084d9904");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue272 &value) __asm__("FUN_084d995e");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue272 &value) __asm__("FUN_084d9940");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue276 &value) __asm__("FUN_084d99d6");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue276 &value) __asm__("FUN_084d99b8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue280 &value) __asm__("FUN_084d96ca");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue280 &value) __asm__("FUN_084d96ac");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue284 &value) __asm__("FUN_0805e9f6");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue284 &value) __asm__("FUN_0805e9d8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue288 &value) __asm__("FUN_084d9652");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue288 &value) __asm__("FUN_084d9634");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue292 &value) __asm__("FUN_084d999a");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue292 &value) __asm__("FUN_084d997c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue384 &value) __asm__("FUN_084d97ba");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue384 &value) __asm__("FUN_084d979c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue388 &value) __asm__("FUN_084d977e");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue388 &value) __asm__("FUN_084d9760");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue392 &value) __asm__("FUN_084d97f6");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue392 &value) __asm__("FUN_084d97d8");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue396 &value) __asm__("FUN_084d9832");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue396 &value) __asm__("FUN_084d9814");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue400 &value) __asm__("FUN_084d986e");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue400 &value) __asm__("FUN_084d9850");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBMessageStream &operator>>(CHBMessageStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue420 &value) __asm__("FUN_084d98aa");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue420 &value) __asm__("FUN_084d988c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const PhoneValue424 &value) __asm__("FUN_084d9742");
CHBMessageStream &operator>>(CHBMessageStream &stream, PhoneValue424 &value) __asm__("FUN_084d9724");

struct CSGTelephonyDevicePhonePayload {
    PhoneValue0 m_value56;
    CCallList m_calls;
    CNetworkOperator m_networkOperator;
    PhoneValue40 m_value96;
    CNameVersion m_driverInfo;
    PhoneValue52 m_value108;
    CSupplementaryService m_supplementaryService;
    PhoneValue216 m_value272;
    CUssdMessage m_ussdMessage;
    PhoneValue256 m_value312;
    int m_value316;
    PhoneValue264 m_value320;
    PhoneValue268 m_value324;
    PhoneValue272 m_value328;
    PhoneValue276 m_value332;
    PhoneValue280 m_value336;
    PhoneValue284 m_value340;
    PhoneValue288 m_value344;
    PhoneValue292 m_value348;
    int m_value352;
    CRingtoneProperties m_value356;
    int m_value388;
    int m_value392;
    CNameVersion m_value396;
    int m_value404;
    int m_value408;
    int m_value412;
    int m_value416;
    int m_value420;
    CHBPairList m_value424;
    PhoneValue384 m_value440;
    PhoneValue388 m_value444;
    PhoneValue392 m_value448;
    PhoneValue396 m_value452;
    PhoneValue400 m_value456;
    CHBString m_text460;
    int m_value464;
    int m_value468;
    CHBString m_text472;
    PhoneValue420 m_value476;
    PhoneValue424 m_value480;
    CHBString m_text484;
    int m_value488;
    int m_value492;
    CHBString m_text496;
    CHBString m_text500;
    int m_value504;
};

CHBMessageStream &writePayload(CHBMessageStream &stream, const CSGTelephonyDevicePhonePayload &payload)
    __asm__("FUN_084d9cf8");
CHBMessageStream &writePayload(CHBMessageStream &stream, const CSGTelephonyDevicePhonePayload &payload)
{
    stream << payload.m_value56;
    payload.m_calls.write(stream);
    stream << payload.m_networkOperator;
    stream << payload.m_value96;
    stream << payload.m_driverInfo;
    stream << payload.m_value108;
    stream << payload.m_supplementaryService;
    stream << payload.m_value272;
    stream << payload.m_ussdMessage;
    stream << payload.m_value312;
    stream << payload.m_value316;
    stream << payload.m_value320;
    stream << payload.m_value324;
    stream << payload.m_value328;
    stream << payload.m_value332;
    stream << payload.m_value336;
    stream << payload.m_value340;
    stream << payload.m_value344;
    stream << payload.m_value348;
    stream << payload.m_value352;
    payload.m_value356.write(stream);
    stream << payload.m_value388;
    stream << payload.m_value392;
    stream << payload.m_value396;
    stream << payload.m_value404;
    stream << payload.m_value408;
    stream << payload.m_value412;
    stream << payload.m_value416;
    stream << payload.m_value420;
    payload.m_value424.write(stream);
    stream << payload.m_value440;
    stream << payload.m_value444;
    stream << payload.m_value448;
    stream << payload.m_value452;
    stream << payload.m_value456;
    stream << payload.m_text460;
    stream << payload.m_value464;
    stream << payload.m_value468;
    stream << payload.m_text472;
    stream << payload.m_value476;
    stream << payload.m_value480;
    stream << payload.m_text484;
    stream << payload.m_value488;
    stream << payload.m_value492;
    stream << payload.m_text496;
    stream << payload.m_text500;
    stream << payload.m_value504;
    return stream;
}

CHBMessageStream &readPayload(CHBMessageStream &stream, CSGTelephonyDevicePhonePayload &payload)
    __asm__("FUN_084da41c");
CHBMessageStream &readPayload(CHBMessageStream &stream, CSGTelephonyDevicePhonePayload &payload)
{
    stream >> payload.m_value56;
    payload.m_calls.read(stream);
    stream >> payload.m_networkOperator;
    stream >> payload.m_value96;
    stream >> payload.m_driverInfo;
    stream >> payload.m_value108;
    stream >> payload.m_supplementaryService;
    stream >> payload.m_value272;
    stream >> payload.m_ussdMessage;
    stream >> payload.m_value312;
    stream >> payload.m_value316;
    stream >> payload.m_value320;
    stream >> payload.m_value324;
    stream >> payload.m_value328;
    stream >> payload.m_value332;
    stream >> payload.m_value336;
    stream >> payload.m_value340;
    stream >> payload.m_value344;
    stream >> payload.m_value348;
    stream >> payload.m_value352;
    payload.m_value356.read(stream);
    stream >> payload.m_value388;
    stream >> payload.m_value392;
    stream >> payload.m_value396;
    stream >> payload.m_value404;
    stream >> payload.m_value408;
    stream >> payload.m_value412;
    stream >> payload.m_value416;
    stream >> payload.m_value420;
    payload.m_value424.read(stream);
    stream >> payload.m_value440;
    stream >> payload.m_value444;
    stream >> payload.m_value448;
    stream >> payload.m_value452;
    stream >> payload.m_value456;
    stream >> payload.m_text460;
    stream >> payload.m_value464;
    stream >> payload.m_value468;
    stream >> payload.m_text472;
    stream >> payload.m_value476;
    stream >> payload.m_value480;
    stream >> payload.m_text484;
    stream >> payload.m_value488;
    stream >> payload.m_value492;
    stream >> payload.m_text496;
    stream >> payload.m_text500;
    stream >> payload.m_value504;
    return stream;
}
