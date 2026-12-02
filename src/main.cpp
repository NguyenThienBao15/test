
#include "Library.h"
#include "Menu.h"
#include "TableFormat.h"

#include <iostream>

int main(int argc, char **argv) {
    tbl::setColorEnabled(true);
    Library lib;
    if (argc > 1) {
        lib.load(argv[1]);
    }
    Menu menu(lib, std::cin, std::cout);
    menu.run();
    return 0;
}
