
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <cctype>
#include <sstream>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

// --validation helpers--
// Mukundwa Aurore's program

const double MIN_RATE_RWF = 100.0;
const double MAX_RATE_RWF = 500000.0;
const int MAX_BILLING_HOURS = 720;

bool isValidRate(double rate) {
    if (rate != rate) return false;
    if (rate < MIN_RATE_RWF || rate > MAX_RATE_RWF) return false;
    return true;
}

string formatRwf(double amount) {
    if (amount != amount || amount < 0 || amount > 1e12) return "0";
    ostringstream oss;
    oss << fixed << setprecision(0) << amount;
    return oss.str();
}

bool isValidBillingHours(int hours) {
    return hours >= 1 && hours <= MAX_BILLING_HOURS;
}

// Rwanda plate: RA + letter + 3 digits + letter  (e.g. RAB123A, RAE456B)
bool isValidRwandaPlate(string plate) {
    if (plate.find(' ') != string::npos) return false;
    for (size_t i = 0; i < plate.size(); i++) plate[i] = toupper(plate[i]);
    if (plate.size() != 7) return false;
    if (plate[0] != 'R' || plate[1] != 'A') return false;
    if (!isalpha(plate[2])) return false;
    if (!isdigit(plate[3]) || !isdigit(plate[4]) || !isdigit(plate[5])) return false;
    if (!isalpha(plate[6])) return false;
    return true;
}

string formatPlate(string plate) {
    for (size_t i = 0; i < plate.size(); i++) plate[i] = toupper(plate[i]);
    return plate;
}

bool isValidSlotId(string id) {
    if (id.empty() || id.size() < 2 || id.size() > 10) return false;
    for (size_t i = 0; i < id.size(); i++)
        if (!isalnum(id[i])) return false;
    return true;
}

string formatSlotId(string id) {
    for (size_t i = 0; i < id.size(); i++) id[i] = toupper(id[i]);
    return id;
}

void printSectionGap() {
    cout << "\n";
}

string nowTimestamp() {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);
    return string(buf);
}

vector<string> splitLine(const string& line, char delim) {
    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, delim)) parts.push_back(part);
    return parts;
}

// read a number between min and max (keeps asking until valid)
int getNumberChoice(string prompt, int minVal, int maxVal) {
    int choice;
    while (true) {
        cout << prompt;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n  Invalid input! Enter a number from " << minVal << " to " << maxVal << ".\n\n";
            continue;
        }
        if (choice < minVal || choice > maxVal) {
            cout << "\n  Invalid! Please pick " << minVal << " to " << maxVal << ".\n\n";
            continue;
        }
        return choice;
    }
}

void showVehicleTypeMenu() {
    printSectionGap();
    cout << "  Select Vehicle Type:\n";
    cout << "    1. Motorcycle\n";
    cout << "    2. Car\n";
    cout << "    3. Truck\n";
    printSectionGap();
}

string vehicleTypeFromChoice(int c) {
    if (c == 1) return "Motorcycle";
    if (c == 2) return "Car";
    return "Truck";
}

string selectVehicleType() {
    showVehicleTypeMenu();
    int c = getNumberChoice("  Enter choice (1-3): ", 1, 3);
    return vehicleTypeFromChoice(c);
}

void showZoneMenu() {
    printSectionGap();
    cout << "  Select Zone:\n";
    cout << "    1. Zone A\n";
    cout << "    2. Zone B\n";
    cout << "    3. Zone C\n";
    printSectionGap();
}

string selectZone() {
    showZoneMenu();
    int c = getNumberChoice("  Enter choice (1-3): ", 1, 3);
    if (c == 1) return "Zone A";
    if (c == 2) return "Zone B";
    return "Zone C";
}

string readValidPlate() {
    string plate;
    while (true) {
        cout << "  Plate Number (e.g. RAB123A): ";
        cin >> plate;
        plate = formatPlate(plate);
        if (isValidRwandaPlate(plate)) return plate;
        cout << "\n  Invalid plate! Use format RAB123A (RA + letter + 3 digits + letter, no spaces)\n\n";
    }
}

string readValidSlotId() {
    string id;
    while (true) {
        cout << "  Enter Slot ID (e.g. S01): ";
        cin >> id;
        id = formatSlotId(id);
        if (isValidSlotId(id)) return id;
        cout << "\n  Invalid! Slot ID must be 2-10 letters/numbers only.\n\n";
    }
}

double readValidRate() {
    string input;
    while (true) {
        cout << "  New Rate (RWF/hour, " << (int)MIN_RATE_RWF << " - "
             << (int)MAX_RATE_RWF << "): ";
        if (!(cin >> input)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n  Invalid! Enter a whole number only.\n\n";
            continue;
        }
        if (input.find_first_of("eE") != string::npos) {
            cout << "\n  Invalid! Do not use scientific notation (e.g. 1e6).\n\n";
            continue;
        }
        if (input.find('.') != string::npos) {
            cout << "\n  Invalid! Enter a whole number in RWF (no decimals).\n\n";
            continue;
        }
        istringstream ss(input);
        long long wholeRate;
        char extra;
        if (!(ss >> wholeRate) || ss >> extra) {
            cout << "\n  Invalid! Enter digits only.\n\n";
            continue;
        }
        double rate = (double)wholeRate;
        if (!isValidRate(rate)) {
            cout << "\n  Invalid! Rate must be between " << (int)MIN_RATE_RWF
                 << " and " << (int)MAX_RATE_RWF << " RWF/hr.\n\n";
            continue;
        }
        return rate;
    }
}

// classes

class ParkingSlot {
private:
    string slotID, vehicleType, zone;
    bool occupied;
public:
    ParkingSlot() : occupied(false) {}
    ParkingSlot(string id, string type, string z)
        : slotID(id), vehicleType(type), zone(z), occupied(false) {}

    string getSlotID() const { return slotID; }
    string getVehicleType() const { return vehicleType; }
    string getZone() const { return zone; }
    bool isOccupied() const { return occupied; }
    void setOccupied(bool v) { occupied = v; }
};

class Vehicle {
protected:
    string plateNumber, vehicleType;
public:
    Vehicle() {}
    Vehicle(string p, string t) : plateNumber(p), vehicleType(t) {}
    virtual ~Vehicle() {}
    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }
};

class Car : public Vehicle {
public:
    Car(string p) : Vehicle(p, "Car") {}
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string p) : Vehicle(p, "Motorcycle") {}
};

class Truck : public Vehicle {
public:
    Truck(string p) : Vehicle(p, "Truck") {}
};

struct ParkingRecord {
    string plate, type, slotID, zone;
    time_t entryTime;
};

struct Transaction {
    string plate, type, slotID, zone;
    time_t entryTime, exitTime;
    int hours;
    double rateUsed, fee;
};

//  PARKING MANAGER (in-memory + data/ folder persistence)

class ParkingManager {
private:
    vector<ParkingSlot> slots;
    map<string, ParkingRecord> parkedVehicles;
    vector<Transaction> history;
    map<string, double> rates;

    void ensureDataFolder() {
#ifdef _WIN32
        _mkdir("data");
#else
        mkdir("data", 0755);
#endif
    }

    void logOperation(const string& action, const string& details) {
        ensureDataFolder();
        ofstream f("data/operations.txt", ios::app);
        if (f) f << nowTimestamp() << " | " << action << " | " << details << "\n";
    }

    void saveSlots() {
        ensureDataFolder();
        ofstream f("data/slots.txt");
        for (size_t i = 0; i < slots.size(); i++)
            f << slots[i].getSlotID() << "|" << slots[i].getVehicleType() << "|"
              << slots[i].getZone() << "|" << (slots[i].isOccupied() ? "1" : "0") << "\n";
    }

    void saveParked() {
        ensureDataFolder();
        ofstream f("data/parked.txt");
        for (map<string, ParkingRecord>::iterator it = parkedVehicles.begin();
             it != parkedVehicles.end(); ++it)
            f << it->second.plate << "|" << it->second.type << "|"
              << it->second.slotID << "|" << it->second.zone << "|"
              << it->second.entryTime << "\n";
    }

    void saveHistory() {
        ensureDataFolder();
        ofstream f("data/history.txt");
        for (size_t i = 0; i < history.size(); i++)
            f << history[i].plate << "|" << history[i].type << "|"
              << history[i].slotID << "|" << history[i].zone << "|"
              << history[i].entryTime << "|" << history[i].exitTime << "|"
              << history[i].hours << "|" << history[i].rateUsed << "|"
              << history[i].fee << "\n";
    }

    void saveRates() {
        ensureDataFolder();
        ofstream f("data/rates.txt");
        for (map<string, double>::iterator it = rates.begin(); it != rates.end(); ++it) {
            if (isValidRate(it->second))
                f << it->first << "|" << it->second << "\n";
        }
    }

    void saveAll() {
        saveSlots();
        saveParked();
        saveHistory();
        saveRates();
    }

    void loadData() {
        ensureDataFolder();

        ifstream sf("data/slots.txt");
        string line;
        while (getline(sf, line)) {
            if (line.empty()) continue;
            vector<string> parts = splitLine(line, '|');
            if (parts.size() >= 4) {
                ParkingSlot s(parts[0], parts[1], parts[2]);
                s.setOccupied(parts[3] == "1");
                slots.push_back(s);
            }
        }

        ifstream pf("data/parked.txt");
        while (getline(pf, line)) {
            if (line.empty()) continue;
            vector<string> parts = splitLine(line, '|');
            if (parts.size() >= 5) {
                ParkingRecord r;
                r.plate = parts[0]; r.type = parts[1];
                r.slotID = parts[2]; r.zone = parts[3];
                r.entryTime = (time_t)atol(parts[4].c_str());
                parkedVehicles[r.plate] = r;
            }
        }

        ifstream hf("data/history.txt");
        while (getline(hf, line)) {
            if (line.empty()) continue;
            vector<string> parts = splitLine(line, '|');
            if (parts.size() >= 9) {
                Transaction t;
                t.plate = parts[0]; t.type = parts[1];
                t.slotID = parts[2]; t.zone = parts[3];
                t.entryTime = (time_t)atol(parts[4].c_str());
                t.exitTime  = (time_t)atol(parts[5].c_str());
                t.hours = atoi(parts[6].c_str());
                t.rateUsed = atof(parts[7].c_str());
                t.fee = atof(parts[8].c_str());
                history.push_back(t);
            }
        }

        ifstream rf("data/rates.txt");
        while (getline(rf, line)) {
            if (line.empty()) continue;
            size_t p = line.find('|');
            if (p != string::npos) {
                string type = line.substr(0, p);
                double rate = atof(line.substr(p + 1).c_str());
                if (isValidRate(rate)) rates[type] = rate;
            }
        }
    }

    void initDefaults() {
        if (rates.find("Motorcycle") == rates.end()) rates["Motorcycle"] = 500;
        if (rates.find("Car") == rates.end()) rates["Car"] = 1000;
        // Truck has no default tariff — set via Update Parking Prices (menu 5)
    }

    void purgeInvalidRates() {
        for (map<string, double>::iterator it = rates.begin(); it != rates.end(); ) {
            if (!isValidRate(it->second))
                rates.erase(it++);
            else
                ++it;
        }
    }

    bool hasRate(string type) const {
        map<string, double>::const_iterator it = rates.find(type);
        return it != rates.end() && isValidRate(it->second);
    }

    double getRate(string type) const {
        map<string, double>::const_iterator it = rates.find(type);
        if (it == rates.end() || !isValidRate(it->second)) return -1;
        return it->second;
    }

    int findSlotIndex(string type) {
        for (size_t i = 0; i < slots.size(); i++)
            if (slots[i].getVehicleType() == type && !slots[i].isOccupied())
                return (int)i;
        return -1;
    }

public:
    ParkingManager() {
        initDefaults();
        loadData();
        initDefaults();
        purgeInvalidRates();
        logOperation("STARTUP", "System loaded from data/ folder");
    }

    // Task 1
    void addSlot() {
        printSectionGap();
        cout << "  --- ADD PARKING SLOT ---\n";
        printSectionGap();

        string id = readValidSlotId();

        for (size_t i = 0; i < slots.size(); i++) {
            if (slots[i].getSlotID() == formatSlotId(id)) {
                printSectionGap();
                cout << "  Slot ID already exists!\n";
                printSectionGap();
                return;
            }
        }

        string type = selectVehicleType();
        string zone = selectZone();

        slots.push_back(ParkingSlot(id, type, zone));
        saveSlots();
        logOperation("ADD_SLOT", "ID=" + id + " Type=" + type + " Zone=" + zone);

        printSectionGap();
        cout << "  Slot added successfully!\n\n";
        cout << "  ID   : " << id << "\n";
        cout << "  Type : " << type << "\n";
        cout << "  Zone : " << zone << "\n";
        printSectionGap();
    }

    // Task 2
    void registerEntry() {
        printSectionGap();
        cout << "  --- VEHICLE ENTRY ---\n";
        printSectionGap();

        string plate = readValidPlate();

        if (parkedVehicles.count(plate)) {
            printSectionGap();
            cout << "  Vehicle already parked!\n";
            printSectionGap();
            return;
        }

        string type = selectVehicleType();
        int index = findSlotIndex(type);
        if (index == -1) {
            printSectionGap();
            cout << "  No available " << type << " slot. Try again later.\n";
            printSectionGap();
            return;
        }

        slots[index].setOccupied(true);
        ParkingRecord r;
        r.plate = plate; r.type = type;
        r.slotID = slots[index].getSlotID();
        r.zone = slots[index].getZone();
        r.entryTime = time(NULL);
        parkedVehicles[plate] = r;
        saveSlots();
        saveParked();
        logOperation("ENTRY", "Plate=" + plate + " Type=" + type + " Slot=" + r.slotID + " Zone=" + r.zone);

        printSectionGap();
        cout << "  Vehicle parked successfully!\n\n";
        cout << "  Plate : " << plate << "\n";
        cout << "  Type  : " << type << "\n";
        cout << "  Slot  : " << r.slotID << "\n";
        cout << "  Zone  : " << r.zone << "\n";
        printSectionGap();
    }

    // Task 3 (exit)
    void registerExit() {
        printSectionGap();
        cout << "  --- VEHICLE EXIT ---\n";
        printSectionGap();

        string plate = readValidPlate();

        if (!parkedVehicles.count(plate)) {
            printSectionGap();
            cout << "  Vehicle not found!\n";
            printSectionGap();
            return;
        }

        ParkingRecord r = parkedVehicles[plate];

        if (!hasRate(r.type)) {
            printSectionGap();
            cout << "  No tariff set for " << r.type << "!\n";
            cout << "  Use menu 5 (Update Parking Prices) to set a rate first.\n";
            printSectionGap();
            return;
        }

        time_t exitTime = time(NULL);

        if (exitTime < r.entryTime) {
            printSectionGap();
            cout << "  Invalid entry time on record! Cannot bill this vehicle.\n";
            printSectionGap();
            return;
        }

        double minutes = difftime(exitTime, r.entryTime) / 60.0;
        int hours = (int)ceil(minutes / 60.0);
        if (hours < 1) hours = 1;
        if (!isValidBillingHours(hours)) {
            printSectionGap();
            cout << "  Billing period too long (max " << MAX_BILLING_HOURS
                 << " hours). Contact admin.\n";
            printSectionGap();
            return;
        }

        double rate = getRate(r.type);
        if (rate < 0) {
            printSectionGap();
            cout << "  Stored tariff for " << r.type << " is invalid!\n";
            cout << "  Use menu 5 (Update Parking Prices) to set a valid rate.\n";
            printSectionGap();
            return;
        }

        double fee = hours * rate;
        if (fee < 0 || fee != fee || fee > 1e12) {
            printSectionGap();
            cout << "  Fee calculation error! Check tariff and try again.\n";
            printSectionGap();
            return;
        }

        for (size_t i = 0; i < slots.size(); i++)
            if (slots[i].getSlotID() == r.slotID) slots[i].setOccupied(false);

        Transaction t;
        t.plate = r.plate; t.type = r.type; t.slotID = r.slotID; t.zone = r.zone;
        t.entryTime = r.entryTime; t.exitTime = exitTime;
        t.hours = hours; t.rateUsed = rate; t.fee = fee;
        history.push_back(t);
        parkedVehicles.erase(plate);
        saveSlots();
        saveParked();
        saveHistory();
        logOperation("EXIT", "Plate=" + r.plate + " Hours=" + to_string(hours)
            + " Fee=" + formatRwf(fee) + " RWF Slot=" + r.slotID + " freed");

        printSectionGap();
        cout << "  ===== PARKING RECEIPT =====\n\n";
        cout << "  Plate : " << r.plate << "\n";
        cout << "  Type  : " << r.type << "\n";
        cout << "  Zone  : " << r.zone << "\n";
        cout << "  Hours : " << hours << "\n";
        cout << "  Rate  : " << formatRwf(rate) << " RWF/hr\n";
        cout << "  Fee   : " << formatRwf(fee) << " RWF\n\n";
        cout << "  Slot " << r.slotID << " is now Available.\n";
        printSectionGap();
    }

    // Task 4 / 5
    void updateRates() {
        printSectionGap();
        cout << "  --- UPDATE PARKING PRICES ---\n";
        printSectionGap();

        string type = selectVehicleType();

        purgeInvalidRates();

        printSectionGap();
        double currentRate = getRate(type);
        if (currentRate >= 0)
            cout << "  Current rate: " << formatRwf(currentRate) << " RWF/hr\n\n";
        else
            cout << "  Current rate: Not set (no default for " << type << ")\n\n";

        double newRate = readValidRate();
        rates[type] = newRate;
        saveRates();
        logOperation("UPDATE_RATE", "Type=" + type + " NewRate=" + formatRwf(newRate) + " RWF/hr");

        printSectionGap();
        cout << "  Price updated for " << type << "!\n";
        cout << "  New rate: " << formatRwf(newRate) << " RWF/hr\n";
        cout << "  (Past history fees are unchanged.)\n";
        printSectionGap();
    }

    void showRates() {
        purgeInvalidRates();
        logOperation("VIEW_RATES", "User viewed parking prices");

        printSectionGap();
        cout << "  --- CURRENT PARKING PRICES ---\n\n";

        double motoRate = getRate("Motorcycle");
        double carRate = getRate("Car");
        double truckRate = getRate("Truck");

        cout << "  1. Motorcycle : "
             << (motoRate >= 0 ? formatRwf(motoRate) + " RWF/hr" : "Invalid — use menu 5")
             << "\n";
        cout << "  2. Car        : "
             << (carRate >= 0 ? formatRwf(carRate) + " RWF/hr" : "Invalid — use menu 5")
             << "\n";
        if (truckRate >= 0)
            cout << "  3. Truck      : " << formatRwf(truckRate) << " RWF/hr\n";
        else
            cout << "  3. Truck      : Not set — use menu 5 to add tariff\n";
        printSectionGap();
    }

    void showAvailableSlots() {
        logOperation("VIEW_AVAILABLE", "User viewed available slots report");
        printSectionGap();
        cout << "  --- AVAILABLE SLOTS ---\n\n";
        bool found = false;
        for (size_t i = 0; i < slots.size(); i++) {
            if (!slots[i].isOccupied()) {
                found = true;
                cout << "  " << slots[i].getSlotID() << " | "
                     << slots[i].getVehicleType() << " | "
                     << slots[i].getZone() << "\n";
            }
        }
        if (!found) cout << "  No available slots.\n";
        printSectionGap();
    }

    void showAllSlots() {
        logOperation("VIEW_ALL_SLOTS", "User viewed all slots report");
        printSectionGap();
        cout << "  --- ALL SLOTS ---\n\n";
        if (slots.empty()) {
            cout << "  No slots yet. Use menu 1.\n";
            printSectionGap();
            return;
        }
        for (size_t i = 0; i < slots.size(); i++)
            cout << "  " << slots[i].getSlotID() << " | "
                 << slots[i].getVehicleType() << " | "
                 << slots[i].getZone() << " | "
                 << (slots[i].isOccupied() ? "Occupied" : "Available") << "\n";
        printSectionGap();
    }

    void showParkedVehicles() {
        logOperation("VIEW_PARKED", "User viewed parked vehicles report");
        printSectionGap();
        cout << "  --- PARKED VEHICLES ---\n\n";
        if (parkedVehicles.empty()) {
            cout << "  None parked.\n";
            printSectionGap();
            return;
        }
        for (map<string, ParkingRecord>::iterator it = parkedVehicles.begin();
             it != parkedVehicles.end(); ++it)
            cout << "  " << it->second.plate << " | "
                 << it->second.type << " | "
                 << it->second.slotID << " | "
                 << it->second.zone << "\n";
        printSectionGap();
    }

    void showHistory() {
        logOperation("VIEW_HISTORY", "User viewed parking history");
        printSectionGap();
        cout << "  --- PARKING HISTORY ---\n\n";
        if (history.empty()) {
            cout << "  No history yet.\n";
            printSectionGap();
            return;
        }
        cout << left << setw(10) << "Plate" << setw(12) << "Type"
             << setw(8) << "Slot" << setw(6) << "Hrs" << "Fee\n";
        cout << string(46, '-') << "\n";
        for (size_t i = 0; i < history.size(); i++)
            cout << left << setw(10) << history[i].plate
                 << setw(12) << history[i].type
                 << setw(8) << history[i].slotID
                 << setw(6) << history[i].hours
                 << formatRwf(history[i].fee) << " RWF\n";
        printSectionGap();
    }

    void showRevenue() {
        double total = 0;
        for (size_t i = 0; i < history.size(); i++) total += history[i].fee;
        logOperation("VIEW_REVENUE", "Total=" + formatRwf(total) + " RWF Txns=" + to_string(history.size()));

        printSectionGap();
        cout << "  --- REVENUE REPORT ---\n\n";
        cout << "  Total Revenue  : " << formatRwf(total) << " RWF\n";
        cout << "  Transactions   : " << history.size() << "\n";
        printSectionGap();
    }

    void searchVehicle() {
        printSectionGap();
        cout << "  --- SEARCH VEHICLE ---\n";
        printSectionGap();

        string plate = readValidPlate();

        printSectionGap();
        if (parkedVehicles.count(plate)) {
            ParkingRecord& r = parkedVehicles[plate];
            logOperation("SEARCH", "Plate=" + plate + " Status=PARKED Slot=" + r.slotID);
            cout << "  Status : PARKED\n";
            cout << "  Slot   : " << r.slotID << "\n";
            cout << "  Type   : " << r.type << "\n";
            cout << "  Zone   : " << r.zone << "\n";
            printSectionGap();
            return;
        }
        for (int i = (int)history.size() - 1; i >= 0; i--)
            if (history[i].plate == plate) {
                logOperation("SEARCH", "Plate=" + plate + " Status=EXITED Fee=" + formatRwf(history[i].fee));
                cout << "  Status : EXITED\n";
                cout << "  Fee    : " << formatRwf(history[i].fee) << " RWF\n";
                cout << "  Hours  : " << history[i].hours << "\n";
                printSectionGap();
                return;
            }
        logOperation("SEARCH", "Plate=" + plate + " Status=NOT_FOUND");
        cout << "  Not found.\n";
        printSectionGap();
    }

    void shutdown() {
        saveAll();
        logOperation("SHUTDOWN", "All data saved to data/ folder");
    }
};

void showWelcome() {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char dateStr[32], timeStr[32];
    strftime(dateStr, sizeof(dateStr), "%d %B %Y", t);
    strftime(timeStr, sizeof(timeStr), "%H:%M", t);

    cout << "\n";
    cout << "  +===================================================================================+\n";
    cout << "  ||                                                                                 ||\n";
    cout << "  ||          **SMART PARKING MANAGEMENT SYSTEM  **                                  ||\n";
    cout << "  ||             Kigali City Parking Solution                                        ||\n";
    cout << "  ||              Developer: Aurore                                                  ||\n";
    cout << "  +----------------------------------------------------------------------------------+\n";
    cout << "  (.) Date: " << left << setw(54) << dateStr << "\n";
    cout << "  (.) Time: " << left << setw(54) << timeStr << "\n";
    cout << "\n\n";
    cout << "  +----------------------------------------------------------------------------------+\n";
    cout << "  |                      HOW TO USE                                                  |\n";
    cout << "  +----------------------------------------------------------------------------------+\n";
    cout << "  |  [1] Type a MENU number (0-11) and press Enter                                   |\n";
    cout << "  |  [2] For lists below, type the NUMBER only:                                      |\n";
    cout << "  |        Vehicle -> 1.Motorcycle  2.Car  3.Truck                                 |\n";
    cout << "  |        Zone    -> 1.Zone A  2.Zone B  3.Zone C                                  |\n";
    cout << "  |  [3] Plate format: RAB123A  (RA + letter + 3 digits + letter)                    |\n";
    cout << "  |      Examples: RAB123A | RAE456B | RAI789C  (NO spaces)                          |\n";
    cout << "  |  [4] Default rates: Motorcycle 500 | Car 1000 RWF/hour                            |\n";
    cout << "  |  [5] Billing: partial hours = full hour (15 min = 1 hour)                        |\n";
    cout << "  |  [6] All data auto-saves to the data/ folder (.txt files)                        |\n";
    cout << "  +----------------------------------------------------------------------------------+\n";
    cout << "  |  TIP: Add slots first (1), then entry (2), then exit (3)                         |\n";
    cout << "\n  >> Press Enter to open Main Menu...";
    cin.ignore(10000, '\n');
    cin.get();
}

void showMenu() {
    cout << "\n\n";
    cout << "  +---------------------- MAIN MENU ----------------------+\n";
    cout << "    1.  Configure Parking Slot                            \n";
    cout << "    2.  Register Vehicle Entry                          \n";
    cout << "    3.  Register Vehicle Exit                           \n";
    cout << "    4.  View Parking Prices                             \n";
    cout << "    5.  Update Parking Prices                           \n";
    cout << "    6.  Available Slots Report                          \n";
    cout << "    7.  View All Slots                                  \n";
    cout << "    8.  Parked Vehicles Report                        \n";
    cout << "    9.  Parking History Report                          \n";
    cout << "    10. Revenue Report                                  \n";
    cout << "    11. Search Vehicle by Plate                         \n";
    cout << "    0.  Exit Program                                    \n";
    cout << "  +-------------------------------------------------------+\n";
    cout << "  | Plate: RAB123A  |  Vehicle: 1,2,3  |  Zone: 1,2,3   |\n";
    cout << "  +-------------------------------------------------------+\n";
    cout << "\n";
}

int main() {
    showWelcome();
    ParkingManager manager;

    while (true) {
        showMenu();
        int choice = getNumberChoice("  Enter choice (0-11): ", 0, 11);

        switch (choice) {
            case 1:  manager.addSlot(); break;
            case 2:  manager.registerEntry(); break;
            case 3:  manager.registerExit(); break;
            case 4:  manager.showRates(); break;
            case 5:  manager.updateRates(); break;
            case 6:  manager.showAvailableSlots(); break;
            case 7:  manager.showAllSlots(); break;
            case 8:  manager.showParkedVehicles(); break;
            case 9:  manager.showHistory(); break;
            case 10: manager.showRevenue(); break;
            case 11: manager.searchVehicle(); break;
            case 0:
                manager.shutdown();
                printSectionGap();
                cout << "  Thank you! All data saved in data/ folder.\n";
                printSectionGap();
                return 0;
        }
    }
    return 0;
}
