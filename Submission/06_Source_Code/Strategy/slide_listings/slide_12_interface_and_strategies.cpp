// 1. The Strategy Interface
class AttackBehavior {
public:
    virtual ~AttackBehavior() = default;
    virtual void attack() const = 0;
};

// 2. Concrete Strategies
class MeleeAttack : public AttackBehavior {
public:
    void attack() const override {
        std::cout << "[Melee] Boss swings a giant sword for heavy damage!\n";
    }
};

class RangedAttack : public AttackBehavior {
public:
    void attack() const override {
        std::cout << "[Ranged] Boss fires a volley of arrows from a distance!\n";
    }
};

class MagicAttack : public AttackBehavior {
public:
    void attack() const override {
        std::cout << "[Magic] Boss casts a fireball to bypass the physical shield!\n";
    }
};
