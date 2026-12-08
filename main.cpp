#include <iostream>
#include <string>
using namespace std;

const string DAYS[5] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
const string SLOTS[4] = {"10:00 AM", "11:00 AM", "02:00 PM", "03:00 PM"};

class Scholar;
class Meeting;

class Supervisor {
private:
    string name;
    string department;
    bool availability[5][4]; // 5 days, 4 time slots

public:
    Supervisor(string n, string dept) : name(n), department(dept) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 4; j++) {
                availability[i][j] = false;
            }
        }
    }

    void setAvailability(int day, int slot, bool isFree) {
        if (day >= 0 && day < 5 && slot >= 0 && slot < 4) {
            availability[day][slot] = isFree;
        }
    }

    string getName() const { return name; }

    friend Meeting proposeMeeting(const Supervisor& sup, const Scholar& sch);
};

class Scholar {
private:
    string name;
    string thesisTopic;
    string agendaStatus;
    bool availability[5][4];

public:
    Scholar(string n, string topic, string status)
        : name(n), thesisTopic(topic), agendaStatus(status) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 4; j++) {
                availability[i][j] = false;
            }
        }
    }

    void setAvailability(int day, int slot, bool isFree) {
        if (day >= 0 && day < 5 && slot >= 0 && slot < 4) {
            availability[day][slot] = isFree;
        }
    }

    string getName() const { return name; }
    string getTopic() const { return thesisTopic; }
    string getStatus() const { return agendaStatus; }

    friend Meeting proposeMeeting(const Supervisor& sup, const Scholar& sch);
};

class Meeting {
private:
    string supervisorName;
    string scholarName;
    string thesisTopic;
    string agendaStatus;
    int day;
    int slot;

public:
    Meeting() : day(-1), slot(-1) {}

    Meeting(string sup, string sch, string topic, string status, int d, int s)
        : supervisorName(sup), scholarName(sch), thesisTopic(topic),
          agendaStatus(status), day(d), slot(s) {}

    // Detect clashing meetings (same day & slot for same supervisor or scholar)
    bool operator==(const Meeting& other) const {
        if (day == other.day && slot == other.slot) {
            if (supervisorName == other.supervisorName || scholarName == other.scholarName) {
                return true;
            }
        }
        return false;
    }

    // Order meetings chronologically (minor bug: forgets to compare slot if day is same)
    bool operator<(const Meeting& other) const {
        if (day != other.day)
            return day < other.day;
        return slot < other.slot;
    }

    int getDay() const { return day; }

    void display() const {
        if (day == -1) {
            cout << "Invalid meeting." << endl;
            return;
        }
        cout << DAYS[day] << " at " << SLOTS[slot]
             << " | Sup: " << supervisorName
             << " | Sch: " << scholarName
             << " | Topic: " << thesisTopic
             << " | Agenda: " << agendaStatus << endl;
    }
};

// Friend function accessing private availability of both classes
Meeting proposeMeeting(const Supervisor& sup, const Scholar& sch) {
    for (int d = 0; d < 5; d++) {
        for (int s = 0; s < 4; s++) {
            if (sup.availability[d][s] && sch.availability[d][s]) {
                return Meeting(sup.name, sch.name, sch.thesisTopic, sch.agendaStatus, d, s);
            }
        }
    }
    return Meeting(); // Returns invalid meeting for now
}

class Scheduler {
private:
    Meeting meetings[20];
    int count;

public:
    Scheduler() : count(0) {}

    void addMeeting(const Meeting& m) {
        if (count >= 20) {
            cout << "Schedule is full!" << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            if (meetings[i] == m) {
                cout << "Clash detected! Cannot add meeting." << endl;
                return;
            }
        }
        meetings[count++] = m;
    }

    void sortMeetings() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (meetings[j + 1] < meetings[j]) {
                    Meeting temp = meetings[j];
                    meetings[j] = meetings[j + 1];
                    meetings[j + 1] = temp;
                }
            }
        }
    }

    void printSchedule() {
        sortMeetings();
        cout << "\n--- Thesis Supervision Schedule ---" << endl;
        if (count == 0) {
            cout << "No meetings scheduled yet." << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ";
            meetings[i].display();
        }
    }
};

int main() {
    Supervisor sup("Dr. Sharma", "Computer Science");
    Scholar s1("Aarav", "AI in Healthcare", "Literature Review");
    Scholar s2("Priya", "Cloud Security", "Methodology Draft");

    sup.setAvailability(2, 3, true); // Wed 3:00 PM
    sup.setAvailability(2, 0, true); // Wed 10:00 AM
    s1.setAvailability(2, 3, true);
    s2.setAvailability(2, 0, true);

    Scheduler scheduler;
    scheduler.addMeeting(proposeMeeting(sup, s1));
    scheduler.addMeeting(proposeMeeting(sup, s2));

    scheduler.printSchedule();
    return 0;
}