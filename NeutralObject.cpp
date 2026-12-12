#include "NeutralObject.h"
#include "Base.h" 
#include <sstream>

void ResourceStrategy::apply(Unit& unit) {
    cout << "(Strategy) Ресурсы, собранные юнитом " << unit.getId() << endl;
    if (base) {
        base->addResources(50);
        cout << "(Strategy) Ресурсы базы увеличены на 50. Теперь: " << base->getResources() << endl;
    }
}

bool NeutralObject::parseType(const std::string& input, std::string& outName) {
    if (input == "chest" || input == "trap" || input == "altar" || input == "energy") {
        outName = input;
        return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << "NeutralObject[Type=" << obj.getName() << "]";
    return os;
}