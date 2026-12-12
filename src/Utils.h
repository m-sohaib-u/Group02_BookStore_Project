#ifndef UTILS_H
#define UTILS_H
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> split(const string &value, char delimiter);
string todayISO();
bool isWithinLastDays(const string &date, int days);
string readLine(const string &prompt);

// A function template: repeatedly reads and validates a numeric value.
template <typename T>
T readNumber(const string &prompt, T minimum, T maximum)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        istringstream input(line);
        T value{};
        char extra{};
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum)
        {
            return value;
        }
        cout << "Invalid entry. Please enter a value from " << minimum
             << " to " << maximum << ".\n";
    }
}

// Generic STL helper written for this project.
template <typename Container, typename Predicate>
auto findMatching(Container &values, Predicate predicate) -> decltype(find_if(values.begin(), values.end(), predicate))
{
    return find_if(values.begin(), values.end(), predicate);
}
#endif
