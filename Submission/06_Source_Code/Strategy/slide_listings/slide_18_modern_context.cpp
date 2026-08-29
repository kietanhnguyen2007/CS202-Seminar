using AttackBehavior = std::variant<MeleeAttack, RangedAttack, MagicAttack>;

class Boss {
private:
    // Data is stored by value with the other Boss attributes
    AttackBehavior attackBehavior;

public:
    // Initialize the Boss with a default strategy
    explicit Boss(AttackBehavior initialBehavior)
        : attackBehavior(std::move(initialBehavior)) {}

    // Change strategy at runtime
    void setAttackBehavior(AttackBehavior newBehavior) {
        attackBehavior = std::move(newBehavior);
        std::cout << ">> Boss changed attack strategy! <<\n";
    }

    // Execute the selected strategy
    void performAttack() const {
        std::visit([](const auto& behavior) {
            behavior.attack();
        }, attackBehavior);
    }
};
