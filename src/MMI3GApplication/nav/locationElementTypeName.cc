/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CLocationElement.h"

extern const char text_RESERVED[] __asm__("s_0948c744");
extern const char text_COUNTRY[] __asm__("s_0948c730");
extern const char text_TOWN[] __asm__("s_0948c758");
extern const char text_STREET[] __asm__("s_0948c768");
extern const char text_JUNCTION[] __asm__("s_0948c71c");
extern const char text_HOUSENUMBER[] __asm__("s_0948c790");
extern const char text_ZIP_CODE[] __asm__("s_0948c7a8");
extern const char text_BUILDING[] __asm__("s_0948c77c");
extern const char text_TELEPHONENUMBER[] __asm__("s_0948c7bc");
extern const char text_TOWNCENTER[] __asm__("s_0948c7d8");
extern const char text_MOTORWAYEXIT[] __asm__("s_0948c704");
extern const char text_MOTORWAYSERVICE[] __asm__("s_0948c824");
extern const char text_MOTORWAYBRANCH[] __asm__("s_0948c808");
extern const char text_BORDERCROSSING[] __asm__("s_0948c840");
extern const char text_AIRPORT[] __asm__("s_0948c85c");
extern const char text_HOTEL_MOTEL[] __asm__("s_0948c7f0");
extern const char text_RESTAURANT[] __asm__("s_0948c884");
extern const char text_HOSPITAL[] __asm__("s_0948c89c");
extern const char text_THEATER[] __asm__("s_0948c870");
extern const char text_EXHIBITION[] __asm__("s_0948c8b0");
extern const char text_SPORTAREA[] __asm__("s_0948c8c8");
extern const char text_POLICESTATION[] __asm__("s_0948c6e8");
extern const char text_POSTOFFICE[] __asm__("s_0948c928");
extern const char text_FERRYTERMINAL[] __asm__("s_0948c90c");
extern const char text_RAILWAYSTATION[] __asm__("s_0948c940");
extern const char text_SHOPPINGCENTER[] __asm__("s_0948c95c");
extern const char text_PARKING[] __asm__("s_0948c8f8");
extern const char text_LANDMARK[] __asm__("s_0948c994");
extern const char text_SCENICVIEW[] __asm__("s_0948c9a8");
extern const char text_PUBLIC_BUILDING[] __asm__("s_0948c978");
extern const char text_PARK_ETC[] __asm__("s_0948c9c0");
extern const char text_CAR_STATION[] __asm__("s_0948c9d4");
extern const char text_GAS_STATION[] __asm__("s_0948c8e0");
extern const char text_GARAGE[] __asm__("s_0948ca14");
extern const char text_CHURCH_ETC[] __asm__("s_0948ca28");
extern const char text_ALFA_ROMEO[] __asm__("s_0948c9fc");
extern const char text_AUDI[] __asm__("s_0948ca40");
extern const char text_BENTLEY[] __asm__("s_0948ca50");
extern const char text_BMW[] __asm__("s_0948c9ec");
extern const char text_BUICK[] __asm__("s_0948ca78");
extern const char text_CHEVROLET[] __asm__("s_0948ca8c");
extern const char text_CHRYSLER[] __asm__("s_0948ca64");
extern const char text_CITROEN[] __asm__("s_0948caa4");
extern const char text_DAEWOO[] __asm__("s_0948cab8");
extern const char text_FIAT[] __asm__("s_0948c6d8");
extern const char text_FORD[] __asm__("s_0948cb24");
extern const char text_HONDA[] __asm__("s_0948cb10");
extern const char text_HYUNDAI[] __asm__("s_0948cb34");
extern const char text_JAGUAR[] __asm__("s_0948cb48");
extern const char text_LAMBORGHINI[] __asm__("s_0948caf8");
extern const char text_LANCIA[] __asm__("s_0948cb70");
extern const char text_LEXUS[] __asm__("s_0948cb84");
extern const char text_MAZDA[] __asm__("s_0948cb5c");
extern const char text_MCC[] __asm__("s_0948cb98");
extern const char text_MERCEDES_BENZ[] __asm__("s_0948cba8");
extern const char text_MITSUBISHI[] __asm__("s_0948cae0");
extern const char text_NISSAN[] __asm__("s_0948cbec");
extern const char text_OPEL[] __asm__("s_0948cbdc");
extern const char text_PEUGEOT[] __asm__("s_0948cc00");
extern const char text_PORSCHE[] __asm__("s_0948cc14");
extern const char text_ROLLS_ROYCE[] __asm__("s_0948cbc4");
extern const char text_RENAULT[] __asm__("s_0948cc38");
extern const char text_ROVER[] __asm__("s_0948cc4c");
extern const char text_SAAB[] __asm__("s_0948cc28");
extern const char text_SEAT[] __asm__("s_0948cc60");
extern const char text_SKODA[] __asm__("s_0948cc70");
extern const char text_TOYOTA[] __asm__("s_0948cacc");
extern const char text_VOLKSWAGEN[] __asm__("s_0948cccc");
extern const char text_VOLVO[] __asm__("s_0948ccb8");
extern const char text_INTERNAL_DATA[] __asm__("s_0948cce4");
extern const char text_ROAD_DISTANCE[] __asm__("s_0948cd00");
extern const char text_AIR_DISTANCE[] __asm__("s_0948cca0");
extern const char text_GEOGRAPHICAL_POSITION[] __asm__("s_0948cd3c");
extern const char text_REFINEBYADDITONALCRITERIA[] __asm__("s_0948cd60");
extern const char text_REFINEBYINCLUSION[] __asm__("s_0948cd1c");
extern const char text_REFINEBYASSOCIATION[] __asm__("s_0948cd88");
extern const char text_IntermediateDestination[] __asm__("s_0948cda8");
extern const char text_FinalDestination[] __asm__("s_0948cc84");
extern const char text_LandCover[] __asm__("s_0948cdfc");
extern const char text_LandUse[] __asm__("s_0948ce14");
extern const char text_Water[] __asm__("s_0948cde8");
extern const char text_Route[] __asm__("s_0948ce28");
extern const char text_SpecialContent[] __asm__("s_0948ce3c");
extern const char text_NAVDESTINATION[] __asm__("s_0948cdcc");
extern const char text_FAXNUMBER[] __asm__("s_0948ce70");
extern const char text_BRANDNAME[] __asm__("s_0948ce88");
extern const char text_DIRECTION[] __asm__("s_0948ce58");
extern const char text_SoftDestination[] __asm__("s_0948cea0");
extern const char text_TripDestination[] __asm__("s_0948cebc");
extern const char text_CountryIso3166Alpha3[] __asm__("s_0948c6b8");
extern const char text_CountryAbbreviation[] __asm__("s_0948cf70");
extern const char text_NavHardWayPoint[] __asm__("s_0948cf54");
extern const char text_NavSoftWayPoint[] __asm__("s_0948cf90");
extern const char text_BaselineReferencePosition[] __asm__("s_0948cfac");
extern const char text_AddDetailInformation[] __asm__("s_0948cf34");
extern const char text_SoftDestinationNotActive[] __asm__("s_0948cff8");
extern const char text_SoftDestinationAccepted[] __asm__("s_0948d01c");
extern const char text_SoftDestinationRejected[] __asm__("s_0948cfd4");
extern const char text_CountrySet[] __asm__("s_0948d040");
extern const char text_PreDefinedRoute[] __asm__("s_0948d058");
extern const char text_CountryIdInternal[] __asm__("s_0948cf14");
extern const char text_MotorwayExitNumber[] __asm__("s_0948d0b4");
extern const char text_DirectionDescription[] __asm__("s_0948d094");
extern const char text_DrivingSide[] __asm__("s_0948d0d4");
extern const char text_MotorwayExitSide[] __asm__("s_0948d0ec");
extern const char text_SignPostDescription[] __asm__("s_0948d074");
extern const char text_CountryIso3166Alpha2[] __asm__("s_0948d120");
extern const char text_PhoneticsData[] __asm__("s_0948d140");
extern const char text_SegmentId[] __asm__("s_0948d108");
extern const char text_IconId[] __asm__("s_0948d15c");
extern const char text_ObjectIdInternal[] __asm__("s_0948d170");
extern const char text_TimeZoneInfo[] __asm__("s_0948cefc");
extern const char text_GeographicalReferencePosition[] __asm__("s_0948d1dc");
extern const char text_EllipticalArea[] __asm__("s_0948d1c0");
extern const char text_RectangularArea[] __asm__("s_0948d208");
extern const char text_SpellList[] __asm__("s_0948d224");
extern const char text_MatchExp[] __asm__("s_0948d1ac");
extern const char text_XPOI_CATEGORY[] __asm__("s_0948d250");
extern const char text_RegularExpression[] __asm__("s_0948d26c");
extern const char text_MetaData[] __asm__("s_0948d23c");
extern const char text_TownSynonym[] __asm__("s_0948d28c");
extern const char text_MMI_INTERNAL_DATA[] __asm__("s_0948d2a4");
extern const char text_MMI_INTERNAL_DATA_PLUS_1[] __asm__("s_0948d18c");
extern const char text_MMI_INTERNAL_DATA_PLUS_2[] __asm__("s_0948d2fc");
extern const char text_POSTALCODE[] __asm__("s_0948d31c");
extern const char text_POIIndex[] __asm__("s_0948d2e8");
extern const char text_POINTOFINTEREST[] __asm__("s_0948d334");
extern const char text_XAC_POI[] __asm__("s_0948d350");
extern const char text_XAC_POI_MOTORWAY_ACCESS[] __asm__("s_0948d2c4");
extern const char text_XAC_POI_MOTORWAY_CROSS[] __asm__("s_0948d388");
extern const char text_XAC_POI_RENT_A_CAR_PARKING[] __asm__("s_0948d3ac");
extern const char text_XAC_POI_MOTORING_ORGANISATION_OFFICE[] __asm__("s_0948d358");
extern const char text_XAC_POI_RENT_A_CAR_FACILITY[] __asm__("s_0948d3d4");
extern const char text_XAC_POI_VEHICLE_REPAIR_FACILITY[] __asm__("s_0948d3fc");
extern const char text_XAC_POI_RAILWAY_STATION[] __asm__("s_0948ced8");
extern const char text_XAC_POI_BANK[] __asm__("s_0948d49c");
extern const char text_XAC_POI_LIBRARY[] __asm__("s_0948d480");
extern const char text_XAC_POST_OFFICE[] __asm__("s_0948d4b4");
extern const char text_XAC_BUS_STATION[] __asm__("s_0948d4d0");
extern const char text_XAC_POI_CASINO[] __asm__("s_0948d464");
extern const char text_XAC_POI_HISTORICAL_MONUMENT[] __asm__("s_0948d510");
extern const char text_XAC_POI_AIRLINE_ACCESS[] __asm__("s_0948d538");
extern const char text_XAC_POI_SHOPPING_CENTRE[] __asm__("s_0948d4ec");
extern const char text_XAC_POI_ICE_SKATING_RINK[] __asm__("s_0948d55c");
extern const char text__XAC_POI_FERRY_TERMINAL[] __asm__("s_0948d580");
extern const char text_XAC_POI_AIRPORT[] __asm__("s_0948d448");
extern const char text_XAC_POI_RECREATION[] __asm__("s_0948d5ec");
extern const char text_XAC_POI_GOVERNMENT_OFFICE[] __asm__("s_0948d5c4");
extern const char text_XAC_POI_RECREATION_FACILITY[] __asm__("s_0948d60c");
extern const char text_XAC_POI_ATM[] __asm__("s_0948d634");
extern const char text_XAC_COMMUNITY_CENTRE[] __asm__("s_0948d5a4");
extern const char text_XAC_COURT_HOUSE[] __asm__("s_0948d668");
extern const char text_XAC_BUSINESS_FACILITY[] __asm__("s_0948d684");
extern const char text_XAC_POI_STADIUM[] __asm__("s_0948d64c");
extern const char text_XAC_GOLF_COURSE[] __asm__("s_0948d6a8");
extern const char text_XAC_MOUNTAIN_PASS[] __asm__("s_0948d6c4");
extern const char text_XAC_HOTEL_OR_MOTEL[] __asm__("s_0948d428");
extern const char text_XAC_POI_CINEMA[] __asm__("s_0948d74c");
extern const char text_XAC_POI_HOSPITAL_POLYCLINIC[] __asm__("s_0948d724");
extern const char text_XAC_POI_GROCERY_STORE[] __asm__("s_0948d768");
extern const char text_XAC_POI_CONFERENCE_CENTRE[] __asm__("s_0948d78c");
extern const char text_XAC_POI_MUSEUM[] __asm__("s_0948d708");
extern const char text_XAC_POI_CULTURAL_CENTRE[] __asm__("s_0948d7d8");
extern const char text_XAC_POI_NATURAL_RESERVE[] __asm__("s_0948d7fc");
extern const char text_XAC_POI_SPORT_AIRPORT[] __asm__("s_0948d7b4");
extern const char text_XAC_POI_AND_RIDE[] __asm__("s_0948d820");
extern const char text_XAC_POI_PARKING_GARAGE[] __asm__("s_0948d83c");
extern const char text_XAC_POI_PARKING_AREAS[] __asm__("s_0948d6e4");
extern const char text_XAC_POI_RAIL_STATION[] __asm__("s_0948d89c");
extern const char text_XAC_POI_NAMED_PLACE[] __asm__("s_0948d8bc");
extern const char text_XAC_POI_PHARMACY[] __asm__("s_0948d880");
extern const char text_XAC_POI_REST_AREA[] __asm__("s_0948d8dc");
extern const char text_XAC_POI_POLICE_STATION[] __asm__("s_0948d8fc");
extern const char text_XAC_POI_RESTAURANT[] __asm__("s_0948d860");
extern const char text_XAC_POI_SCHOOL[] __asm__("s_0948d944");
extern const char text_XAC_POI_CONDOMINIUM[] __asm__("s_0948d960");
extern const char text_XAC_POI_INDUSTRIAL_PARK[] __asm__("s_0948d920");
extern const char text_XAC_POI_SKI_RESORT[] __asm__("s_0948d980");
extern const char text_XAC_POI_WINERY[] __asm__("s_0948d9a0");
extern const char text_XAC_POI_BOWLING_CENTRE[] __asm__("s_0948c694");
extern const char text_XAC_POI_SPORTS_COMPLEX[] __asm__("s_0948da78");
extern const char text_XAC_POI_SPORTS_CENTRE[] __asm__("s_0948da54");
extern const char text_XAC_POI_CITY_HALL[] __asm__("s_0948da9c");
extern const char text_XAC_POI_PETROL_GASOLINE_STATION[] __asm__("s_0948dabc");
extern const char text_XAC_POI_THEATRE[] __asm__("s_0948da38");
extern const char text_XAC_POI_TOURIST_INFORMATION[] __asm__("s_0948db14");
extern const char text_XAC_POI_TOURIST_ATTRACTION[] __asm__("s_0948db3c");
extern const char text_XAC_POI_UNIVERSITY_OR_COLLEGE[] __asm__("s_0948dae8");
extern const char text_XAC_POI_ENTERTAINMENT[] __asm__("s_0948db64");
extern const char text_XAC_POI_AMUSEMENT_PARK[] __asm__("s_0948db88");
extern const char text_XAC_POI_MARINA[] __asm__("s_0948da1c");
extern const char text_XAC_POI_FIRE_STATION[] __asm__("s_0948dbf0");
extern const char text_XAC_POI_EVENTS_PARKING[] __asm__("s_0948dbcc");
extern const char text_XAC_POI_EVENTS_LOCATION[] __asm__("s_0948dc10");
extern const char text_XAC_POI_TOLL_BOOTH[] __asm__("s_0948dc34");
extern const char text_XAC_POI_NIGHTLIFE[] __asm__("s_0948dbac");
extern const char text_XAC_POI_MB_PKW[] __asm__("s_0948dc7c");
extern const char text_XAC_POI_MB_LKW[] __asm__("s_0948dc98");
extern const char text_XAC_POI_AUTOMOBILE_DEALERSHP[] __asm__("s_0948dc54");
extern const char text_XAC_POI_FRONTIER_CROSSING[] __asm__("s_0948dcb4");
extern const char text_XAC_POI_M_WAY_SERVICES[] __asm__("s_0948dcdc");
extern const char text_XAC_PARKING_FACILITY[] __asm__("s_0948d9fc");
extern const char text_XAC_HIGHWAY_ACCESS[] __asm__("s_0948dd50");
extern const char text_XAC_POI_BECKER[] __asm__("s_0948dd34");
extern const char text_XAC_POI_HYUNDAI[] __asm__("s_0948dd70");
extern const char text_XAC_POI_ROVER[] __asm__("s_0948dd8c");
extern const char text_XAC_POI_PORSCHE[] __asm__("s_0948dd18");
extern const char text_XAC_POI_CHRYSLER[] __asm__("s_0948ddc0");
extern const char text_XAC_POI_FORD[] __asm__("s_0948dddc");
extern const char text_XAC_POI_BMW[] __asm__("s_0948dda8");
extern const char text_XAC_POI_RENAULT[] __asm__("s_0948ddf4");
extern const char text_XAC_POI_AUDI[] __asm__("s_0948de10");
extern const char text_XAC_POI_VW[] __asm__("s_0948dd00");
extern const char text_XAC_POI_FERRARI[] __asm__("s_0948de64");
extern const char text_XAC_AUDI_ZENTRUM[] __asm__("s_0948de80");
extern const char text_XAC_POI_CAMPING[] __asm__("s_0948de48");
extern const char text_XAC_POI_MOTORCYCLE_DEALERSHIP[] __asm__("s_0948de9c");
extern const char text_XAC_POI_DOCTOR[] __asm__("s_0948dec8");
extern const char text_XAC_POI_SCENIC_VIEW[] __asm__("s_0948de28");
extern const char text_XAC_POI_MOUNTAIN_PEAK[] __asm__("s_0948defc");
extern const char text_XAC_POI_EMBASSY[] __asm__("s_0948df20");
extern const char text_XAC_POI_SHOP[] __asm__("s_0948dee4");
extern const char text_XAC_POI_DRIVE_THROUGH_BOTTLE_SHOP[] __asm__("s_0948df3c");
extern const char text_XAC_POI_PLACE_OF_WORSHIP[] __asm__("s_0948df6c");
extern const char text_XAC_POI_CONCERT_HALL[] __asm__("s_0948d9dc");
extern const char text_XAC_POI_CONVENTION_CENTRE[] __asm__("s_0948e008");
extern const char text_XAC_POI_MUSIC_CENTRE[] __asm__("s_0948dfe8");
extern const char text_XAC_POI_OPERA[] __asm__("s_0948e030");
extern const char text_XAC_POI_RESTAURANT_AREA[] __asm__("s_0948e04c");
extern const char text_XAC_POI_SWIMMING_POOL[] __asm__("s_0948dfc4");
extern const char text_XAC_POI_BEACH[] __asm__("s_0948e090");
extern const char text_XAC_POI_TENNIS_COURT[] __asm__("s_0948e0ac");
extern const char text_XAC_POI_VETERINARIAN[] __asm__("s_0948e070");
extern const char text_XAC_POI_WATER_SPORT[] __asm__("s_0948e0cc");
extern const char text_XAC_POI_DENTISTS[] __asm__("s_0948e0ec");
extern const char text_XAC_POI_ZOO[] __asm__("s_0948dfac");
extern const char text_XAC_POI_MINI[] __asm__("s_0948e140");
extern const char text_XAC_POI_LAND_ROVER[] __asm__("s_0948e120");
extern const char text_XAC_POI_MASERATI[] __asm__("s_0948e158");
extern const char text_XAC_POI_SMART[] __asm__("s_0948e174");
extern const char text_XAC_POI_KIA[] __asm__("s_0948e108");
extern const char text_XAC_POI_SUZUKI[] __asm__("s_0948e1a8");
extern const char text_XAC_POI_DAIHATSU[] __asm__("s_0948e1c4");
extern const char text_XAC_POI_LADA[] __asm__("s_0948e190");
extern const char text_XAC_POI_LOTUS[] __asm__("s_0948e1e0");
extern const char text_XAC_POI_SSANG_YONG[] __asm__("s_0948e1fc");
extern const char text_XAC_POI_SUBARU[] __asm__("s_0948df90");
extern const char text_XAC_POI_MEGA[] __asm__("s_0948e26c");
extern const char text_XAC_POI_PROTON[] __asm__("s_0948e250");
extern const char text_XAC_POI_AIXAM[] __asm__("s_0948e284");
extern const char text_XAC_POI_ASTON_MARTIN[] __asm__("s_0948e2a0");
extern const char text_XAC_POI_CADILLAC[] __asm__("s_0948e234");
extern const char text_XAC_POI_FORD_USA[] __asm__("s_0948e2dc");
extern const char text_XAC_POI_JEEP[] __asm__("s_0948e2f8");
extern const char text_XAC_POI_LINCOLN[] __asm__("s_0948e2c0");
extern const char text_XAC_POI_MERCURY[] __asm__("s_0948e310");
extern const char text_XAC_POI_MG[] __asm__("s_0948e32c");
extern const char text_XAC_POI_TATA[] __asm__("s_0948e21c");
extern const char text_XAC_POI_PONTIAC[] __asm__("s_0948e38c");
extern const char text_XAC_SPEED_CAMERA[] __asm__("s_0948e3a8");
extern const char text_XAC_POI_DRY_CLEANER[] __asm__("s_0948e36c");
extern const char text_XAC_POI_CAR_FERRY_TERMINAL[] __asm__("s_0948e3c4");
extern const char text_XAC_POI_CAR_TRAIN_TERMINAL[] __asm__("s_0948e3ec");
extern const char text_XAC_POI_HAMLET[] __asm__("s_0948e344");
extern const char text_XAC_POI_MAYBACH[] __asm__("s_0948e438");
extern const char text_XAC_POI_DEPARTMENT_STORE[] __asm__("s_0948e454");
extern const char text_XAC_POI_ROADSIDE_DINER[] __asm__("s_0948e414");
extern const char text_XAC_POI_TRAVEL_AGENCY[] __asm__("s_0948e478");
extern const char text_XAC_POI_PRISON[] __asm__("s_0948e49c");
extern const char text_XAC_POI_WALKING_AREA[] __asm__("s_0948d9bc");
extern const char text_XAC_POI_CAR_RACE_TRACK[] __asm__("s_0948e560");
extern const char text_XAC_POI_BOOKSTORE[] __asm__("s_0948e540");
extern const char text_XAC_POI_COFFEE_SHOP[] __asm__("s_0948e584");
extern const char text_XAC_POI_AUTO_DEALERSHIP_USED_CARS[] __asm__("s_0948e5a4");
extern const char text_XAC_POI_COUNTY_COUNCIL[] __asm__("s_0948e51c");
extern const char text_XAC_POI_GUEST_HOUSE[] __asm__("s_0948e5f4");
extern const char text_XAC_POI_PREMIUM[] __asm__("s_0948e614");
extern const char text_XAC_POI_BAR_OR_PUB[] __asm__("s_0948e5d4");
extern const char text_XAC_POI_MEDICAL_SERVICE[] __asm__("s_0948e630");
extern const char text_XAC_XacPoiLastItem[] __asm__("s_0948e654");
extern const char text_IndexType[] __asm__("s_0948e504");
extern const char text_IndexValue[] __asm__("s_0948e6dc");
extern const char text_SharedSelectionCriterionOffset[] __asm__("s_0948e6a4");
extern const char text_RestaurantFirst[] __asm__("s_0948e6f4");
extern const char text_RestaurantCalifornianFood[] __asm__("s_0948e710");
extern const char text_RestaurantChineseFood[] __asm__("s_0948e680");
extern const char text_RestaurantContinentalFood[] __asm__("s_0948e758");
extern const char text_RestaurantFrenchFood[] __asm__("s_0948e780");
extern const char text_RestaurantGermanFood[] __asm__("s_0948e738");
extern const char text_RestaurantGreekFood[] __asm__("s_0948e7a0");
extern const char text_RestaurantIndianFood[] __asm__("s_0948e7c0");
extern const char text_RestaurantItalianFood[] __asm__("s_0948e4e0");
extern const char text_RestaurantJapaneseFood[] __asm__("s_0948e848");
extern const char text_RestaurantMexicanFood[] __asm__("s_0948e824");
extern const char text_RestaurantOtherFood[] __asm__("s_0948e86c");
extern const char text_RestaurantSeaFood[] __asm__("s_0948e88c");
extern const char text_RestaurantThaiFood[] __asm__("s_0948e804");
extern const char text_RestaurantVegetarianFood[] __asm__("s_0948e8d0");
extern const char text_RestaurantVietnameseFood[] __asm__("s_0948e8f4");
extern const char text_RestaurantUnknownFood[] __asm__("s_0948e8ac");
extern const char text_RestaurantAustrianFood[] __asm__("s_0948e918");
extern const char text_RestaurantBarbecueSouthern[] __asm__("s_0948e93c");
extern const char text_RestaurantBelgianFood[] __asm__("s_0948e7e0");
extern const char text_RestaurantBistro[] __asm__("s_0948e9b4");
extern const char text_RestaurantBrewpub[] __asm__("s_0948e9d0");
extern const char text_RestaurantBritishIslesFood[] __asm__("s_0948e98c");
extern const char text_RestaurantCajunCaribbeanFood[] __asm__("s_0948e9f0");
extern const char text_RestaurantDutchFood[] __asm__("s_0948ea18");
extern const char text_RestaurantEastEuropeanFood[] __asm__("s_0948e964");
extern const char text_RestaurantFastFood[] __asm__("s_0948ea64");
extern const char text_RestaurantGrill[] __asm__("s_0948ea84");
extern const char text_RestaurantHawaiianPolynesianFood[] __asm__("s_0948ea38");
extern const char text_RestaurantHungarianFood[] __asm__("s_0948eaa0");
extern const char text_RestaurantIndonesianMalaysianFood[] __asm__("s_0948eac4");
extern const char text_RestaurantJewishKosherFood[] __asm__("s_0948e4b8");
extern const char text_RestaurantKoreanFood[] __asm__("s_0948eb88");
extern const char text_RestaurantLatinAmericanFood[] __asm__("s_0948eb60");
extern const char text_RestaurantMalteseFood[] __asm__("s_0948eba8");
extern const char text_RestaurantMiddleEasternFood[] __asm__("s_0948ebcc");
extern const char text_RestaurantFilipinoFood[] __asm__("s_0948eb3c");
extern const char text_RestaurantPolishFood[] __asm__("s_0948ec18");
extern const char text_RestaurantPortugueseFood[] __asm__("s_0948ec38");
extern const char text_RestaurantRussianFood[] __asm__("s_0948ebf4");
extern const char text_RestaurantSandwich[] __asm__("s_0948ec5c");
extern const char text_RestaurantScandinavianFood[] __asm__("s_0948ec7c");
extern const char text_RestaurantSouthAmericanFood[] __asm__("s_0948eb14");
extern const char text_RestaurantSoutheastAsianFood[] __asm__("s_0948ece8");
extern const char text_RestaurantSouthwesternFood[] __asm__("s_0948ed10");
extern const char text_RestaurantSurinameseFood[] __asm__("s_0948ecc4");
extern const char text_RestaurantSpanishFood[] __asm__("s_0948ed38");
extern const char text_RestaurantSteakHouse[] __asm__("s_0948ed5c");
extern const char text_RestaurantSwissFood[] __asm__("s_0948eca4");
extern const char text_RestaurantTurkishFood[] __asm__("s_0948eda0");
extern const char text_RestaurantAfricanFood[] __asm__("s_0948edc4");
extern const char text_RestaurantCanadianFood[] __asm__("s_0948ed7c");
extern const char text_RestaurantInternationalFood[] __asm__("s_0948ede8");
extern const char text_RestaurantBohemianFood[] __asm__("s_0948ee10");
extern const char text_RestaurantBalkanFood[] __asm__("s_0948eaf4");
extern const char text_POIIndexOffset[] __asm__("s_0948ee88");
extern const char text_POIIndexName[] __asm__("s_0948ee70");
extern const char text_POIIndexType[] __asm__("s_0948eea4");
extern const char text_POIIndexSubType[] __asm__("s_0948eebc");
extern const char text_POIIndexCountry[] __asm__("s_0948ee54");
extern const char text_POIIndexCityName[] __asm__("s_0948eef4");
extern const char text_POIIndexHouseNumber[] __asm__("s_0948ef10");
extern const char text_POIIndexStreet[] __asm__("s_0948eed8");
extern const char text_POIIndexPostalArea[] __asm__("s_0948ef30");
extern const char text_POIIndexPhoneNumber[] __asm__("s_0948ef50");
extern const char text_POIIndexFaxNumber[] __asm__("s_0948ee34");
extern const char text_POIIndexBrand[] __asm__("s_0948efa8");
extern const char text_POIIndexToCountry[] __asm__("s_0948efc4");
extern const char text_POIIndexFoodType[] __asm__("s_0948ef8c");
extern const char text_POIIndexParkingType[] __asm__("s_0948efe4");
extern const char text_POIIndexSpecial[] __asm__("s_0948f004");
extern const char text_POIIndexGeoPos[] __asm__("s_0948ef70");
extern const char text_POIIndexToCountryID[] __asm__("s_0948f03c");
extern const char text_POIIndexOriginalName[] __asm__("s_0948f05c");
extern const char text_ToCountryOffset[] __asm__("s_0948f020");
extern const char text_SharedSelectionCriterionLast[] __asm__("s_0948f07c");
extern const char text_MAX[] __asm__("s_0948f0a4");
extern const char textNone[] __asm__("d_0948f0b4");

const char *locationElementTypeName(unsigned type)
{
    switch (type) {
    case SELCRITDES_RESERVED:
        return text_RESERVED;
    case SELCRITDES_COUNTRY:
        return text_COUNTRY;
    case SELCRITDES_TOWN:
        return text_TOWN;
    case SELCRITDES_STREET:
        return text_STREET;
    case SELCRITDES_JUNCTION:
        return text_JUNCTION;
    case SELCRITDES_HOUSENUMBER:
        return text_HOUSENUMBER;
    case SELCRITDES_ZIP_CODE:
        return text_ZIP_CODE;
    case SELCRITDES_BUILDING:
        return text_BUILDING;
    case SELCRITDES_TELEPHONENUMBER:
        return text_TELEPHONENUMBER;
    case SELCRITDES_TOWNCENTER:
        return text_TOWNCENTER;
    case SELCRITDES_MOTORWAYEXIT:
        return text_MOTORWAYEXIT;
    case SELCRITDES_MOTORWAYSERVICE:
        return text_MOTORWAYSERVICE;
    case SELCRITDES_MOTORWAYBRANCH:
        return text_MOTORWAYBRANCH;
    case SELCRITDES_BORDERCROSSING:
        return text_BORDERCROSSING;
    case SELCRITDES_AIRPORT:
        return text_AIRPORT;
    case SELCRITDES_HOTEL_MOTEL:
        return text_HOTEL_MOTEL;
    case SELCRITDES_RESTAURANT:
        return text_RESTAURANT;
    case SELCRITDES_HOSPITAL:
        return text_HOSPITAL;
    case SELCRITDES_THEATER:
        return text_THEATER;
    case SELCRITDES_EXHIBITION:
        return text_EXHIBITION;
    case SELCRITDES_SPORTAREA:
        return text_SPORTAREA;
    case SELCRITDES_POLICESTATION:
        return text_POLICESTATION;
    case SELCRITDES_POSTOFFICE:
        return text_POSTOFFICE;
    case SELCRITDES_FERRYTERMINAL:
        return text_FERRYTERMINAL;
    case SELCRITDES_RAILWAYSTATION:
        return text_RAILWAYSTATION;
    case SELCRITDES_SHOPPINGCENTER:
        return text_SHOPPINGCENTER;
    case SELCRITDES_PARKING:
        return text_PARKING;
    case SELCRITDES_LANDMARK:
        return text_LANDMARK;
    case SELCRITDES_SCENICVIEW:
        return text_SCENICVIEW;
    case SELCRITDES_PUBLIC_BUILDING:
        return text_PUBLIC_BUILDING;
    case SELCRITDES_PARK_ETC:
        return text_PARK_ETC;
    case SELCRITDES_CAR_STATION:
        return text_CAR_STATION;
    case SELCRITDES_GAS_STATION:
        return text_GAS_STATION;
    case SELCRITDES_GARAGE:
        return text_GARAGE;
    case SELCRITDES_CHURCH_ETC:
        return text_CHURCH_ETC;
    case SELCRITDES_ALFA_ROMEO:
        return text_ALFA_ROMEO;
    case SELCRITDES_AUDI:
        return text_AUDI;
    case SELCRITDES_BENTLEY:
        return text_BENTLEY;
    case SELCRITDES_BMW:
        return text_BMW;
    case SELCRITDES_BUICK:
        return text_BUICK;
    case SELCRITDES_CHEVROLET:
        return text_CHEVROLET;
    case SELCRITDES_CHRYSLER:
        return text_CHRYSLER;
    case SELCRITDES_CITROEN:
        return text_CITROEN;
    case SELCRITDES_DAEWOO:
        return text_DAEWOO;
    case SELCRITDES_FIAT:
        return text_FIAT;
    case SELCRITDES_FORD:
        return text_FORD;
    case SELCRITDES_HONDA:
        return text_HONDA;
    case SELCRITDES_HYUNDAI:
        return text_HYUNDAI;
    case SELCRITDES_JAGUAR:
        return text_JAGUAR;
    case SELCRITDES_LAMBORGHINI:
        return text_LAMBORGHINI;
    case SELCRITDES_LANCIA:
        return text_LANCIA;
    case SELCRITDES_LEXUS:
        return text_LEXUS;
    case SELCRITDES_MAZDA:
        return text_MAZDA;
    case SELCRITDES_MCC:
        return text_MCC;
    case SELCRITDES_MERCEDES_BENZ:
        return text_MERCEDES_BENZ;
    case SELCRITDES_MITSUBISHI:
        return text_MITSUBISHI;
    case SELCRITDES_NISSAN:
        return text_NISSAN;
    case SELCRITDES_OPEL:
        return text_OPEL;
    case SELCRITDES_PEUGEOT:
        return text_PEUGEOT;
    case SELCRITDES_PORSCHE:
        return text_PORSCHE;
    case SELCRITDES_ROLLS_ROYCE:
        return text_ROLLS_ROYCE;
    case SELCRITDES_RENAULT:
        return text_RENAULT;
    case SELCRITDES_ROVER:
        return text_ROVER;
    case SELCRITDES_SAAB:
        return text_SAAB;
    case SELCRITDES_SEAT:
        return text_SEAT;
    case SELCRITDES_SKODA:
        return text_SKODA;
    case SELCRITDES_TOYOTA:
        return text_TOYOTA;
    case SELCRITDES_VOLKSWAGEN:
        return text_VOLKSWAGEN;
    case SELCRITDES_VOLVO:
        return text_VOLVO;
    case SELCRITDES_INTERNAL_DATA:
        return text_INTERNAL_DATA;
    case SELCRITDES_ROAD_DISTANCE:
        return text_ROAD_DISTANCE;
    case SELCRITDES_AIR_DISTANCE:
        return text_AIR_DISTANCE;
    case SELCRITDES_GEOGRAPHICAL_POSITION:
        return text_GEOGRAPHICAL_POSITION;
    case SELCRITDES_REFINEBYADDITONALCRITERIA:
        return text_REFINEBYADDITONALCRITERIA;
    case SELCRITDES_REFINEBYINCLUSION:
        return text_REFINEBYINCLUSION;
    case SELCRITDES_REFINEBYASSOCIATION:
        return text_REFINEBYASSOCIATION;
    case SELCRITDES_IntermediateDestination:
        return text_IntermediateDestination;
    case SELCRITDES_FinalDestination:
        return text_FinalDestination;
    case SELCRITDES_LandCover:
        return text_LandCover;
    case SELCRITDES_LandUse:
        return text_LandUse;
    case SELCRITDES_Water:
        return text_Water;
    case SELCRITDES_Route:
        return text_Route;
    case SELCRITDES_SpecialContent:
        return text_SpecialContent;
    case SELCRITDES_NAVDESTINATION:
        return text_NAVDESTINATION;
    case SELCRITDES_FAXNUMBER:
        return text_FAXNUMBER;
    case SELCRITDES_BRANDNAME:
        return text_BRANDNAME;
    case SELCRITDES_DIRECTION:
        return text_DIRECTION;
    case SELCRITDES_SoftDestination:
        return text_SoftDestination;
    case SELCRITDES_TripDestination:
        return text_TripDestination;
    case SELCRITDES_CountryIso3166Alpha3:
        return text_CountryIso3166Alpha3;
    case SELCRITDES_CountryAbbreviation:
        return text_CountryAbbreviation;
    case SELCRITDES_NavHardWayPoint:
        return text_NavHardWayPoint;
    case SELCRITDES_NavSoftWayPoint:
        return text_NavSoftWayPoint;
    case SELCRITDES_BaselineReferencePosition:
        return text_BaselineReferencePosition;
    case SELCRITDES_AddDetailInformation:
        return text_AddDetailInformation;
    case SELCRITDES_SoftDestinationNotActive:
        return text_SoftDestinationNotActive;
    case SELCRITDES_SoftDestinationAccepted:
        return text_SoftDestinationAccepted;
    case SELCRITDES_SoftDestinationRejected:
        return text_SoftDestinationRejected;
    case SELCRITDES_CountrySet:
        return text_CountrySet;
    case SELCRITDES_PreDefinedRoute:
        return text_PreDefinedRoute;
    case SELCRITDES_CountryIdInternal:
        return text_CountryIdInternal;
    case SELCRITDES_MotorwayExitNumber:
        return text_MotorwayExitNumber;
    case SELCRITDES_DirectionDescription:
        return text_DirectionDescription;
    case SELCRITDES_DrivingSide:
        return text_DrivingSide;
    case SELCRITDES_MotorwayExitSide:
        return text_MotorwayExitSide;
    case SELCRITDES_SignPostDescription:
        return text_SignPostDescription;
    case SELCRITDES_CountryIso3166Alpha2:
        return text_CountryIso3166Alpha2;
    case SELCRITDES_PhoneticsData:
        return text_PhoneticsData;
    case SELCRITDES_SegmentId:
        return text_SegmentId;
    case SELCRITDES_IconId:
        return text_IconId;
    case SELCRITDES_ObjectIdInternal:
        return text_ObjectIdInternal;
    case SELCRITDES_TimeZoneInfo:
        return text_TimeZoneInfo;
    case SELCRITDES_GeographicalReferencePosition:
        return text_GeographicalReferencePosition;
    case SELCRITDES_EllipticalArea:
        return text_EllipticalArea;
    case SELCRITDES_RectangularArea:
        return text_RectangularArea;
    case SELCRITDES_SpellList:
        return text_SpellList;
    case SELCRITDES_MatchExp:
        return text_MatchExp;
    case SELCRITDES_XPOI_CATEGORY:
        return text_XPOI_CATEGORY;
    case SELCRITDES_RegularExpression:
        return text_RegularExpression;
    case SELCRITDES_MetaData:
        return text_MetaData;
    case SELCRITDES_TownSynonym:
        return text_TownSynonym;
    case SELCRITDES_MMI_INTERNAL_DATA:
        return text_MMI_INTERNAL_DATA;
    case SELCRITDES_MMI_INTERNAL_DATA_PLUS_1:
        return text_MMI_INTERNAL_DATA_PLUS_1;
    case SELCRITDES_MMI_INTERNAL_DATA_PLUS_2:
        return text_MMI_INTERNAL_DATA_PLUS_2;
    case SELCRITDES_POSTALCODE:
        return text_POSTALCODE;
    case SELCRITDES_POIIndex:
        return text_POIIndex;
    case SELCRITDES_POINTOFINTEREST:
        return text_POINTOFINTEREST;
    case SELCRITDES_XAC_POI:
        return text_XAC_POI;
    case SELCRITDES_XAC_POI_MOTORWAY_ACCESS:
        return text_XAC_POI_MOTORWAY_ACCESS;
    case SELCRITDES_XAC_POI_MOTORWAY_CROSS:
        return text_XAC_POI_MOTORWAY_CROSS;
    case SELCRITDES_XAC_POI_RENT_A_CAR_PARKING:
        return text_XAC_POI_RENT_A_CAR_PARKING;
    case SELCRITDES_XAC_POI_MOTORING_ORGANISATION_OFFICE:
        return text_XAC_POI_MOTORING_ORGANISATION_OFFICE;
    case SELCRITDES_XAC_POI_RENT_A_CAR_FACILITY:
        return text_XAC_POI_RENT_A_CAR_FACILITY;
    case SELCRITDES_XAC_POI_VEHICLE_REPAIR_FACILITY:
        return text_XAC_POI_VEHICLE_REPAIR_FACILITY;
    case SELCRITDES_XAC_POI_RAILWAY_STATION:
        return text_XAC_POI_RAILWAY_STATION;
    case SELCRITDES_XAC_POI_BANK:
        return text_XAC_POI_BANK;
    case SELCRITDES_XAC_POI_LIBRARY:
        return text_XAC_POI_LIBRARY;
    case SELCRITDES_XAC_POST_OFFICE:
        return text_XAC_POST_OFFICE;
    case SELCRITDES_XAC_BUS_STATION:
        return text_XAC_BUS_STATION;
    case SELCRITDES_XAC_POI_CASINO:
        return text_XAC_POI_CASINO;
    case SELCRITDES_XAC_POI_HISTORICAL_MONUMENT:
        return text_XAC_POI_HISTORICAL_MONUMENT;
    case SELCRITDES_XAC_POI_AIRLINE_ACCESS:
        return text_XAC_POI_AIRLINE_ACCESS;
    case SELCRITDES_XAC_POI_SHOPPING_CENTRE:
        return text_XAC_POI_SHOPPING_CENTRE;
    case SELCRITDES_XAC_POI_ICE_SKATING_RINK:
        return text_XAC_POI_ICE_SKATING_RINK;
    case SELCRITDES__XAC_POI_FERRY_TERMINAL:
        return text__XAC_POI_FERRY_TERMINAL;
    case SELCRITDES_XAC_POI_AIRPORT:
        return text_XAC_POI_AIRPORT;
    case SELCRITDES_XAC_POI_RECREATION:
        return text_XAC_POI_RECREATION;
    case SELCRITDES_XAC_POI_GOVERNMENT_OFFICE:
        return text_XAC_POI_GOVERNMENT_OFFICE;
    case SELCRITDES_XAC_POI_RECREATION_FACILITY:
        return text_XAC_POI_RECREATION_FACILITY;
    case SELCRITDES_XAC_POI_ATM:
        return text_XAC_POI_ATM;
    case SELCRITDES_XAC_COMMUNITY_CENTRE:
        return text_XAC_COMMUNITY_CENTRE;
    case SELCRITDES_XAC_COURT_HOUSE:
        return text_XAC_COURT_HOUSE;
    case SELCRITDES_XAC_BUSINESS_FACILITY:
        return text_XAC_BUSINESS_FACILITY;
    case SELCRITDES_XAC_POI_STADIUM:
        return text_XAC_POI_STADIUM;
    case SELCRITDES_XAC_GOLF_COURSE:
        return text_XAC_GOLF_COURSE;
    case SELCRITDES_XAC_MOUNTAIN_PASS:
        return text_XAC_MOUNTAIN_PASS;
    case SELCRITDES_XAC_HOTEL_OR_MOTEL:
        return text_XAC_HOTEL_OR_MOTEL;
    case SELCRITDES_XAC_POI_CINEMA:
        return text_XAC_POI_CINEMA;
    case SELCRITDES_XAC_POI_HOSPITAL_POLYCLINIC:
        return text_XAC_POI_HOSPITAL_POLYCLINIC;
    case SELCRITDES_XAC_POI_GROCERY_STORE:
        return text_XAC_POI_GROCERY_STORE;
    case SELCRITDES_XAC_POI_CONFERENCE_CENTRE:
        return text_XAC_POI_CONFERENCE_CENTRE;
    case SELCRITDES_XAC_POI_MUSEUM:
        return text_XAC_POI_MUSEUM;
    case SELCRITDES_XAC_POI_CULTURAL_CENTRE:
        return text_XAC_POI_CULTURAL_CENTRE;
    case SELCRITDES_XAC_POI_NATURAL_RESERVE:
        return text_XAC_POI_NATURAL_RESERVE;
    case SELCRITDES_XAC_POI_SPORT_AIRPORT:
        return text_XAC_POI_SPORT_AIRPORT;
    case SELCRITDES_XAC_POI_AND_RIDE:
        return text_XAC_POI_AND_RIDE;
    case SELCRITDES_XAC_POI_PARKING_GARAGE:
        return text_XAC_POI_PARKING_GARAGE;
    case SELCRITDES_XAC_POI_PARKING_AREAS:
        return text_XAC_POI_PARKING_AREAS;
    case SELCRITDES_XAC_POI_RAIL_STATION:
        return text_XAC_POI_RAIL_STATION;
    case SELCRITDES_XAC_POI_NAMED_PLACE:
        return text_XAC_POI_NAMED_PLACE;
    case SELCRITDES_XAC_POI_PHARMACY:
        return text_XAC_POI_PHARMACY;
    case SELCRITDES_XAC_POI_REST_AREA:
        return text_XAC_POI_REST_AREA;
    case SELCRITDES_XAC_POI_POLICE_STATION:
        return text_XAC_POI_POLICE_STATION;
    case SELCRITDES_XAC_POI_RESTAURANT:
        return text_XAC_POI_RESTAURANT;
    case SELCRITDES_XAC_POI_SCHOOL:
        return text_XAC_POI_SCHOOL;
    case SELCRITDES_XAC_POI_CONDOMINIUM:
        return text_XAC_POI_CONDOMINIUM;
    case SELCRITDES_XAC_POI_INDUSTRIAL_PARK:
        return text_XAC_POI_INDUSTRIAL_PARK;
    case SELCRITDES_XAC_POI_SKI_RESORT:
        return text_XAC_POI_SKI_RESORT;
    case SELCRITDES_XAC_POI_WINERY:
        return text_XAC_POI_WINERY;
    case SELCRITDES_XAC_POI_BOWLING_CENTRE:
        return text_XAC_POI_BOWLING_CENTRE;
    case SELCRITDES_XAC_POI_SPORTS_COMPLEX:
        return text_XAC_POI_SPORTS_COMPLEX;
    case SELCRITDES_XAC_POI_SPORTS_CENTRE:
        return text_XAC_POI_SPORTS_CENTRE;
    case SELCRITDES_XAC_POI_CITY_HALL:
        return text_XAC_POI_CITY_HALL;
    case SELCRITDES_XAC_POI_PETROL_GASOLINE_STATION:
        return text_XAC_POI_PETROL_GASOLINE_STATION;
    case SELCRITDES_XAC_POI_THEATRE:
        return text_XAC_POI_THEATRE;
    case SELCRITDES_XAC_POI_TOURIST_INFORMATION:
        return text_XAC_POI_TOURIST_INFORMATION;
    case SELCRITDES_XAC_POI_TOURIST_ATTRACTION:
        return text_XAC_POI_TOURIST_ATTRACTION;
    case SELCRITDES_XAC_POI_UNIVERSITY_OR_COLLEGE:
        return text_XAC_POI_UNIVERSITY_OR_COLLEGE;
    case SELCRITDES_XAC_POI_ENTERTAINMENT:
        return text_XAC_POI_ENTERTAINMENT;
    case SELCRITDES_XAC_POI_AMUSEMENT_PARK:
        return text_XAC_POI_AMUSEMENT_PARK;
    case SELCRITDES_XAC_POI_MARINA:
        return text_XAC_POI_MARINA;
    case SELCRITDES_XAC_POI_FIRE_STATION:
        return text_XAC_POI_FIRE_STATION;
    case SELCRITDES_XAC_POI_EVENTS_PARKING:
        return text_XAC_POI_EVENTS_PARKING;
    case SELCRITDES_XAC_POI_EVENTS_LOCATION:
        return text_XAC_POI_EVENTS_LOCATION;
    case SELCRITDES_XAC_POI_TOLL_BOOTH:
        return text_XAC_POI_TOLL_BOOTH;
    case SELCRITDES_XAC_POI_NIGHTLIFE:
        return text_XAC_POI_NIGHTLIFE;
    case SELCRITDES_XAC_POI_MB_PKW:
        return text_XAC_POI_MB_PKW;
    case SELCRITDES_XAC_POI_MB_LKW:
        return text_XAC_POI_MB_LKW;
    case SELCRITDES_XAC_POI_AUTOMOBILE_DEALERSHP:
        return text_XAC_POI_AUTOMOBILE_DEALERSHP;
    case SELCRITDES_XAC_POI_FRONTIER_CROSSING:
        return text_XAC_POI_FRONTIER_CROSSING;
    case SELCRITDES_XAC_POI_M_WAY_SERVICES:
        return text_XAC_POI_M_WAY_SERVICES;
    case SELCRITDES_XAC_PARKING_FACILITY:
        return text_XAC_PARKING_FACILITY;
    case SELCRITDES_XAC_HIGHWAY_ACCESS:
        return text_XAC_HIGHWAY_ACCESS;
    case SELCRITDES_XAC_POI_BECKER:
        return text_XAC_POI_BECKER;
    case SELCRITDES_XAC_POI_HYUNDAI:
        return text_XAC_POI_HYUNDAI;
    case SELCRITDES_XAC_POI_ROVER:
        return text_XAC_POI_ROVER;
    case SELCRITDES_XAC_POI_PORSCHE:
        return text_XAC_POI_PORSCHE;
    case SELCRITDES_XAC_POI_CHRYSLER:
        return text_XAC_POI_CHRYSLER;
    case SELCRITDES_XAC_POI_FORD:
        return text_XAC_POI_FORD;
    case SELCRITDES_XAC_POI_BMW:
        return text_XAC_POI_BMW;
    case SELCRITDES_XAC_POI_RENAULT:
        return text_XAC_POI_RENAULT;
    case SELCRITDES_XAC_POI_AUDI:
        return text_XAC_POI_AUDI;
    case SELCRITDES_XAC_POI_VW:
        return text_XAC_POI_VW;
    case SELCRITDES_XAC_POI_FERRARI:
        return text_XAC_POI_FERRARI;
    case SELCRITDES_XAC_AUDI_ZENTRUM:
        return text_XAC_AUDI_ZENTRUM;
    case SELCRITDES_XAC_POI_CAMPING:
        return text_XAC_POI_CAMPING;
    case SELCRITDES_XAC_POI_MOTORCYCLE_DEALERSHIP:
        return text_XAC_POI_MOTORCYCLE_DEALERSHIP;
    case SELCRITDES_XAC_POI_DOCTOR:
        return text_XAC_POI_DOCTOR;
    case SELCRITDES_XAC_POI_SCENIC_VIEW:
        return text_XAC_POI_SCENIC_VIEW;
    case SELCRITDES_XAC_POI_MOUNTAIN_PEAK:
        return text_XAC_POI_MOUNTAIN_PEAK;
    case SELCRITDES_XAC_POI_EMBASSY:
        return text_XAC_POI_EMBASSY;
    case SELCRITDES_XAC_POI_SHOP:
        return text_XAC_POI_SHOP;
    case SELCRITDES_XAC_POI_DRIVE_THROUGH_BOTTLE_SHOP:
        return text_XAC_POI_DRIVE_THROUGH_BOTTLE_SHOP;
    case SELCRITDES_XAC_POI_PLACE_OF_WORSHIP:
        return text_XAC_POI_PLACE_OF_WORSHIP;
    case SELCRITDES_XAC_POI_CONCERT_HALL:
        return text_XAC_POI_CONCERT_HALL;
    case SELCRITDES_XAC_POI_CONVENTION_CENTRE:
        return text_XAC_POI_CONVENTION_CENTRE;
    case SELCRITDES_XAC_POI_MUSIC_CENTRE:
        return text_XAC_POI_MUSIC_CENTRE;
    case SELCRITDES_XAC_POI_OPERA:
        return text_XAC_POI_OPERA;
    case SELCRITDES_XAC_POI_RESTAURANT_AREA:
        return text_XAC_POI_RESTAURANT_AREA;
    case SELCRITDES_XAC_POI_SWIMMING_POOL:
        return text_XAC_POI_SWIMMING_POOL;
    case SELCRITDES_XAC_POI_BEACH:
        return text_XAC_POI_BEACH;
    case SELCRITDES_XAC_POI_TENNIS_COURT:
        return text_XAC_POI_TENNIS_COURT;
    case SELCRITDES_XAC_POI_VETERINARIAN:
        return text_XAC_POI_VETERINARIAN;
    case SELCRITDES_XAC_POI_WATER_SPORT:
        return text_XAC_POI_WATER_SPORT;
    case SELCRITDES_XAC_POI_DENTISTS:
        return text_XAC_POI_DENTISTS;
    case SELCRITDES_XAC_POI_ZOO:
        return text_XAC_POI_ZOO;
    case SELCRITDES_XAC_POI_MINI:
        return text_XAC_POI_MINI;
    case SELCRITDES_XAC_POI_LAND_ROVER:
        return text_XAC_POI_LAND_ROVER;
    case SELCRITDES_XAC_POI_MASERATI:
        return text_XAC_POI_MASERATI;
    case SELCRITDES_XAC_POI_SMART:
        return text_XAC_POI_SMART;
    case SELCRITDES_XAC_POI_KIA:
        return text_XAC_POI_KIA;
    case SELCRITDES_XAC_POI_SUZUKI:
        return text_XAC_POI_SUZUKI;
    case SELCRITDES_XAC_POI_DAIHATSU:
        return text_XAC_POI_DAIHATSU;
    case SELCRITDES_XAC_POI_LADA:
        return text_XAC_POI_LADA;
    case SELCRITDES_XAC_POI_LOTUS:
        return text_XAC_POI_LOTUS;
    case SELCRITDES_XAC_POI_SSANG_YONG:
        return text_XAC_POI_SSANG_YONG;
    case SELCRITDES_XAC_POI_SUBARU:
        return text_XAC_POI_SUBARU;
    case SELCRITDES_XAC_POI_MEGA:
        return text_XAC_POI_MEGA;
    case SELCRITDES_XAC_POI_PROTON:
        return text_XAC_POI_PROTON;
    case SELCRITDES_XAC_POI_AIXAM:
        return text_XAC_POI_AIXAM;
    case SELCRITDES_XAC_POI_ASTON_MARTIN:
        return text_XAC_POI_ASTON_MARTIN;
    case SELCRITDES_XAC_POI_CADILLAC:
        return text_XAC_POI_CADILLAC;
    case SELCRITDES_XAC_POI_FORD_USA:
        return text_XAC_POI_FORD_USA;
    case SELCRITDES_XAC_POI_JEEP:
        return text_XAC_POI_JEEP;
    case SELCRITDES_XAC_POI_LINCOLN:
        return text_XAC_POI_LINCOLN;
    case SELCRITDES_XAC_POI_MERCURY:
        return text_XAC_POI_MERCURY;
    case SELCRITDES_XAC_POI_MG:
        return text_XAC_POI_MG;
    case SELCRITDES_XAC_POI_TATA:
        return text_XAC_POI_TATA;
    case SELCRITDES_XAC_POI_PONTIAC:
        return text_XAC_POI_PONTIAC;
    case SELCRITDES_XAC_SPEED_CAMERA:
        return text_XAC_SPEED_CAMERA;
    case SELCRITDES_XAC_POI_DRY_CLEANER:
        return text_XAC_POI_DRY_CLEANER;
    case SELCRITDES_XAC_POI_CAR_FERRY_TERMINAL:
        return text_XAC_POI_CAR_FERRY_TERMINAL;
    case SELCRITDES_XAC_POI_CAR_TRAIN_TERMINAL:
        return text_XAC_POI_CAR_TRAIN_TERMINAL;
    case SELCRITDES_XAC_POI_HAMLET:
        return text_XAC_POI_HAMLET;
    case SELCRITDES_XAC_POI_MAYBACH:
        return text_XAC_POI_MAYBACH;
    case SELCRITDES_XAC_POI_DEPARTMENT_STORE:
        return text_XAC_POI_DEPARTMENT_STORE;
    case SELCRITDES_XAC_POI_ROADSIDE_DINER:
        return text_XAC_POI_ROADSIDE_DINER;
    case SELCRITDES_XAC_POI_TRAVEL_AGENCY:
        return text_XAC_POI_TRAVEL_AGENCY;
    case SELCRITDES_XAC_POI_PRISON:
        return text_XAC_POI_PRISON;
    case SELCRITDES_XAC_POI_WALKING_AREA:
        return text_XAC_POI_WALKING_AREA;
    case SELCRITDES_XAC_POI_CAR_RACE_TRACK:
        return text_XAC_POI_CAR_RACE_TRACK;
    case SELCRITDES_XAC_POI_BOOKSTORE:
        return text_XAC_POI_BOOKSTORE;
    case SELCRITDES_XAC_POI_COFFEE_SHOP:
        return text_XAC_POI_COFFEE_SHOP;
    case SELCRITDES_XAC_POI_AUTO_DEALERSHIP_USED_CARS:
        return text_XAC_POI_AUTO_DEALERSHIP_USED_CARS;
    case SELCRITDES_XAC_POI_COUNTY_COUNCIL:
        return text_XAC_POI_COUNTY_COUNCIL;
    case SELCRITDES_XAC_POI_GUEST_HOUSE:
        return text_XAC_POI_GUEST_HOUSE;
    case SELCRITDES_XAC_POI_PREMIUM:
        return text_XAC_POI_PREMIUM;
    case SELCRITDES_XAC_POI_BAR_OR_PUB:
        return text_XAC_POI_BAR_OR_PUB;
    case SELCRITDES_XAC_POI_MEDICAL_SERVICE:
        return text_XAC_POI_MEDICAL_SERVICE;
    case SELCRITDES_XAC_XacPoiLastItem:
        return text_XAC_XacPoiLastItem;
    case SELCRITDES_IndexType:
        return text_IndexType;
    case SELCRITDES_IndexValue:
        return text_IndexValue;
    case SELCRITDES_SharedSelectionCriterionOffset:
        return text_SharedSelectionCriterionOffset;
    case SELCRITDES_RestaurantFirst:
        return text_RestaurantFirst;
    case SELCRITDES_RestaurantCalifornianFood:
        return text_RestaurantCalifornianFood;
    case SELCRITDES_RestaurantChineseFood:
        return text_RestaurantChineseFood;
    case SELCRITDES_RestaurantContinentalFood:
        return text_RestaurantContinentalFood;
    case SELCRITDES_RestaurantFrenchFood:
        return text_RestaurantFrenchFood;
    case SELCRITDES_RestaurantGermanFood:
        return text_RestaurantGermanFood;
    case SELCRITDES_RestaurantGreekFood:
        return text_RestaurantGreekFood;
    case SELCRITDES_RestaurantIndianFood:
        return text_RestaurantIndianFood;
    case SELCRITDES_RestaurantItalianFood:
        return text_RestaurantItalianFood;
    case SELCRITDES_RestaurantJapaneseFood:
        return text_RestaurantJapaneseFood;
    case SELCRITDES_RestaurantMexicanFood:
        return text_RestaurantMexicanFood;
    case SELCRITDES_RestaurantOtherFood:
        return text_RestaurantOtherFood;
    case SELCRITDES_RestaurantSeaFood:
        return text_RestaurantSeaFood;
    case SELCRITDES_RestaurantThaiFood:
        return text_RestaurantThaiFood;
    case SELCRITDES_RestaurantVegetarianFood:
        return text_RestaurantVegetarianFood;
    case SELCRITDES_RestaurantVietnameseFood:
        return text_RestaurantVietnameseFood;
    case SELCRITDES_RestaurantUnknownFood:
        return text_RestaurantUnknownFood;
    case SELCRITDES_RestaurantAustrianFood:
        return text_RestaurantAustrianFood;
    case SELCRITDES_RestaurantBarbecueSouthern:
        return text_RestaurantBarbecueSouthern;
    case SELCRITDES_RestaurantBelgianFood:
        return text_RestaurantBelgianFood;
    case SELCRITDES_RestaurantBistro:
        return text_RestaurantBistro;
    case SELCRITDES_RestaurantBrewpub:
        return text_RestaurantBrewpub;
    case SELCRITDES_RestaurantBritishIslesFood:
        return text_RestaurantBritishIslesFood;
    case SELCRITDES_RestaurantCajunCaribbeanFood:
        return text_RestaurantCajunCaribbeanFood;
    case SELCRITDES_RestaurantDutchFood:
        return text_RestaurantDutchFood;
    case SELCRITDES_RestaurantEastEuropeanFood:
        return text_RestaurantEastEuropeanFood;
    case SELCRITDES_RestaurantFastFood:
        return text_RestaurantFastFood;
    case SELCRITDES_RestaurantGrill:
        return text_RestaurantGrill;
    case SELCRITDES_RestaurantHawaiianPolynesianFood:
        return text_RestaurantHawaiianPolynesianFood;
    case SELCRITDES_RestaurantHungarianFood:
        return text_RestaurantHungarianFood;
    case SELCRITDES_RestaurantIndonesianMalaysianFood:
        return text_RestaurantIndonesianMalaysianFood;
    case SELCRITDES_RestaurantJewishKosherFood:
        return text_RestaurantJewishKosherFood;
    case SELCRITDES_RestaurantKoreanFood:
        return text_RestaurantKoreanFood;
    case SELCRITDES_RestaurantLatinAmericanFood:
        return text_RestaurantLatinAmericanFood;
    case SELCRITDES_RestaurantMalteseFood:
        return text_RestaurantMalteseFood;
    case SELCRITDES_RestaurantMiddleEasternFood:
        return text_RestaurantMiddleEasternFood;
    case SELCRITDES_RestaurantFilipinoFood:
        return text_RestaurantFilipinoFood;
    case SELCRITDES_RestaurantPolishFood:
        return text_RestaurantPolishFood;
    case SELCRITDES_RestaurantPortugueseFood:
        return text_RestaurantPortugueseFood;
    case SELCRITDES_RestaurantRussianFood:
        return text_RestaurantRussianFood;
    case SELCRITDES_RestaurantSandwich:
        return text_RestaurantSandwich;
    case SELCRITDES_RestaurantScandinavianFood:
        return text_RestaurantScandinavianFood;
    case SELCRITDES_RestaurantSouthAmericanFood:
        return text_RestaurantSouthAmericanFood;
    case SELCRITDES_RestaurantSoutheastAsianFood:
        return text_RestaurantSoutheastAsianFood;
    case SELCRITDES_RestaurantSouthwesternFood:
        return text_RestaurantSouthwesternFood;
    case SELCRITDES_RestaurantSurinameseFood:
        return text_RestaurantSurinameseFood;
    case SELCRITDES_RestaurantSpanishFood:
        return text_RestaurantSpanishFood;
    case SELCRITDES_RestaurantSteakHouse:
        return text_RestaurantSteakHouse;
    case SELCRITDES_RestaurantSwissFood:
        return text_RestaurantSwissFood;
    case SELCRITDES_RestaurantTurkishFood:
        return text_RestaurantTurkishFood;
    case SELCRITDES_RestaurantAfricanFood:
        return text_RestaurantAfricanFood;
    case SELCRITDES_RestaurantCanadianFood:
        return text_RestaurantCanadianFood;
    case SELCRITDES_RestaurantInternationalFood:
        return text_RestaurantInternationalFood;
    case SELCRITDES_RestaurantBohemianFood:
        return text_RestaurantBohemianFood;
    case SELCRITDES_RestaurantBalkanFood:
        return text_RestaurantBalkanFood;
    case SELCRITDES_POIIndexOffset:
        return text_POIIndexOffset;
    case SELCRITDES_POIIndexName:
        return text_POIIndexName;
    case SELCRITDES_POIIndexType:
        return text_POIIndexType;
    case SELCRITDES_POIIndexSubType:
        return text_POIIndexSubType;
    case SELCRITDES_POIIndexCountry:
        return text_POIIndexCountry;
    case SELCRITDES_POIIndexCityName:
        return text_POIIndexCityName;
    case SELCRITDES_POIIndexHouseNumber:
        return text_POIIndexHouseNumber;
    case SELCRITDES_POIIndexStreet:
        return text_POIIndexStreet;
    case SELCRITDES_POIIndexPostalArea:
        return text_POIIndexPostalArea;
    case SELCRITDES_POIIndexPhoneNumber:
        return text_POIIndexPhoneNumber;
    case SELCRITDES_POIIndexFaxNumber:
        return text_POIIndexFaxNumber;
    case SELCRITDES_POIIndexBrand:
        return text_POIIndexBrand;
    case SELCRITDES_POIIndexToCountry:
        return text_POIIndexToCountry;
    case SELCRITDES_POIIndexFoodType:
        return text_POIIndexFoodType;
    case SELCRITDES_POIIndexParkingType:
        return text_POIIndexParkingType;
    case SELCRITDES_POIIndexSpecial:
        return text_POIIndexSpecial;
    case SELCRITDES_POIIndexGeoPos:
        return text_POIIndexGeoPos;
    case SELCRITDES_POIIndexToCountryID:
        return text_POIIndexToCountryID;
    case SELCRITDES_POIIndexOriginalName:
        return text_POIIndexOriginalName;
    case SELCRITDES_ToCountryOffset:
        return text_ToCountryOffset;
    case SELCRITDES_SharedSelectionCriterionLast:
        return text_SharedSelectionCriterionLast;
    case SELCRITDES_MAX:
        return text_MAX;
    default:
        return textNone;
    }
}
