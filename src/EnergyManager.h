#ifndef ENERGY_MANAGER_H
#define ENERGY_MANAGER_H

#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "EnergyRecord.h"

class EnergyManager {

public:
    EnergyManager();
    
    bool AddRecord(const std::string& date, double kwh);
    
    const EnergyRecord* GetMinConsumption() const;
    const EnergyRecord* GetMaxConsumption() const;
    
    std::vector<EnergyRecord> GetTopK(int k) const;

    double GetMedian() const;

    std::vector<EnergyRecord> GetSortedRecords(bool ascending) const;

    bool IsExcessive(double kwh) const;

    std::vector<EnergyRecord> GetAllRecords() const;
    
    void SetRate(double rate);
    double GetRate() const;
    double CalculateTotalCost() const;

    void SaveData();
    void LoadData();

private:
    std::vector<EnergyRecord> records;
    
    std::vector<EnergyRecord> minHeap;
    std::vector<EnergyRecord> maxHeap;

    std::vector<EnergyRecord> medianLowHeap;
    std::vector<EnergyRecord> medianHighHeap;
    
    void PushMedianHeaps(const EnergyRecord& rec);
    void BalanceMedianHeaps();

    double ratePerKWh;
    const std::string DATA_FILE = "data.txt";

    void RebuildHeaps();
};

#endif
