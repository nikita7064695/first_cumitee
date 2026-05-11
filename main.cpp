#include <iostream>
#include <string>
#include <map>
#include <set>
#include <iomanip>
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
    void AddEvent(const Date& date, const string& event) {
        storage[date].insert(event);
    };
    bool DeleteEvent(const Date& date, const string& event) {
        if (storage.find(date) != storage.end()) {
            auto it = storage.find(date);
            if (it->second.find(event) != it->second.end()) {
                it->second.erase(event);
                return true;
            }
        }
        return false;
    };
    int DeleteDate(const Date& date) {
        int deletedEventsAmount;
        if (storage.find(date) != storage.end()) {
            auto it = storage.find(date);
            deletedEventsAmount = it->second.size();
            storage.erase(it);
            return deletedEventsAmount;
        }
        return 0;
    };
    void Find(const Date& date) const {
        auto it = storage.find(date);
        if (it != storage.end()) {
            for (const string& event : it->second) {
                cout << event << "\n";
            }
        }
    };
    void Print() const {
        for (const auto& item : storage) {
            for (const string& event : item.second) {
                cout << setfill('0') << setw(4) << item.first.GetYear() << "-"
                << setfill('0') << setw(2) << item.first.GetMonth() << "-"
                << setfill('0') << setw(2) << item.first.GetDay() << " "
                << event << "\n";
            }
        }
    };
private:
    map<Date, set<string>> storage;
};

int main() {
    Database db;
    string command;
    while (getline(cin, command)) {

    };
    return 0;
}