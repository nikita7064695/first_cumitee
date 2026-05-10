#include <iostream>
#include <string>
using namespace std;
class Date {
public:
    int GetYear() const { return year; };
    int GetMonth() const{ return month; };
    int GetDay() const { return day; };
    Date(int event_y, int event_m, int event_d) {
        year = event_y;
        month = event_m;
        day = event_d;
    };
private:
    int year;
    int month;
    int day;
};
bool operator<(const Date& lhs, const Date& rhs) {
    if (lhs.GetYear() != rhs.GetYear()) {
        return lhs.GetYear() < rhs.GetYear();
    }
    if (lhs.GetMonth() != rhs.GetMonth()) {
        return lhs.GetMonth() < rhs.GetMonth();
    }
    return lhs.GetDay() < rhs.GetDay();
}
class Database {
public:
    void AddEvent(const Date& date, const string& event);
    bool DeleteEvent(const Date& date, const string& event);
    int DeleteDate(const Date& date);
    //Find(const Date& date) const;
    void Print() const;
};

int main() {
    Database db;
    string command;
    while (getline(cin, command)) {

    };
    return 0;
}