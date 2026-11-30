// Inventory.h - the weapons and medkits the player is carrying
#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <vector>
#include "items/Weapon.h"

class Inventory {
private:
    std::vector<Weapon> weapons;
    int medkits;

public:
    Inventory();

    void clear();
    void addWeapon(const Weapon& weapon);
    bool hasWeapon(const std::string& name) const;
    Weapon* getWeapon(int index);
    int getWeaponCount() const { return static_cast<int>(weapons.size()); }
    int getUsableWeaponCount() const;

    int getMedkits() const { return medkits; }
    void addMedkits(int amount) { medkits += amount; }
    bool useMedkit();

    std::string toSaveString() const;
    void loadFromSaveString(const std::string& text, int medkitCount);
};

#endif
