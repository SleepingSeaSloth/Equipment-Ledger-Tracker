#include "EquipmentUnit.h"
#include <iomanip>
#include <iostream>
using namespace std;

EquipmentUnit::EquipmentUnit(string id, string name, string location, string borrower)
    : id(id), name(name), location(location), borrower(borrower) {
    if (id.empty() || name.empty() || location.empty())
        throw LedgerException("ID, name and location are required.");
}

void EquipmentUnit::checkOut(const string& person) {
    if (!borrower.empty()) throw LedgerException("Already checked out to " + borrower);
    if (person.empty()) throw LedgerException("Enter a borrower.");
    borrower = person;
}

void EquipmentUnit::checkIn() {
    if (borrower.empty()) throw LedgerException("Already checked in.");
    borrower.clear();
}

void EquipmentUnit::display() const {
    cout << id << " | " << name << " (" << type() << ") | " << location << " | "
         << (borrower.empty() ? "Available" : "Checked out to " + borrower) << '\n';
}

void EquipmentUnit::save(ostream& out) const {
    out << type() << ' ' << quoted(id) << ' ' << quoted(name) << ' '
        << quoted(location) << ' ' << quoted(borrower) << '\n';
}
