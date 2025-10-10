#include "Garfield/Exceptions.hh"

int myfunction() { throw Garfield::Exception("FFF"); }

int main() { myfunction(); }