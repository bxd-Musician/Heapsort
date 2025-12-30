#ifndef ENERGY_RECORD_H
#define ENERGY_RECORD_H

#include <string>
#include <ctime>

struct EnergyRecord {
    time_t timestamp;
    double consumptionKWh;
    std::string dateStr;

    bool operator>(const EnergyRecord& other) const {
        return consumptionKWh > other.consumptionKWh;
    }

    bool operator<(const EnergyRecord& other) const {
        return consumptionKWh < other.consumptionKWh;
    }
    
    static bool CompareByDate(const EnergyRecord& a, const EnergyRecord& b) {
        return a.timestamp < b.timestamp;
    }
};

#endif
