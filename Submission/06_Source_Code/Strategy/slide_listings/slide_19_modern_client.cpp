int main() {
    std::cout << "--- BATTLE START ---\n";

    // Initialize Boss with melee attack
    Boss finalBoss(MeleeAttack{});
    finalBoss.performAttack();
    // Output: [Melee] Boss swings a giant sword...

    std::cout << "\n*Player runs far away*\n";

    // Change to ranged strategy at runtime
    finalBoss.setAttackBehavior(RangedAttack{});
    finalBoss.performAttack();
    // Output: [Ranged] Boss fires a volley of arrows...

    std::cout << "\n*Player hides behind a physical shield*\n";

    // Change to magic strategy at runtime
    finalBoss.setAttackBehavior(MagicAttack{});
    finalBoss.performAttack();
    // Output: [Magic] Boss casts a fireball...

    std::cout << "\n--- BATTLE END ---\n";

    return 0;
}
