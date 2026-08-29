// 1. Concrete Strategies
// No base class and no virtual functions
struct MeleeAttack {
    void attack() const {
        std::cout << "[Melee] Boss swings a giant sword for heavy damage!\n";
    }
};

struct RangedAttack {
    void attack() const {
        std::cout << "[Ranged] Boss fires a volley of arrows from a distance!\n";
    }
};

struct MagicAttack {
    void attack() const {
        std::cout << "[Magic] Boss casts a fireball to bypass the physical shield!\n";
    }
};
