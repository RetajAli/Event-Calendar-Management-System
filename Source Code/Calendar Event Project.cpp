#include <iostream>
#include <string>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;
using namespace chrono;

class DateTime {
private:
    tm timeStruct;

public:
    DateTime() {
        time_t now = system_clock::to_time_t(system_clock::now());
        timeStruct = *localtime(&now);
        timeStruct.tm_isdst = -1;
        mktime(&timeStruct);
    }

    DateTime(int year, int month, int day, int hour = 0, int minute = 0) {
        timeStruct = tm();
        timeStruct.tm_year = year - 1900;
        timeStruct.tm_mon = month - 1;
        timeStruct.tm_mday = day;
        timeStruct.tm_hour = hour;
        timeStruct.tm_min = minute;
        timeStruct.tm_sec = 0;
        timeStruct.tm_isdst = -1;
        mktime(&timeStruct);
    }

    time_t toTimeT() const {
        tm temp = timeStruct;
        return mktime(&temp);
    }

    // Comparison operators
    bool operator<(const DateTime& other) const {
        return difftime(this->toTimeT(), other.toTimeT()) < 0;
    }

    bool operator<=(const DateTime& other) const {
        return difftime(this->toTimeT(), other.toTimeT()) <= 0;
    }

    bool operator>(const DateTime& other) const {
        return difftime(this->toTimeT(), other.toTimeT()) > 0;
    }

    bool operator>=(const DateTime& other) const {
        return difftime(this->toTimeT(), other.toTimeT()) >= 0;
    }

    bool operator==(const DateTime& other) const {
        return difftime(this->toTimeT(), other.toTimeT()) == 0;
    }

    bool operator!=(const DateTime& other) const {
        return !(*this == other);
    }

    DateTime operator+(int minutes) const {
        DateTime result = *this;
        result.timeStruct.tm_min += minutes;
        mktime(&result.timeStruct);
        return result;
    }

    bool isConflict(const DateTime& other, int durationMinutes) const {
        DateTime thisEnd = *this + durationMinutes;
        DateTime otherEnd = other + durationMinutes;
        return !(thisEnd <= other || *this >= otherEnd);
    }

    string toString() const {
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &timeStruct);
        return string(buffer);
    }

    bool isToday() const {
        time_t now = system_clock::to_time_t(system_clock::now());
        tm today = *localtime(&now);
        return timeStruct.tm_year == today.tm_year &&
               timeStruct.tm_mon == today.tm_mon &&
               timeStruct.tm_mday == today.tm_mday;
    }

    bool isUpcoming(int minutes = 30) const {
        time_t eventTime = toTimeT();
        time_t now = system_clock::to_time_t(system_clock::now());
        double diff = difftime(eventTime, now);
        return diff > 0 && diff <= minutes * 60;
    }
};

class Event {
private:
    string title;
    string description;
    DateTime startTime;
    int duration;

public:
    Event(const string& title, const string& description, const DateTime& startTime, int duration)
        : title(title), description(description), startTime(startTime), duration(duration) {}

    const DateTime& getStartTime() const { return startTime; }
    int getDuration() const { return duration; }
    const string& getTitle() const { return title; }
    const string& getDescription() const { return description; }

    bool isConflict(const Event& other) const {
        return startTime.isConflict(other.startTime, duration);
    }

    void display() const {
        cout << "Title: " << title << endl;
        cout << "Description: " << description << endl;
        cout << "Time: " << startTime.toString() << endl;
        cout << "Duration: " << duration << " minutes" << endl;
        cout << "----------------------------------" << endl;
    }

    bool isUpcoming() const {
        return startTime.isUpcoming();
    }

    bool isToday() const {
        return startTime.isToday();
    }
};

class EventNode {
public:
    Event event;
    EventNode* left;
    EventNode* right;

    EventNode(const Event& ev) : event(ev), left(nullptr), right(nullptr) {}
};

class EventCalendar {
private:
    EventNode* root;

    EventNode* insert(EventNode* node, const Event& event, bool& success) {
        if (node == nullptr) {
            success = true;
            return new EventNode(event);
        }

        if (event.getStartTime() < node->event.getStartTime()) {
            node->left = insert(node->left, event, success);
        }
        else if (event.getStartTime() > node->event.getStartTime()) {
            node->right = insert(node->right, event, success);
        }
        else {
            success = false;
            return node;
        }

        return node;
    }

    EventNode* findMin(EventNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    EventNode* remove(EventNode* node, const DateTime& dt, bool& found) {
        if (node == nullptr) {
            found = false;
            return nullptr;
        }

        if (dt < node->event.getStartTime()) {
            node->left = remove(node->left, dt, found);
        }
        else if (dt > node->event.getStartTime()) {
            node->right = remove(node->right, dt, found);
        }
        else {
            found = true;
            if (node->left == nullptr) {
                EventNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                EventNode* temp = node->left;
                delete node;
                return temp;
            }

            EventNode* temp = findMin(node->right);
            node->event = temp->event;
            node->right = remove(node->right, temp->event.getStartTime(), found);
        }
        return node;
    }

    void inOrderTraversal(EventNode* node, vector<Event>& events) const {
        if (node == nullptr) return;
        inOrderTraversal(node->left, events);
        events.push_back(node->event);
        inOrderTraversal(node->right, events);
    }

    void checkConflicts(EventNode* node, const Event& newEvent, vector<Event>& conflicts) const {
        if (node == nullptr) return;

        if (node->event.isConflict(newEvent)) {
            conflicts.push_back(node->event);
        }

        checkConflicts(node->left, newEvent, conflicts);
        checkConflicts(node->right, newEvent, conflicts);
    }

    void checkReminders(EventNode* node, vector<Event>& reminders) const {
        if (node == nullptr) return;

        checkReminders(node->left, reminders);
        if (node->event.isUpcoming()) {
            reminders.push_back(node->event);
        }
        checkReminders(node->right, reminders);
    }

    void checkTodayEvents(EventNode* node, vector<Event>& todayEvents) const {
        if (node == nullptr) return;

        checkTodayEvents(node->left, todayEvents);
        if (node->event.isToday()) {
            todayEvents.push_back(node->event);
        }
        checkTodayEvents(node->right, todayEvents);
    }

    void clearTree(EventNode* node) {
        if (node == nullptr) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

public:
    EventCalendar() : root(nullptr) {}
    ~EventCalendar() {
        clearTree(root);
    }

    bool addEvent(const Event& event) {
        bool success = false;
        root = insert(root, event, success);
        return success;
    }

    bool removeEvent(const DateTime& dt) {
        bool found = false;
        root = remove(root, dt, found);
        return found;
    }

    vector<Event> getAllEvents() const {
        vector<Event> events;
        inOrderTraversal(root, events);
        return events;
    }

    vector<Event> findConflicts(const Event& newEvent) const {
        vector<Event> conflicts;
        checkConflicts(root, newEvent, conflicts);
        return conflicts;
    }

    vector<Event> getUpcomingReminders() const {
        vector<Event> reminders;
        checkReminders(root, reminders);
        return reminders;
    }

    vector<Event> getTodayEvents() const {
        vector<Event> todayEvents;
        checkTodayEvents(root, todayEvents);
        return todayEvents;
    }

    void displayAllEvents() const {
        vector<Event> events = getAllEvents();
        if (events.empty()) {
            cout << "No events in calendar." << endl;
            return;
        }

        cout << "All Events:" << endl;
        cout << "==================================" << endl;
        for (const auto& event : events) {
            event.display();
        }
    }

    void displayUpcomingReminders() const {
        vector<Event> reminders = getUpcomingReminders();
        if (reminders.empty()) {
            cout << "No upcoming events in the next 30 minutes." << endl;
            return;
        }

        cout << "Upcoming Events (next 30 minutes):" << endl;
        cout << "==================================" << endl;
        for (const auto& event : reminders) {
            event.display();
        }
    }

    void displayTodayEvents() const {
        vector<Event> todayEvents = getTodayEvents();
        if (todayEvents.empty()) {
            cout << "No events scheduled for today." << endl;
            return;
        }

        cout << "Today's Events:" << endl;
        cout << "==================================" << endl;
        for (const auto& event : todayEvents) {
            event.display();
        }
    }
};

void displayMenu() {
    cout << "\n==========================================" << endl;
    cout << "|         EVENT CALENDAR - MENU          |" << endl;
    cout << "==========================================" << endl;
    cout << "| 1. Add Event                           |" << endl;
    cout << "| 2. Delete Event                        |" << endl;
    cout << "| 3. View All Events                     |" << endl;
    cout << "| 4. View Today's Events                 |" << endl;
    cout << "| 5. View Upcoming Reminders             |" << endl;
    cout << "| 6. Exit                                |" << endl;
    cout << "| 7. Show Current Time                   |" << endl;
    cout << "==========================================" << endl;
    cout << "Enter your choice: ";
}

Event createEvent() {
    string title, description;
    int year, month, day, hour, minute, duration;

    cout << "Enter event title: ";
    cin.ignore();
    getline(cin, title);

    cout << "Enter event description: ";
    getline(cin, description);

    cout << "Enter event date and time (YYYY MM DD HH MM): ";
    cin >> year >> month >> day >> hour >> minute;

    cout << "Enter event duration in minutes: ";
    cin >> duration;

    return Event(title, description, DateTime(year, month, day, hour, minute), duration);
}

DateTime getEventDateTime() {
    int year, month, day, hour, minute;
    cout << "Enter event date and time to delete (YYYY MM DD HH MM): ";
    cin >> year >> month >> day >> hour >> minute;
    return DateTime(year, month, day, hour, minute);
}

int main() {
    EventCalendar calendar;
    int choice;

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1: {
                Event newEvent = createEvent();
                vector<Event> conflicts = calendar.findConflicts(newEvent);

                if (!conflicts.empty()) {
                    cout << "\nConflict detected with the following events:" << endl;
                    for (const auto& conflict : conflicts) {
                        conflict.display();
                    }

                    cout << "Do you still want to add the event? (y/n): ";
                    char response;
                    cin >> response;
                    if (tolower(response) != 'y') {
                        break;
                    }
                }

                if (calendar.addEvent(newEvent)) {
                    cout << "Event added successfully." << endl;
                } else {
                    cout << "Failed to add event (possible time conflict)." << endl;
                }
                break;
            }
            case 2: {
                DateTime dt = getEventDateTime();
                if (calendar.removeEvent(dt)) {
                    cout << "Event deleted successfully." << endl;
                } else {
                    cout << "Event not found." << endl;
                }
                break;
            }
            case 3:
                calendar.displayAllEvents();
                break;
            case 4:
                calendar.displayTodayEvents();
                break;
            case 5:
                calendar.displayUpcomingReminders();
                break;
            case 6:
                cout << "Exiting program." << endl;
                break;
                    case 7: {
    time_t now = time(0);
    tm* local = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", local);

    cout << "\n------------------------------------------" << endl;
    cout << "|        Current System Time              |" << endl;
    cout << "------------------------------------------" << endl;
    cout << "|             " << buffer << "              |" << endl;
    cout << "------------------------------------------\n";
    break;
}

            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}
