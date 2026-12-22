#ifndef CNAVROUTEOPTIONCRITERIA_H
#define CNAVROUTEOPTIONCRITERIA_H

#pragma interface

class CNavRouteOptionCriteria {
public:
    virtual int slot0() const;
    virtual int slot1() const;
    virtual int slot2() const;
    virtual int avoidsMotorways() const;
    virtual int avoidsFerries() const;
    virtual int avoidsTollRoads() const;
    virtual int avoidsTunnels() const;
    virtual int avoidsCt() const;
    virtual int avoidsVignettes() const;
    virtual int avoidsLrt() const;
    virtual int avoidsSlo() const;
    virtual int avoidsTd() const;
    virtual int avoidsUnpavedRoads() const;
    virtual int avoidsBorders() const;
    virtual int avoidsIpd() const;
    virtual int excludesMotorways() const;
    virtual int excludesFerries() const;
    virtual int excludesTollRoads() const;
    virtual int excludesTunnels() const;
    virtual int excludesCt() const;
    virtual int excludesVignettes() const;
    virtual int excludesLrt() const;
    virtual int excludesSlo() const;
    virtual int excludesTd() const;
    virtual int excludesUnpavedRoads() const;
    virtual int excludesBorders() const;
    virtual int excludesIpd() const;
    virtual int isEta() const;
    virtual int isFast() const;
    virtual int isShort() const;
    virtual int isScenic() const;
    virtual int isWaypoint() const;
    virtual int isDynamic() const;
    virtual int isDestinationCa() const;
    virtual int prefersMotorways() const;
    virtual int prefersFerries() const;
    virtual int prefersTollRoads() const;
    virtual int prefersTunnels() const;
    virtual int prefersLrt() const;
    virtual int prefersSlo() const;
    virtual int prefersVignettes() const;
    virtual int prefersCt() const;
    virtual int prefersTd() const;
    virtual int prefersUnpavedRoads() const;
    virtual int prefersBorders() const;
    virtual int prefersIpd() const;
    virtual int isFirstAlternative() const;
    virtual int isSecondAlternative() const;
    virtual int isThirdAlternative() const;
    virtual int isFourthAlternative() const;
    virtual int isTrailNp() const;
    virtual int isTrailReverse() const;
    virtual int isOptimal() const;
    void setPreference(const int &preference) __asm__("FUN_0833e962");
    void setFast(int isOn) __asm__("FUN_0833da1e");
    void setShort(int isOn) __asm__("FUN_0833da50");
    void setScenic(int isOn) __asm__("FUN_0833da84");
    void setAvoidMotorways(int isOn) __asm__("FUN_0833d552");
    void setAvoidFerries(int isOn) __asm__("FUN_0833d588");
    void setAvoidTollRoads(int isOn) __asm__("FUN_0833d5be");
    void setAvoidTunnels(int isOn) __asm__("FUN_0833d5f6");
    void setAvoidLrt(int isOn) __asm__("FUN_0833d6a8");
    void setAvoidSlo(int isOn) __asm__("FUN_0833d6e4");
    void setExcludeMotorways(int isOn) __asm__("FUN_0833d234");
    void setExcludeFerries(int isOn) __asm__("FUN_0833d260");
    void setExcludeTollRoads(int isOn) __asm__("FUN_0833d28c");
    void setExcludeTunnels(int isOn) __asm__("FUN_0833d2b8");
    void setExcludeLrt(int isOn) __asm__("FUN_0833d2e4");
    void setExcludeSlo(int isOn) __asm__("FUN_0833d310");
    void setDynamic(int isOn) __asm__("FUN_0833daee");
    void setWaypoint(int isOn) __asm__("FUN_0833dab8");
    void setAvoidVignettes(int isOn) __asm__("FUN_0833d66c");
    void setAvoidCt(int isOn) __asm__("FUN_0833d630");
    void setAvoidTd(int isOn) __asm__("FUN_0833d720");
    void setAvoidUnpavedRoads(int isOn) __asm__("FUN_0833d75c");
    void setAvoidBorders(int isOn) __asm__("FUN_0833d798");
    void setAvoidIpd(int isOn) __asm__("FUN_0833d7dc");
    void setExcludeVignettes(int isOn) __asm__("FUN_0833d33c");
    void setExcludeCt(int isOn) __asm__("FUN_0833d368");
    void setExcludeTd(int isOn) __asm__("FUN_0833d8cc");
    void setExcludeUnpavedRoads(int isOn) __asm__("FUN_0833d910");
    void setExcludeBorders(int isOn) __asm__("FUN_0833d954");
    void setExcludeIpd(int isOn) __asm__("FUN_0833d998");
    void setDestinationCa(int isOn) __asm__("FUN_0833db24");
    void setPreferMotorways(int isOn) __asm__("FUN_0833db64");
    void setPreferFerries(int isOn) __asm__("FUN_0833dba4");
    void setPreferTollRoads(int isOn) __asm__("FUN_0833dbe4");
    void setPreferTunnels(int isOn) __asm__("FUN_0833dc28");
    void setPreferLrt(int isOn) __asm__("FUN_0833dc6c");
    void setPreferSlo(int isOn) __asm__("FUN_0833dcb0");
    void setPreferVignettes(int isOn) __asm__("FUN_0833dcf4");
    void setPreferCt(int isOn) __asm__("FUN_0833dd3c");
    void setPreferTd(int isOn) __asm__("FUN_0833dd84");
    void setPreferUnpavedRoads(int isOn) __asm__("FUN_0833ddd0");
    void setPreferBorders(int isOn) __asm__("FUN_0833de1c");
    void setPreferIpd(int isOn) __asm__("FUN_0833de68");
    void setEta(int isOn) __asm__("FUN_0833d9dc");
    void setFirstAlternative(int isOn) __asm__("FUN_0833deb4");
    void setSecondAlternative(int isOn) __asm__("FUN_0833df00");
    void setThirdAlternative(int isOn) __asm__("FUN_0833df4c");
    void setFourthAlternative(int isOn) __asm__("FUN_0833df9c");
    void setTrailNp(int isOn) __asm__("FUN_0833dfe8");
    void setTrailReverse(int isOn) __asm__("FUN_0833e038");
    void setOptimal(int isOn) __asm__("FUN_0833e088");

private:
    int m_4[2];
};

int *navRouteCriteria(int *criteria, int &count, const CNavRouteOptionCriteria &options) __asm__("FUN_08d8a3b8");
CNavRouteOptionCriteria &navRouteOption(CNavRouteOptionCriteria &options, const int *criteria, const int &count) __asm__("FUN_08d8aa18");

#endif
