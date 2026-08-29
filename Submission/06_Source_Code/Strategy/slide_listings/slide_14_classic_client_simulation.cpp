// 4. Client Code (Simulation)
int main() {
    std::cout << "--- Boss Fight Starts ---\n";
    // Boss starts with Melee Attack
    Boss gromak(std::make_unique<MeleeAttack>());
    gromak.performAttack();

    std::cout << "\n*Player runs far away*\n";
    gromak.setAttackBehavior(std::make_unique<RangedAttack>());
    gromak.performAttack();

    std::cout << "\n*Player raises a physical shield*\n";
    gromak.setAttackBehavior(std::make_unique<MagicAttack>());
    gromak.performAttack();

    return 0;
}
