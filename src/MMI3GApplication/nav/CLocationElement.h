#ifndef CLOCATIONELEMENT_H
#define CLOCATIONELEMENT_H

#pragma interface

#include "CHBString.h"

enum ELocationElementType {
    SELCRITDES_RESERVED = 0x0,
    SELCRITDES_COUNTRY = 0x1,
    SELCRITDES_TOWN = 0x2,
    SELCRITDES_STREET = 0x3,
    SELCRITDES_JUNCTION = 0x4,
    SELCRITDES_HOUSENUMBER = 0x5,
    SELCRITDES_ZIP_CODE = 0x6,
    SELCRITDES_BUILDING = 0x7,
    SELCRITDES_TELEPHONENUMBER = 0x8,
    SELCRITDES_TOWNCENTER = 0x10,
    SELCRITDES_MOTORWAYEXIT = 0x11,
    SELCRITDES_MOTORWAYSERVICE = 0x12,
    SELCRITDES_MOTORWAYBRANCH = 0x13,
    SELCRITDES_BORDERCROSSING = 0x14,
    SELCRITDES_AIRPORT = 0x15,
    SELCRITDES_HOTEL_MOTEL = 0x16,
    SELCRITDES_RESTAURANT = 0x17,
    SELCRITDES_HOSPITAL = 0x18,
    SELCRITDES_THEATER = 0x19,
    SELCRITDES_EXHIBITION = 0x1a,
    SELCRITDES_SPORTAREA = 0x1b,
    SELCRITDES_POLICESTATION = 0x1c,
    SELCRITDES_POSTOFFICE = 0x1d,
    SELCRITDES_FERRYTERMINAL = 0x1e,
    SELCRITDES_RAILWAYSTATION = 0x1f,
    SELCRITDES_SHOPPINGCENTER = 0x20,
    SELCRITDES_PARKING = 0x21,
    SELCRITDES_LANDMARK = 0x22,
    SELCRITDES_SCENICVIEW = 0x23,
    SELCRITDES_PUBLIC_BUILDING = 0x24,
    SELCRITDES_PARK_ETC = 0x25,
    SELCRITDES_CAR_STATION = 0x26,
    SELCRITDES_GAS_STATION = 0x27,
    SELCRITDES_GARAGE = 0x28,
    SELCRITDES_CHURCH_ETC = 0x29,
    SELCRITDES_ALFA_ROMEO = 0x40,
    SELCRITDES_AUDI = 0x41,
    SELCRITDES_BENTLEY = 0x42,
    SELCRITDES_BMW = 0x43,
    SELCRITDES_BUICK = 0x44,
    SELCRITDES_CHEVROLET = 0x45,
    SELCRITDES_CHRYSLER = 0x46,
    SELCRITDES_CITROEN = 0x47,
    SELCRITDES_DAEWOO = 0x48,
    SELCRITDES_FIAT = 0x49,
    SELCRITDES_FORD = 0x4a,
    SELCRITDES_HONDA = 0x4b,
    SELCRITDES_HYUNDAI = 0x4c,
    SELCRITDES_JAGUAR = 0x4d,
    SELCRITDES_LAMBORGHINI = 0x4e,
    SELCRITDES_LANCIA = 0x4f,
    SELCRITDES_LEXUS = 0x50,
    SELCRITDES_MAZDA = 0x51,
    SELCRITDES_MCC = 0x52,
    SELCRITDES_MERCEDES_BENZ = 0x53,
    SELCRITDES_MITSUBISHI = 0x54,
    SELCRITDES_NISSAN = 0x55,
    SELCRITDES_OPEL = 0x56,
    SELCRITDES_PEUGEOT = 0x57,
    SELCRITDES_PORSCHE = 0x58,
    SELCRITDES_ROLLS_ROYCE = 0x59,
    SELCRITDES_RENAULT = 0x5a,
    SELCRITDES_ROVER = 0x5b,
    SELCRITDES_SAAB = 0x5c,
    SELCRITDES_SEAT = 0x5d,
    SELCRITDES_SKODA = 0x5e,
    SELCRITDES_TOYOTA = 0x5f,
    SELCRITDES_VOLKSWAGEN = 0x60,
    SELCRITDES_VOLVO = 0x61,
    SELCRITDES_INTERNAL_DATA = 0x79,
    SELCRITDES_ROAD_DISTANCE = 0x7a,
    SELCRITDES_AIR_DISTANCE = 0x7b,
    SELCRITDES_GEOGRAPHICAL_POSITION = 0x7c,
    SELCRITDES_REFINEBYADDITONALCRITERIA = 0x7d,
    SELCRITDES_REFINEBYINCLUSION = 0x7e,
    SELCRITDES_REFINEBYASSOCIATION = 0x7f,
    SELCRITDES_IntermediateDestination = 0xc0,
    SELCRITDES_FinalDestination = 0xc1,
    SELCRITDES_LandCover = 0xc3,
    SELCRITDES_LandUse = 0xc4,
    SELCRITDES_Water = 0xc5,
    SELCRITDES_Route = 0xc6,
    SELCRITDES_SpecialContent = 0xc7,
    SELCRITDES_NAVDESTINATION = 0x100,
    SELCRITDES_FAXNUMBER = 0x101,
    SELCRITDES_BRANDNAME = 0x102,
    SELCRITDES_DIRECTION = 0x103,
    SELCRITDES_SoftDestination = 0x104,
    SELCRITDES_TripDestination = 0x105,
    SELCRITDES_CountryIso3166Alpha3 = 0x106,
    SELCRITDES_CountryAbbreviation = 0x107,
    SELCRITDES_NavHardWayPoint = 0x108,
    SELCRITDES_NavSoftWayPoint = 0x109,
    SELCRITDES_BaselineReferencePosition = 0x10a,
    SELCRITDES_AddDetailInformation = 0x10b,
    SELCRITDES_SoftDestinationNotActive = 0x10c,
    SELCRITDES_SoftDestinationAccepted = 0x10d,
    SELCRITDES_SoftDestinationRejected = 0x10e,
    SELCRITDES_CountrySet = 0x10f,
    SELCRITDES_PreDefinedRoute = 0x110,
    SELCRITDES_CountryIdInternal = 0x111,
    SELCRITDES_MotorwayExitNumber = 0x112,
    SELCRITDES_DirectionDescription = 0x113,
    SELCRITDES_DrivingSide = 0x114,
    SELCRITDES_MotorwayExitSide = 0x115,
    SELCRITDES_SignPostDescription = 0x116,
    SELCRITDES_CountryIso3166Alpha2 = 0x117,
    SELCRITDES_PhoneticsData = 0x118,
    SELCRITDES_SegmentId = 0x119,
    SELCRITDES_IconId = 0x11a,
    SELCRITDES_ObjectIdInternal = 0x11b,
    SELCRITDES_TimeZoneInfo = 0x17e,
    SELCRITDES_GeographicalReferencePosition = 0x17f,
    SELCRITDES_EllipticalArea = 0x180,
    SELCRITDES_RectangularArea = 0x181,
    SELCRITDES_SpellList = 0x200,
    SELCRITDES_MatchExp = 0x201,
    SELCRITDES_XPOI_CATEGORY = 0x202,
    SELCRITDES_RegularExpression = 0x203,
    SELCRITDES_MetaData = 0x204,
    SELCRITDES_TownSynonym = 0x205,
    SELCRITDES_MMI_INTERNAL_DATA = 0x300,
    SELCRITDES_MMI_INTERNAL_DATA_PLUS_1 = 0x301,
    SELCRITDES_MMI_INTERNAL_DATA_PLUS_2 = 0x302,
    SELCRITDES_POSTALCODE = 0x3ff,
    SELCRITDES_POIIndex = 0x4ff,
    SELCRITDES_POINTOFINTEREST = 0x500,
    SELCRITDES_XAC_POI = 0x501,
    SELCRITDES_XAC_POI_MOTORWAY_ACCESS = 0x502,
    SELCRITDES_XAC_POI_MOTORWAY_CROSS = 0x503,
    SELCRITDES_XAC_POI_RENT_A_CAR_PARKING = 0x504,
    SELCRITDES_XAC_POI_MOTORING_ORGANISATION_OFFICE = 0x505,
    SELCRITDES_XAC_POI_RENT_A_CAR_FACILITY = 0x506,
    SELCRITDES_XAC_POI_VEHICLE_REPAIR_FACILITY = 0x507,
    SELCRITDES_XAC_POI_RAILWAY_STATION = 0x508,
    SELCRITDES_XAC_POI_BANK = 0x509,
    SELCRITDES_XAC_POI_LIBRARY = 0x50a,
    SELCRITDES_XAC_POST_OFFICE = 0x50b,
    SELCRITDES_XAC_BUS_STATION = 0x50c,
    SELCRITDES_XAC_POI_CASINO = 0x50d,
    SELCRITDES_XAC_POI_HISTORICAL_MONUMENT = 0x50e,
    SELCRITDES_XAC_POI_AIRLINE_ACCESS = 0x50f,
    SELCRITDES_XAC_POI_SHOPPING_CENTRE = 0x510,
    SELCRITDES_XAC_POI_ICE_SKATING_RINK = 0x511,
    SELCRITDES__XAC_POI_FERRY_TERMINAL = 0x512,
    SELCRITDES_XAC_POI_AIRPORT = 0x513,
    SELCRITDES_XAC_POI_RECREATION = 0x514,
    SELCRITDES_XAC_POI_GOVERNMENT_OFFICE = 0x515,
    SELCRITDES_XAC_POI_RECREATION_FACILITY = 0x516,
    SELCRITDES_XAC_POI_ATM = 0x517,
    SELCRITDES_XAC_COMMUNITY_CENTRE = 0x518,
    SELCRITDES_XAC_COURT_HOUSE = 0x519,
    SELCRITDES_XAC_BUSINESS_FACILITY = 0x51a,
    SELCRITDES_XAC_POI_STADIUM = 0x51b,
    SELCRITDES_XAC_GOLF_COURSE = 0x51c,
    SELCRITDES_XAC_MOUNTAIN_PASS = 0x51d,
    SELCRITDES_XAC_HOTEL_OR_MOTEL = 0x51e,
    SELCRITDES_XAC_POI_CINEMA = 0x51f,
    SELCRITDES_XAC_POI_HOSPITAL_POLYCLINIC = 0x520,
    SELCRITDES_XAC_POI_GROCERY_STORE = 0x521,
    SELCRITDES_XAC_POI_CONFERENCE_CENTRE = 0x522,
    SELCRITDES_XAC_POI_MUSEUM = 0x523,
    SELCRITDES_XAC_POI_CULTURAL_CENTRE = 0x524,
    SELCRITDES_XAC_POI_NATURAL_RESERVE = 0x525,
    SELCRITDES_XAC_POI_SPORT_AIRPORT = 0x526,
    SELCRITDES_XAC_POI_AND_RIDE = 0x527,
    SELCRITDES_XAC_POI_PARKING_GARAGE = 0x528,
    SELCRITDES_XAC_POI_PARKING_AREAS = 0x529,
    SELCRITDES_XAC_POI_RAIL_STATION = 0x52a,
    SELCRITDES_XAC_POI_NAMED_PLACE = 0x52b,
    SELCRITDES_XAC_POI_PHARMACY = 0x52c,
    SELCRITDES_XAC_POI_REST_AREA = 0x52d,
    SELCRITDES_XAC_POI_POLICE_STATION = 0x52e,
    SELCRITDES_XAC_POI_RESTAURANT = 0x52f,
    SELCRITDES_XAC_POI_SCHOOL = 0x530,
    SELCRITDES_XAC_POI_CONDOMINIUM = 0x531,
    SELCRITDES_XAC_POI_INDUSTRIAL_PARK = 0x532,
    SELCRITDES_XAC_POI_SKI_RESORT = 0x533,
    SELCRITDES_XAC_POI_WINERY = 0x534,
    SELCRITDES_XAC_POI_BOWLING_CENTRE = 0x535,
    SELCRITDES_XAC_POI_SPORTS_COMPLEX = 0x536,
    SELCRITDES_XAC_POI_SPORTS_CENTRE = 0x537,
    SELCRITDES_XAC_POI_CITY_HALL = 0x538,
    SELCRITDES_XAC_POI_PETROL_GASOLINE_STATION = 0x539,
    SELCRITDES_XAC_POI_THEATRE = 0x53a,
    SELCRITDES_XAC_POI_TOURIST_INFORMATION = 0x53b,
    SELCRITDES_XAC_POI_TOURIST_ATTRACTION = 0x53c,
    SELCRITDES_XAC_POI_UNIVERSITY_OR_COLLEGE = 0x53d,
    SELCRITDES_XAC_POI_ENTERTAINMENT = 0x53e,
    SELCRITDES_XAC_POI_AMUSEMENT_PARK = 0x53f,
    SELCRITDES_XAC_POI_MARINA = 0x540,
    SELCRITDES_XAC_POI_FIRE_STATION = 0x541,
    SELCRITDES_XAC_POI_EVENTS_PARKING = 0x542,
    SELCRITDES_XAC_POI_EVENTS_LOCATION = 0x543,
    SELCRITDES_XAC_POI_TOLL_BOOTH = 0x544,
    SELCRITDES_XAC_POI_NIGHTLIFE = 0x545,
    SELCRITDES_XAC_POI_MB_PKW = 0x546,
    SELCRITDES_XAC_POI_MB_LKW = 0x547,
    SELCRITDES_XAC_POI_AUTOMOBILE_DEALERSHP = 0x548,
    SELCRITDES_XAC_POI_FRONTIER_CROSSING = 0x549,
    SELCRITDES_XAC_POI_M_WAY_SERVICES = 0x54a,
    SELCRITDES_XAC_PARKING_FACILITY = 0x54b,
    SELCRITDES_XAC_HIGHWAY_ACCESS = 0x54c,
    SELCRITDES_XAC_POI_BECKER = 0x54d,
    SELCRITDES_XAC_POI_HYUNDAI = 0x54e,
    SELCRITDES_XAC_POI_ROVER = 0x54f,
    SELCRITDES_XAC_POI_PORSCHE = 0x550,
    SELCRITDES_XAC_POI_CHRYSLER = 0x551,
    SELCRITDES_XAC_POI_FORD = 0x552,
    SELCRITDES_XAC_POI_BMW = 0x553,
    SELCRITDES_XAC_POI_RENAULT = 0x554,
    SELCRITDES_XAC_POI_AUDI = 0x555,
    SELCRITDES_XAC_POI_VW = 0x556,
    SELCRITDES_XAC_POI_FERRARI = 0x557,
    SELCRITDES_XAC_AUDI_ZENTRUM = 0x558,
    SELCRITDES_XAC_POI_CAMPING = 0x559,
    SELCRITDES_XAC_POI_MOTORCYCLE_DEALERSHIP = 0x55a,
    SELCRITDES_XAC_POI_DOCTOR = 0x55b,
    SELCRITDES_XAC_POI_SCENIC_VIEW = 0x55c,
    SELCRITDES_XAC_POI_MOUNTAIN_PEAK = 0x55d,
    SELCRITDES_XAC_POI_EMBASSY = 0x55e,
    SELCRITDES_XAC_POI_SHOP = 0x55f,
    SELCRITDES_XAC_POI_DRIVE_THROUGH_BOTTLE_SHOP = 0x560,
    SELCRITDES_XAC_POI_PLACE_OF_WORSHIP = 0x561,
    SELCRITDES_XAC_POI_CONCERT_HALL = 0x562,
    SELCRITDES_XAC_POI_CONVENTION_CENTRE = 0x563,
    SELCRITDES_XAC_POI_MUSIC_CENTRE = 0x564,
    SELCRITDES_XAC_POI_OPERA = 0x565,
    SELCRITDES_XAC_POI_RESTAURANT_AREA = 0x566,
    SELCRITDES_XAC_POI_SWIMMING_POOL = 0x567,
    SELCRITDES_XAC_POI_BEACH = 0x568,
    SELCRITDES_XAC_POI_TENNIS_COURT = 0x569,
    SELCRITDES_XAC_POI_VETERINARIAN = 0x56a,
    SELCRITDES_XAC_POI_WATER_SPORT = 0x56b,
    SELCRITDES_XAC_POI_DENTISTS = 0x56c,
    SELCRITDES_XAC_POI_ZOO = 0x56d,
    SELCRITDES_XAC_POI_MINI = 0x56e,
    SELCRITDES_XAC_POI_LAND_ROVER = 0x579,
    SELCRITDES_XAC_POI_MASERATI = 0x57a,
    SELCRITDES_XAC_POI_SMART = 0x581,
    SELCRITDES_XAC_POI_KIA = 0x585,
    SELCRITDES_XAC_POI_SUZUKI = 0x587,
    SELCRITDES_XAC_POI_DAIHATSU = 0x588,
    SELCRITDES_XAC_POI_LADA = 0x589,
    SELCRITDES_XAC_POI_LOTUS = 0x58a,
    SELCRITDES_XAC_POI_SSANG_YONG = 0x58b,
    SELCRITDES_XAC_POI_SUBARU = 0x58c,
    SELCRITDES_XAC_POI_MEGA = 0x58d,
    SELCRITDES_XAC_POI_PROTON = 0x58e,
    SELCRITDES_XAC_POI_AIXAM = 0x58f,
    SELCRITDES_XAC_POI_ASTON_MARTIN = 0x590,
    SELCRITDES_XAC_POI_CADILLAC = 0x592,
    SELCRITDES_XAC_POI_FORD_USA = 0x594,
    SELCRITDES_XAC_POI_JEEP = 0x595,
    SELCRITDES_XAC_POI_LINCOLN = 0x596,
    SELCRITDES_XAC_POI_MERCURY = 0x597,
    SELCRITDES_XAC_POI_MG = 0x598,
    SELCRITDES_XAC_POI_TATA = 0x599,
    SELCRITDES_XAC_POI_PONTIAC = 0x59b,
    SELCRITDES_XAC_SPEED_CAMERA = 0x59c,
    SELCRITDES_XAC_POI_DRY_CLEANER = 0x59d,
    SELCRITDES_XAC_POI_CAR_FERRY_TERMINAL = 0x59e,
    SELCRITDES_XAC_POI_CAR_TRAIN_TERMINAL = 0x59f,
    SELCRITDES_XAC_POI_HAMLET = 0x5a0,
    SELCRITDES_XAC_POI_MAYBACH = 0x5a1,
    SELCRITDES_XAC_POI_DEPARTMENT_STORE = 0x5a2,
    SELCRITDES_XAC_POI_ROADSIDE_DINER = 0x5a3,
    SELCRITDES_XAC_POI_TRAVEL_AGENCY = 0x5a4,
    SELCRITDES_XAC_POI_PRISON = 0x5a5,
    SELCRITDES_XAC_POI_WALKING_AREA = 0x5a6,
    SELCRITDES_XAC_POI_CAR_RACE_TRACK = 0x5a7,
    SELCRITDES_XAC_POI_BOOKSTORE = 0x5a8,
    SELCRITDES_XAC_POI_COFFEE_SHOP = 0x5a9,
    SELCRITDES_XAC_POI_AUTO_DEALERSHIP_USED_CARS = 0x5aa,
    SELCRITDES_XAC_POI_COUNTY_COUNCIL = 0x5ab,
    SELCRITDES_XAC_POI_GUEST_HOUSE = 0x5ac,
    SELCRITDES_XAC_POI_PREMIUM = 0x5ad,
    SELCRITDES_XAC_POI_BAR_OR_PUB = 0x5ae,
    SELCRITDES_XAC_POI_MEDICAL_SERVICE = 0x5af,
    SELCRITDES_XAC_XacPoiLastItem = 0xfff,
    SELCRITDES_IndexType = 0x1000,
    SELCRITDES_IndexValue = 0x1001,
    SELCRITDES_SharedSelectionCriterionOffset = 0x4000,
    SELCRITDES_RestaurantFirst = 0x4001,
    SELCRITDES_RestaurantCalifornianFood = 0x4002,
    SELCRITDES_RestaurantChineseFood = 0x4003,
    SELCRITDES_RestaurantContinentalFood = 0x4004,
    SELCRITDES_RestaurantFrenchFood = 0x4005,
    SELCRITDES_RestaurantGermanFood = 0x4006,
    SELCRITDES_RestaurantGreekFood = 0x4007,
    SELCRITDES_RestaurantIndianFood = 0x4008,
    SELCRITDES_RestaurantItalianFood = 0x4009,
    SELCRITDES_RestaurantJapaneseFood = 0x400a,
    SELCRITDES_RestaurantMexicanFood = 0x400b,
    SELCRITDES_RestaurantOtherFood = 0x400c,
    SELCRITDES_RestaurantSeaFood = 0x400d,
    SELCRITDES_RestaurantThaiFood = 0x400e,
    SELCRITDES_RestaurantVegetarianFood = 0x400f,
    SELCRITDES_RestaurantVietnameseFood = 0x4010,
    SELCRITDES_RestaurantUnknownFood = 0x4011,
    SELCRITDES_RestaurantAustrianFood = 0x4012,
    SELCRITDES_RestaurantBarbecueSouthern = 0x4013,
    SELCRITDES_RestaurantBelgianFood = 0x4014,
    SELCRITDES_RestaurantBistro = 0x4015,
    SELCRITDES_RestaurantBrewpub = 0x4016,
    SELCRITDES_RestaurantBritishIslesFood = 0x4017,
    SELCRITDES_RestaurantCajunCaribbeanFood = 0x4018,
    SELCRITDES_RestaurantDutchFood = 0x4019,
    SELCRITDES_RestaurantEastEuropeanFood = 0x401a,
    SELCRITDES_RestaurantFastFood = 0x401b,
    SELCRITDES_RestaurantGrill = 0x401c,
    SELCRITDES_RestaurantHawaiianPolynesianFood = 0x401d,
    SELCRITDES_RestaurantHungarianFood = 0x401e,
    SELCRITDES_RestaurantIndonesianMalaysianFood = 0x401f,
    SELCRITDES_RestaurantJewishKosherFood = 0x4020,
    SELCRITDES_RestaurantKoreanFood = 0x4021,
    SELCRITDES_RestaurantLatinAmericanFood = 0x4022,
    SELCRITDES_RestaurantMalteseFood = 0x4023,
    SELCRITDES_RestaurantMiddleEasternFood = 0x4024,
    SELCRITDES_RestaurantFilipinoFood = 0x4025,
    SELCRITDES_RestaurantPolishFood = 0x4026,
    SELCRITDES_RestaurantPortugueseFood = 0x4027,
    SELCRITDES_RestaurantRussianFood = 0x4028,
    SELCRITDES_RestaurantSandwich = 0x4029,
    SELCRITDES_RestaurantScandinavianFood = 0x402a,
    SELCRITDES_RestaurantSouthAmericanFood = 0x402b,
    SELCRITDES_RestaurantSoutheastAsianFood = 0x402c,
    SELCRITDES_RestaurantSouthwesternFood = 0x402d,
    SELCRITDES_RestaurantSurinameseFood = 0x402e,
    SELCRITDES_RestaurantSpanishFood = 0x402f,
    SELCRITDES_RestaurantSteakHouse = 0x4030,
    SELCRITDES_RestaurantSwissFood = 0x4031,
    SELCRITDES_RestaurantTurkishFood = 0x4032,
    SELCRITDES_RestaurantAfricanFood = 0x4033,
    SELCRITDES_RestaurantCanadianFood = 0x4034,
    SELCRITDES_RestaurantInternationalFood = 0x4035,
    SELCRITDES_RestaurantBohemianFood = 0x4036,
    SELCRITDES_RestaurantBalkanFood = 0x4037,
    SELCRITDES_POIIndexOffset = 0x4100,
    SELCRITDES_POIIndexName = 0x4101,
    SELCRITDES_POIIndexType = 0x4102,
    SELCRITDES_POIIndexSubType = 0x4103,
    SELCRITDES_POIIndexCountry = 0x4104,
    SELCRITDES_POIIndexCityName = 0x4105,
    SELCRITDES_POIIndexHouseNumber = 0x4106,
    SELCRITDES_POIIndexStreet = 0x4107,
    SELCRITDES_POIIndexPostalArea = 0x4108,
    SELCRITDES_POIIndexPhoneNumber = 0x4109,
    SELCRITDES_POIIndexFaxNumber = 0x410a,
    SELCRITDES_POIIndexBrand = 0x410b,
    SELCRITDES_POIIndexToCountry = 0x410c,
    SELCRITDES_POIIndexFoodType = 0x410d,
    SELCRITDES_POIIndexParkingType = 0x410e,
    SELCRITDES_POIIndexSpecial = 0x410f,
    SELCRITDES_POIIndexGeoPos = 0x4110,
    SELCRITDES_POIIndexToCountryID = 0x4111,
    SELCRITDES_POIIndexOriginalName = 0x4112,
    SELCRITDES_ToCountryOffset = 0x4300,
    SELCRITDES_SharedSelectionCriterionLast = 0x4fff,
    SELCRITDES_MAX = 0xffff
};

class CNaviPosition {
public:
    CNaviPosition();
    CNaviPosition(const int &longitude, const int &latitude);
    CNaviPosition(const CNaviPosition &other);
    ~CNaviPosition();
    CNaviPosition &operator=(const CNaviPosition &other) __asm__("FUN_08340678");
    int operator==(const CNaviPosition &other) const __asm__("FUN_08340448");
    int getLongitude() const __asm__("FUN_080c0766");
    int getLatitude() const __asm__("FUN_080c0776");
    CHBString toString() const __asm__("FUN_08340560");
    void split(int angle, int &degree, int &minute, int &second, int &fraction) const __asm__("FUN_083404b4");
    void splitLongitude(int angle, int &degree, int &minute, int &second, int &fraction, int &direction) const __asm__("FUN_083406f4");
    void splitLatitude(int angle, int &degree, int &minute, int &second, int &fraction, int &direction) const __asm__("FUN_083407bc");

private:
    int m_longitude;
    int m_latitude;
};

class CLocationElement {
public:
    CLocationElement();
    ~CLocationElement();
    CLocationElement &operator=(const CLocationElement &other) __asm__("FUN_08340a24");
    int operator==(const CLocationElement &other) const __asm__("FUN_0834094c");
    unsigned getType() const __asm__("FUN_0811e4a8");
    int getFormat() const __asm__("FUN_0811e4b8");
    CHBString getText() const __asm__("FUN_0811e4c8");
    CNaviPosition getPosition() const __asm__("FUN_0811e4ec");
    void setText(const CHBString &text) __asm__("FUN_0813ecc4");

private:
    unsigned m_type;
    int m_format;
    CHBString m_text;
    CNaviPosition m_position;
};

const char *locationElementTypeName(unsigned type) __asm__("FUN_083417f8");
const char *locationElementTypeText(int type) __asm__("FUN_08342ef0");
CHBString locationElementShortName(int type) __asm__("FUN_08342f04");

class CLocationElementList {
public:
    const CLocationElement &operator[](int index) const __asm__("FUN_083431a8");
    CLocationElement &operator[](int index) __asm__("FUN_0811e798");
    void remove(int first, int last) __asm__("FUN_08344530");
    const CLocationElement &at(int index) const __asm__("FUN_083431a8");
    CLocationElement &at(int index) __asm__("FUN_0811e798");
    int count() const { return m_count; }
    int operator==(const CLocationElementList &other) const __asm__("FUN_08344810");

protected:
    int m_count;
    int m_capacity;
    CLocationElement *m_elements;
    CLocationElement m_default;
};

struct SLocationEntry {
    int m_type;
    const char *m_text;
    int m_longitude;
    int m_latitude;
};

class CLocationDescriptor : public CLocationElementList {
public:
    CLocationDescriptor();
    CLocationDescriptor(const CLocationDescriptor &other);
    ~CLocationDescriptor();
    CLocationDescriptor &operator=(const CLocationDescriptor &other) __asm__("FUN_0834498c");
    int operator==(const CLocationDescriptor &other) const __asm__("FUN_0834483c");
    const CLocationElement &operator[](int index) const __asm__("FUN_08343598");
    CLocationElement &operator[](int index) __asm__("FUN_08343ba4");
    int getCount() const __asm__("FUN_083417e8");
    const CLocationElementList &elements() const __asm__("FUN_083417c8");
    int isEmpty() const __asm__("FUN_0811e510");
    void reset() __asm__("FUN_083417a8");
    void clear() __asm__("FUN_08343ec4");
    void append(const CLocationElement &element) __asm__("FUN_083440fc");
    void appendPosition(int type, const CNaviPosition &position) __asm__("FUN_083441a0");
    void appendText(int type, const CHBString &text) __asm__("FUN_08344208");
    void insertPosition(int index, int type, const CNaviPosition &position) __asm__("FUN_08344408");
    void removeAt(int index) __asm__("FUN_083445a8");
    int find(int type) const __asm__("FUN_083434e8");
    int contains(int type) const __asm__("FUN_08343500");
    int has(int type) const __asm__("FUN_0834351c");

    CHBString toString() const __asm__("FUN_083431e0");
    int findFrom(int index, int type) const __asm__("FUN_0834348c");
    int findLast(int type) const __asm__("FUN_08343530");
    CHBString &getDisplayText(CHBString &text) const __asm__("FUN_083435ac");
    CHBString &getAssociatedText(int type, CHBString &text) const __asm__("FUN_083436bc");
    bool hasAssociatedText(int type) const __asm__("FUN_08343748");
    int getCountrySetAbbreviation(CHBString &text) const __asm__("FUN_083437a0");
    int getCountryAbbreviation(CHBString &text) const __asm__("FUN_08343838");
    int getElement(int type, CLocationElement &element) const __asm__("FUN_083438d0");
    int getPosition(int type, CNaviPosition &position) const __asm__("FUN_0834393c");
    CHBString &getText(int type, CHBString &text) const __asm__("FUN_083439b8");
    int readText(int type, CHBString &text) const __asm__("FUN_08343a40");
    CLocationDescriptor withoutPercent() const __asm__("FUN_08343bb8");
    void setText(int type, const CHBString &text) __asm__("FUN_08343cbc");
    int extract(int type, CLocationDescriptor &target) __asm__("FUN_08344110");
    void assign(const SLocationEntry *entries) __asm__("FUN_0834433c");
    void truncateAt(int type) __asm__("FUN_083445d0");
    void removeWithAssociation(int type) __asm__("FUN_083446a8");
    void removeFirst(int type) __asm__("FUN_08344734");
    int isSameTown(const CLocationDescriptor &other) const __asm__("FUN_08344870");
};

class CHBStringList;

class CNaviLocation {
public:
    CNaviLocation(const CLocationDescriptor &descriptor);
    int operator==(const CNaviLocation &other) const __asm__("FUN_08344e74");
    int hasDisplayText() const __asm__("FUN_08344b08");
    CHBString getDisplayText() const __asm__("FUN_08344b70");
    int isFromMemory() const __asm__("FUN_08344bb4");
    int getPosition(CNaviPosition &position) const __asm__("FUN_08344c68");
    CHBString toString() const __asm__("FUN_08344cbc");
    void setOnRoute(const CLocationDescriptor &descriptor) __asm__("FUN_08344fc0");
    int isSamePlace(const CNaviLocation &other) const __asm__("FUN_083450f0");
    CHBStringList &dump(CHBStringList &lines) const __asm__("FUN_08345450");
    const CLocationDescriptor &primary() const __asm__("FUN_0811e52c");
    const CLocationDescriptor &detail() const __asm__("FUN_0811e53c");
    const CLocationDescriptor &guidable() const __asm__("FUN_081270ee");

private:
    CLocationDescriptor m_primary;
    CLocationDescriptor m_detail;
    CLocationDescriptor m_guidable;
    CHBString m_name;
};

#endif
