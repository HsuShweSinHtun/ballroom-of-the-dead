// Weapon.h - one weapon with damage and durability
#ifndef WEAPON_H
#define WEAPON_H

#include <string>

class Weapon {
private:
    std::string name;
    int damage;
    int durability;
    int maxDurability;
    int price;

public:
    Weapon();
    Weapon(const std::string& name, int damage, int durability, int price);

    std::string getName() const { return name; }
    int getDamage() const { return damage; }
    int getDurability() const { return durability; }
    int getMaxDurability() const { return maxDurability; }
    int getPrice() const { return price; }

    int use();                    // uses the weapon once, returns its damage
    bool isBroken() const;
    bool needsRepair() const;
    void repair();

    std::string toCatalogString() const;  // name|damage|durability|price (weapons.txt)
    std::string toSaveString() const;     // name,damage,durability,max,price (players.txt)
    static bool fromSaveString(const std::string& text, Weapon& out);
};

#endif
