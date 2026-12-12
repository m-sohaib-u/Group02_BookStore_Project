#include "Utils.h"
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

vector<string> split(const string &value, char delimiter)
{
    vector<string> parts;
    stringstream stream(value);
    string part;
    while (getline(stream, part, delimiter))
        parts.push_back(part);
    if (!value.empty() && value.back() == delimiter)
        parts.emplace_back();
    return parts;
}

string todayISO()
{
    const time_t now = time(nullptr);
    tm local{};
#if defined(_WIN32)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    ostringstream out;
    out << put_time(&local, "%Y-%m-%d");
    return out.str();
}

bool isWithinLastDays(const string &date, int days)
{
    if (date.size() != 10 || days < 0)
        return false;
    tm parsed{};
    istringstream in(date);
    in >> get_time(&parsed, "%Y-%m-%d");
    if (in.fail())
        return false;
    parsed.tm_hour = 12;
    const time_t eventTime = mktime(&parsed);
    const time_t now = time(nullptr);
    const double age = difftime(now, eventTime) / (60.0 * 60.0 * 24.0);
    return age >= -1.0 && age <= static_cast<double>(days);
}

string readLine(const string &prompt)
{
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}
