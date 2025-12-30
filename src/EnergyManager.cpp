#include "EnergyManager.h"

EnergyManager::EnergyManager() : ratePerKWh(0.50) {
    LoadData();
}

void EnergyManager::RebuildHeaps() {
    minHeap = records;
    maxHeap = records;
    
    std::make_heap(minHeap.begin(), minHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
        return a.consumptionKWh > b.consumptionKWh; 
    });
    std::make_heap(maxHeap.begin(), maxHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
        return a.consumptionKWh < b.consumptionKWh;
    });

    medianLowHeap.clear();
    medianHighHeap.clear();
    for(const auto& r : records) {
        PushMedianHeaps(r);
    }
}

void EnergyManager::PushMedianHeaps(const EnergyRecord& rec) {
    if (medianLowHeap.empty() || rec.consumptionKWh <= medianLowHeap.front().consumptionKWh) {
        medianLowHeap.push_back(rec);
        std::push_heap(medianLowHeap.begin(), medianLowHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
            return a.consumptionKWh < b.consumptionKWh;
        });
    } else {
        medianHighHeap.push_back(rec);
        std::push_heap(medianHighHeap.begin(), medianHighHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
            return a.consumptionKWh > b.consumptionKWh;
        });
    }
    BalanceMedianHeaps();
}

void EnergyManager::BalanceMedianHeaps() {
    if (medianLowHeap.size() > medianHighHeap.size() + 1) {
        std::pop_heap(medianLowHeap.begin(), medianLowHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) { return a.consumptionKWh < b.consumptionKWh; });
        EnergyRecord top = medianLowHeap.back();
        medianLowHeap.pop_back();

        medianHighHeap.push_back(top);
        std::push_heap(medianHighHeap.begin(), medianHighHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) { return a.consumptionKWh > b.consumptionKWh; });
    }
    else if (medianHighHeap.size() > medianLowHeap.size() + 1) {
        std::pop_heap(medianHighHeap.begin(), medianHighHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) { return a.consumptionKWh > b.consumptionKWh; });
        EnergyRecord top = medianHighHeap.back();
        medianHighHeap.pop_back();

        medianLowHeap.push_back(top);
        std::push_heap(medianLowHeap.begin(), medianLowHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) { return a.consumptionKWh < b.consumptionKWh; });
    }
}

double EnergyManager::GetMedian() const {
    if (medianLowHeap.empty() && medianHighHeap.empty()) return 0.0;
    
    if (medianLowHeap.size() > medianHighHeap.size()) {
        return medianLowHeap.front().consumptionKWh;
    } else if (medianHighHeap.size() > medianLowHeap.size()) {
        return medianHighHeap.front().consumptionKWh;
    } else {
        return (medianLowHeap.front().consumptionKWh + medianHighHeap.front().consumptionKWh) / 2.0;
    }
}

std::vector<EnergyRecord> EnergyManager::GetTopK(int k) const {
    std::vector<EnergyRecord> copy = maxHeap;
    std::vector<EnergyRecord> result;
    
    for(int i=0; i<k && !copy.empty(); i++) {
        std::pop_heap(copy.begin(), copy.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
            return a.consumptionKWh < b.consumptionKWh;
        });
        result.push_back(copy.back());
        copy.pop_back();
    }
    return result;
}

std::vector<EnergyRecord> EnergyManager::GetSortedRecords(bool ascending) const {
    std::vector<EnergyRecord> result = records;
    if (result.empty()) return result;

    if (ascending) {
         std::make_heap(result.begin(), result.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
             return a.consumptionKWh < b.consumptionKWh; 
         });
         std::sort_heap(result.begin(), result.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
             return a.consumptionKWh < b.consumptionKWh; 
         });
    } else {
         std::make_heap(result.begin(), result.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
             return a.consumptionKWh > b.consumptionKWh; 
         });
         std::sort_heap(result.begin(), result.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
             return a.consumptionKWh > b.consumptionKWh; 
         });
    }
    return result;
}

const EnergyRecord* EnergyManager::GetMinConsumption() const {
    if (minHeap.empty()) return nullptr;
    return &minHeap.front();
}

const EnergyRecord* EnergyManager::GetMaxConsumption() const {
    if (maxHeap.empty()) return nullptr;
    return &maxHeap.front();
}

bool EnergyManager::IsExcessive(double kwh) const {
    if (records.size() > 5) {
        double med = GetMedian();
        if (med > 1.0) {
            double threshold = med * 2.0;
            if (threshold < 300.0) threshold = 300.0;
            return kwh > threshold;
        }
    }
    return kwh > 500.0;
}

void EnergyManager::SetRate(double rate) {
    if (rate >= 0) ratePerKWh = rate;
}

double EnergyManager::GetRate() const {
    return ratePerKWh;
}

double EnergyManager::CalculateTotalCost() const {
    double totalKWh = 0;
    for (const auto& r : records) {
        totalKWh += r.consumptionKWh;
    }
    return totalKWh * ratePerKWh;
}

std::vector<EnergyRecord> EnergyManager::GetAllRecords() const {
    return records;
}

bool EnergyManager::AddRecord(const std::string& date, double kwh) {
    if (kwh < 0) return false;

    int y, m, d;
    if (sscanf(date.c_str(), "%d-%d-%d", &y, &m, &d) != 3) {
        return false; 
    }
    
    struct tm tm = {0};
    tm.tm_year = y - 1900;
    tm.tm_mon = m - 1;
    tm.tm_mday = d;
    time_t t = mktime(&tm);
    if (t == -1) return false;

    EnergyRecord rec;
    rec.timestamp = t;
    rec.dateStr = date;
    rec.consumptionKWh = kwh;

    records.push_back(rec);
    
    minHeap.push_back(rec);
    std::push_heap(minHeap.begin(), minHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
        return a.consumptionKWh > b.consumptionKWh;
    });
    
    maxHeap.push_back(rec);
    std::push_heap(maxHeap.begin(), maxHeap.end(), [](const EnergyRecord& a, const EnergyRecord& b) {
        return a.consumptionKWh < b.consumptionKWh;
    });

    PushMedianHeaps(rec);

    SaveData();
    return true;
}

void EnergyManager::SaveData() {
    std::ofstream out(DATA_FILE);
    if (out.is_open()) {
        out << ratePerKWh << "\n";
        for (const auto& r : records) {
            out << r.dateStr << " " << r.consumptionKWh << "\n";
        }
    }
}

void EnergyManager::LoadData() {
    records.clear();
    
    std::ifstream in(DATA_FILE);
    if (in.is_open()) {
        std::string line;
        
        if (std::getline(in, line)) {
            try {
                ratePerKWh = std::stod(line);
            } catch(...) { ratePerKWh = 0.50; }
        }

        while (std::getline(in, line)) {
            std::stringstream ss(line);
            std::string date;
            double val;
            if (ss >> date >> val) {
                int y, m, d;
                if (sscanf(date.c_str(), "%d-%d-%d", &y, &m, &d) == 3) {
                    struct tm tm = {0};
                    tm.tm_year = y - 1900;
                    tm.tm_mon = m - 1;
                    tm.tm_mday = d;
                    
                    EnergyRecord rec;
                    rec.timestamp = mktime(&tm);
                    rec.dateStr = date;
                    rec.consumptionKWh = val;
                    records.push_back(rec);
                }
            }
        }
    }
    RebuildHeaps();
}
