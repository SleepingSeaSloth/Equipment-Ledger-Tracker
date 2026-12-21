/*
John Bryan Bendana
CS - 211-1
*/
#include "EquipmentUnit.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

const string fileName = "inventory.txt";
using Inventory = vector<unique_ptr<EquipmentUnit>>;

EquipmentUnit* findUnit(const Inventory& items, const string& id) {
    for (const auto& item : items)
        if (item->getId() == id) return item.get();
    return nullptr;
}

void add(Inventory& items, string type, string id, string name, string location, string borrower = "") {
    if (findUnit(items, id)) throw LedgerException("That ID already exists.");
    if (type == "Instrument") items.push_back(make_unique<Instrument>(id, name, location, borrower));
    else if (type == "Machine") items.push_back(make_unique<Machine>(id, name, location, borrower));
    else throw LedgerException("Unknown equipment type.");
}

Inventory load() {
    Inventory items;
    // Read the older ledger only until the first simplified inventory is saved.
    bool legacy = !filesystem::exists(fileName);
    if (legacy && !filesystem::exists("ledger.txt")) return items;
    ifstream file(legacy ? "ledger.txt" : fileName);
    if (!file) throw LedgerException("Cannot open inventory.");
    string line;
    while (getline(file, line)) {
        istringstream row(line);
        string type, id, name, location, borrower;
        row >> type >> quoted(id) >> quoted(name) >> quoted(location);
        if (legacy) {
            string unused;
            int fields = type == "Machine" ? 7 : 4;
            for (int i = 0; i < fields; ++i) row >> unused;
        }
        if (!(row >> quoted(borrower))) throw LedgerException("Invalid inventory record.");
        add(items, type, id, name, location, borrower);
    }
    if (file.bad()) throw LedgerException("Cannot read inventory.");
    return items;
}

void save(const Inventory& items) {
    ofstream file(fileName + ".tmp");
    for (const auto& item : items) item->save(file);
    file.close();
    if (!file) throw runtime_error("Save failed. Original inventory preserved.");
    filesystem::rename(fileName + ".tmp", fileName);
}

string ask(const string& prompt) {
    cout << prompt << ": ";
    string text;
    if (!getline(cin, text)) return "";
    auto start = text.find_first_not_of(" \t\r");
    if (start == string::npos) throw LedgerException("A value is required.");
    return text.substr(start, text.find_last_not_of(" \t\r") - start + 1);
}

int main() {
    try {
        auto items = load();
        while (cin) {
            cout << "\nBENCHLOG | Lab equipment\n1 Add equipment\n2 Inventory\n"
                    "3 Check out\n4 Check in\n0 Exit\n";
            try {
                string choice = ask("Choice");
                if (!cin || choice == "0") break;
                if (choice == "2") {
                    if (items.empty()) cout << "No equipment yet.\n";
                    for (const auto& item : items) item->display();
                    continue;
                }
                if (choice == "1") {
                    string id = ask("Equipment ID");
                    if (findUnit(items, id)) throw LedgerException("That ID already exists.");
                    string type = ask("1 Instrument or 2 Machine");
                    if (type != "1" && type != "2") throw LedgerException("Choose 1 or 2.");
                    string name = ask("Name");
                    string location = ask("Location");
                    add(items, type == "1" ? "Instrument" : "Machine", id, name, location);
                } else if (choice == "3" || choice == "4") {
                    auto* item = findUnit(items, ask("Equipment ID"));
                    if (!item) throw LedgerException("Equipment ID not found.");
                    if (choice == "3") item->checkOut(ask("Borrower"));
                    else item->checkIn();
                } else throw LedgerException("Choose 0 through 4.");
                save(items);
                cout << "Inventory saved.\n";
            } catch (const LedgerException& error) {
                cout << error.what() << '\n';
            }
        }
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
