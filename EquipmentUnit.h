#pragma once
#include <memory>
#include <stdexcept>
#include <string>

class LedgerException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class EquipmentUnit {
    std::string id, name, location, borrower;
public:
    EquipmentUnit(std::string id, std::string name, std::string location,
                  std::string borrower = "");
    virtual ~EquipmentUnit() = default;
    virtual std::string type() const = 0;
    const std::string& getId() const { return id; }
    void checkOut(const std::string& person);
    void checkIn();
    void display() const;
    void save(std::ostream& out) const;
};

class Instrument : public EquipmentUnit {
public:
    using EquipmentUnit::EquipmentUnit;
    std::string type() const override { return "Instrument"; }
};

class Machine : public EquipmentUnit {
public:
    using EquipmentUnit::EquipmentUnit;
    std::string type() const override { return "Machine"; }
};
