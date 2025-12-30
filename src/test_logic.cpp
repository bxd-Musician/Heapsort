#include <iostream>
#include <cassert>
#include "EnergyManager.h"

int main() {
    std::cout << "Testing EnergyManager..." << std::endl;
    
    // Clear old data for test
    std::ofstream("data.txt", std::ios::trunc).close();

    EnergyManager mgr;
    
    // Test 1: Add Records
    assert(mgr.AddRecord("2023-01-01", 100.0) == true);
    assert(mgr.AddRecord("2023-01-02", 500.0) == true);
    assert(mgr.AddRecord("2023-01-03", 50.0) == true);
    assert(mgr.AddRecord("2023-01-04", 750.0) == true); // Max
    
    std::vector<EnergyRecord> recs = mgr.GetAllRecords();
    assert(recs.size() == 4);
    
    // Test 2: Min/Max Heaps
    const EnergyRecord* min = mgr.GetMinConsumption();
    const EnergyRecord* max = mgr.GetMaxConsumption();
    
    std::cout << "Min: " << (min ? std::to_string(min->consumptionKWh) : "Null") << " (Expected 50.0)" << std::endl;
    std::cout << "Max: " << (max ? std::to_string(max->consumptionKWh) : "Null") << " (Expected 750.0)" << std::endl;
    
    assert(min != nullptr && min->consumptionKWh == 50.0);
    assert(max != nullptr && max->consumptionKWh == 750.0);
    
    // Test 3: Alert
    assert(mgr.IsExcessive(400) == false);
    assert(mgr.IsExcessive(501) == true);
    
    // Test 4: Cost (Default 0.5)
    // Total: 100+500+50+750 = 1400. Cost = 700.
    double cost = mgr.CalculateTotalCost();
    std::cout << "Total Cost: " << cost << " (Expected 700.0)" << std::endl;
    assert(cost == 700.0);
    
    // Test 5: Persistence
    // Reload manager
    EnergyManager mgr2;
    // Should load from 'data.txt'
    const EnergyRecord* min2 = mgr2.GetMinConsumption();
    const EnergyRecord* max2 = mgr2.GetMaxConsumption();
    
    assert(min2 != nullptr && min2->consumptionKWh == 50.0);
    assert(max2 != nullptr && max2->consumptionKWh == 750.0);
    assert(mgr2.GetAllRecords().size() == 4);

    std::cout << "All Tests Passed!" << std::endl;
    return 0;
}
