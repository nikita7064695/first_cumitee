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
Date ParseDate(const string& date_str) {
    size_t first_dephis = date_str.find('-');
    size_t second_dephis = date_str.find('-', first_dephis + 1);
    if (first_dephis == string::npos) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    if (second_dephis == string::npos) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    if (first_dephis == 0) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    if (second_dephis == first_dephis + 1) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    if (second_dephis == date_str.length() - 1) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    if (date_str.find('-', second_dephis + 1) != string::npos) {
        throw invalid_argument("Wrong date format: " + date_str);
    }
    size_t pos;
    int year = std::stoi(date_str.substr(0, first_dephis), &pos);
    if (pos != date_str.substr(0, first_dephis).length())
        throw invalid_argument("Wrong date format: " + date_str);
    int month = std::stoi(date_str.substr(first_dephis + 1, second_dephis - first_dephis - 1), &pos);
    if (pos != date_str.substr(first_dephis + 1, second_dephis - first_dephis - 1).length())
        throw invalid_argument("Wrong date format: " + date_str);
    int day = std::stoi(date_str.substr(second_dephis + 1), &pos);
    if (pos != date_str.substr(second_dephis + 1).length())
        throw invalid_argument("Wrong date format: " + date_str);
    if (month < 1 || month > 12) {
        throw invalid_argument("Month value is invalid: " + to_string(month));
    }
    else if (day < 1 || day > 31) {
        throw invalid_argument("Day value is invalid: " + to_string(day));
    }
    return Date(year, month, day);
};
pair<string, string> splitDateEvent(const string& args) {
    size_t spaceInArgs = args.find(' ');
    if (spaceInArgs == string::npos)
        throw invalid_argument("Wrong argument format: " + args);
    string date = args.substr(0, spaceInArgs);
    string event = args.substr(spaceInArgs + 1);
    return pair<string, string>(date, event);
}

int main() {
    Database db;
    string command;
    while (getline(cin, command)) {
        try {
            if (command.empty())
                continue;
            size_t space = command.find(' ');
            string cmd = command.substr(0, space);
            string args = (space == string::npos) ? "" : command.substr(space + 1);
            if (cmd == "Print")
                db.Print();
            else if (cmd == "Add") {
                if (!args.empty()) {
                    auto record = splitDateEvent(args);
                    db.AddEvent(ParseDate(record.first), record.second);
                }
            }
            else if (cmd == "Del") {
                if (args.find(' ') != string::npos) {
                    auto record = splitDateEvent(args);
                    if (db.DeleteEvent(ParseDate(record.first), record.second)) {
                        cout << "Deleted successfully" << endl;
                    }
                    else
                    {
                        cout << "Event not found" << endl;
                    }
                }
                else {
                    int N = db.DeleteDate(ParseDate(args));
                    cout << "Deleted " << to_string(N) << " events" << endl;
                }
            }
            else if (cmd == "Find") {
                db.Find(ParseDate(args));
            }
            else {
                cout << "Unknown command: " <<cmd << endl;
                return 1;
            }
        }
        catch (const invalid_argument& e) {
            cout << e.what() << endl;
            return 1;
        }
    }
    return 0;
}