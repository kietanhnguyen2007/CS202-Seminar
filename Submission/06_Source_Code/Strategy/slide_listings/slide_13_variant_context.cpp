// 2. Define a Variant to replace the Interface
using AttackBehavior = std::variant<MeleeAttack, RangedAttack, MagicAttack>;

// 3. Context class (Boss) using std::variant
class Boss {
private:
    AttackBehavior attackBehavior;

public:
    Boss(AttackBehavior behavior) : attackBehavior(behavior) {}

    // Change behavior by value without using std::unique_ptr
    void setAttackBehavior(AttackBehavior newBehavior) {
        attackBehavior = newBehavior;
    }

    void performAttack() const {
        // Use std::visit and a generic lambda to call attack()
        std::visit([](const auto& behavior) {
            behavior.attack();
        }, attackBehavior);
    }
};
