#include <sstream>
#include "..\include\intFuncs.h"

int intCmp(int a, int b) {
    if (a == b) return 0;
    if (a < b) return -1;
    return 1;
}

int countReduce(int initial, int x) {return ++initial;}

std::string intToString(int x) {
    std::ostringstream out;
    out << x;
    return out.str();
}

int intFromString(std::string str) {
    std::istringstream in(str);
    int x;
    in >> x;
    return x;
}
