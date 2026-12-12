#include "StoreException.h"
using namespace std;

StoreException::StoreException(const string &message) : message_(message) {}
const char *StoreException::what() const noexcept { return message_.c_str(); }
