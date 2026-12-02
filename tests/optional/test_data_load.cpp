#include "Library.h"
#include <cassert>
int main() {
    Library lib;
    assert(lib.load("data"));
    assert(lib.getDocuments().getSize() == 22);
    assert(lib.getReaders().getSize() == 10);
    assert(lib.findBranch("BR01") != nullptr);
    assert(lib.getDocuments().find("B001")->getAvailable() == 2);
}
