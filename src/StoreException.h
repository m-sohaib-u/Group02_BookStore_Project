#ifndef STORE_EXCEPTION_H
#define STORE_EXCEPTION_H
#include <exception>
#include <string>

using namespace std;

// Custom exception used for validation, lookup, and persistence errors.
class StoreException : public exception
{
private:
    string message_;

public:
    explicit StoreException(const string &message);
    const char *what() const noexcept override;
};
#endif
