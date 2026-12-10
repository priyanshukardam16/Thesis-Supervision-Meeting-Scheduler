#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

const string DAYS[5] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
const string SLOTS[4] = {"10:00 AM", "11:00 AM", "02:00 PM", "03:00 PM"};

class Scholar;
class Meeting;

class ClashException : public exception {
private:
    string message;
public:
    ClashException(string msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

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
    throw runtime_error("No common available slot found between " + sup.name + " and " + sch.name + ".");
}

class Scheduler {
private:
    Meeting meetings[20];
    int count;

public:
    Scheduler() : count(0) {}

    void addMeeting(const Meeting& m) {
        if (count >= 20) {
            throw runtime_error("Schedule limit reached (max 20 meetings).");
        }
        for (int i = 0; i < count; i++) {
            if (meetings[i] == m) {
                throw ClashException("Meeting clash detected! Slot already booked.");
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
    Supervisor sup1("Dr. Sharma", "Computer Science");
    Supervisor sup2("Dr. Verma", "Data Science");

    // Pre-set weekly availability for supervisors
    sup1.setAvailability(0, 1, true); // Mon 11:00 AM
    sup1.setAvailability(2, 0, true); // Wed 10:00 AM
    sup1.setAvailability(4, 2, true); // Fri 02:00 PM

    sup2.setAvailability(1, 3, true); // Tue 03:00 PM
    sup2.setAvailability(2, 0, true); // Wed 10:00 AM

    Scheduler scheduler;
    int choice;

    cout << "==========================================\n";
    cout << "   THESIS SUPERVISION MEETING SCHEDULER   \n";
    cout << "==========================================\n";

    do {
        cout << "\n1. Propose & Schedule a Meeting\n";
        cout << "2. Run Clash Exception Demo\n";
        cout << "3. Print Full Sorted Schedule\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string sName, topic, status;
            int supChoice, day, slot;

            cout << "Select Supervisor (1. Dr. Sharma, 2. Dr. Verma): ";
            cin >> supChoice;
            cin.ignore();

            cout << "Scholar Name: ";
            getline(cin, sName);
            cout << "Thesis Topic: ";
            getline(cin, topic);
            cout << "Agenda Status (e.g., Proposal Approved / Review Pending): ";
            getline(cin, status);

            Scholar sch(sName, topic, status);
            cout << "Enter Scholar free Day (0=Mon, 1=Tue, 2=Wed, 3=Thu, 4=Fri): ";
            cin >> day;
            cout << "Enter Scholar free Slot (0=10AM, 1=11AM, 2=2PM, 3=3PM): ";
            cin >> slot;
            sch.setAvailability(day, slot, true);

            try {
                Supervisor& selectedSup = (supChoice == 1) ? sup1 : sup2;
                Meeting m = proposeMeeting(selectedSup, sch);
                scheduler.addMeeting(m);
                cout << "\n[SUCCESS] Meeting Scheduled:\n";
                m.display();
            } catch (const ClashException& e) {
                cerr << "\n[CLASH EXCEPTION] " << e.what() << endl;
            } catch (const exception& e) {
                cerr << "\n[ERROR] " << e.what() << endl;
            }
        } else if (choice == 2) {
            Scholar demo1("Aarav", "AI Diagnostics", "Chapter 1 Review");
            Scholar demo2("Priya", "NLP Models", "Proposal Defense");
            demo1.setAvailability(0, 1, true);
            demo2.setAvailability(0, 1, true);

            try {
                scheduler.addMeeting(proposeMeeting(sup1, demo1));
                cout << "[DEMO] First meeting added.\n";
                scheduler.addMeeting(proposeMeeting(sup1, demo2)); // Triggers clash
            } catch (const ClashException& e) {
                cerr << "[DEMO CAUGHT CLASH] " << e.what() << endl;
            } catch (const exception& e) {
                cerr << "[DEMO ERROR] " << e.what() << endl;
            }
        } else if (choice == 3) {
            scheduler.printSchedule();
        }
    } while (choice != 4);

    cout << "Exiting Scheduler. Goodbye!\n";
    return 0;
}