
#include "AddressMap.h"
#include <iostream>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: acqua <address_map> <field>\n";
        return 1;
    }

    AddressMap map = ParseAddressMap(argv[1]);

    map.Print();

    return 0;
}
