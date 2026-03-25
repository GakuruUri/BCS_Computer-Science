/*
 * ============================================================
 *  HospitalConnect - WhatsApp-Style Healthcare System
 *  CAT 3 | OOP1 | C++ Console Application
 *  Demonstrates: Classes, Inheritance, Polymorphism,
 *  Operator Overloading, Exception Handling, Arrays,
 *  Pointers, Constructors/Destructors, Control Structures
 * ============================================================
 */

#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
using namespace std;

// ============================================================
//  SECTION 1: CUSTOM EXCEPTIONS
// ============================================================

class HospitalException : public exception {
public:
    virtual const char* what() const throw() = 0;
};

class BookingException : public HospitalException {
    string msg;
public:
    BookingException(string m) : msg(m) {}
    const char* what() const throw() { return msg.c_str(); }
};

class SlotUnavailableException : public BookingException {
public:
    SlotUnavailableException() : BookingException("Slot is already taken!") {}
};

class InvalidInputException : public HospitalException {
public:
    const char* what() const throw() { return "Invalid input entered!"; }
};

class AuthException : public HospitalException {
public:
    const char* what() const throw() { return "Authentication failed!"; }
};

// ============================================================
//  SECTION 2: DATETIME CLASS (Operator Overloading)
// ============================================================

class DateTime {
public:
    int day, month, year, hour;

    DateTime() : day(1), month(1), year(2025), hour(9) {}
    DateTime(int d, int m, int y, int h) : day(d), month(m), year(y), hour(h) {}

    // Pre-increment: advance by 1 day
    DateTime& operator++() {
        day++;
        if (day > 30) { day = 1; month++; }
        if (month > 12) { month = 1; year++; }
        return *this;
    }

    // Post-increment: return copy then advance
    DateTime operator++(int) {
        DateTime temp = *this;
        ++(*this);
        return temp;
    }

    // Equality comparison
    bool operator==(const DateTime& o) const {
        return day == o.day && month == o.month && year == o.year && hour == o.hour;
    }

    // Output stream overloading
    friend ostream& operator<<(ostream& os, const DateTime& dt) {
        os << dt.day << "/" << dt.month << "/" << dt.year << " at " << dt.hour << ":00";
        return os;
    }

    bool isValid() const {
        return (day >= 1 && day <= 30 && month >= 1 && month <= 12 &&
                year >= 2025 && hour >= 8 && hour <= 17);
    }
};

// ============================================================
//  SECTION 3: MESSAGE CLASSES (Polymorphism)
// ============================================================

class Message {
protected:
    string sender, receiver, content;
    string timestamp;
public:
    Message() : sender(""), receiver(""), content(""), timestamp("") {}
    Message(string s, string r, string c, string t)
        : sender(s), receiver(r), content(c), timestamp(t) {}

    // Function overloading (Polymorphism)
    virtual void display() const {
        cout << "  [" << timestamp << "] " << sender << ": " << content << "\n";
    }

    // Overloaded: display with label
    void display(string label) const {
        cout << "  " << label << " | [" << timestamp << "] " << sender << ": " << content << "\n";
    }

    virtual string getType() const { return "Text"; }
    virtual ~Message() {}
};

class AppointmentReminder : public Message {
    string appointmentInfo;
public:
    AppointmentReminder(string s, string r, string info, string t)
        : Message(s, r, "REMINDER: " + info, t), appointmentInfo(info) {}

    void display() const override {
        cout << "  [REMINDER][" << timestamp << "] " << sender << ": " << content << "\n";
    }
    string getType() const override { return "Reminder"; }
};

// ============================================================
//  SECTION 4: APPOINTMENT CLASS (Operator Overloading)
// ============================================================

class Appointment {
    static int counter;
public:
    int id;
    string patientName, doctorName, department;
    DateTime dateTime;
    bool confirmed, completed;

    Appointment() : id(0), patientName(""), doctorName(""), department(""),
                    confirmed(false), completed(false) {}

    Appointment(string p, string d, string dept, DateTime dt)
        : id(++counter), patientName(p), doctorName(d), department(dept),
          dateTime(dt), confirmed(true), completed(false) {}

    // Operator+ to add hours to appointment time
    Appointment operator+(int hours) const {
        Appointment a = *this;
        a.dateTime.hour += hours;
        return a;
    }

    // Equality: same doctor, same time
    bool operator==(const Appointment& o) const {
        return doctorName == o.doctorName && dateTime == o.dateTime;
    }

    // Stream output
    friend ostream& operator<<(ostream& os, const Appointment& a) {
        os << "  [ID:" << a.id << "] " << a.patientName
           << " -> Dr." << a.doctorName << " (" << a.department << ")"
           << " on " << a.dateTime
           << (a.confirmed ? " [CONFIRMED]" : " [PENDING]")
           << (a.completed ? " [DONE]" : "");
        return os;
    }
};
int Appointment::counter = 0;

// ============================================================
//  SECTION 5: PERSON HIERARCHY (Inheritance + Abstraction)
// ============================================================

// Abstract base class
class Person {
protected:
    string id, name, phone, email, password;
public:
    Person() {}
    Person(string i, string n, string ph, string em, string pw)
        : id(i), name(n), phone(ph), email(em), password(pw) {}

    // Pure virtual functions (Abstraction)
    virtual void displayProfile() const = 0;
    virtual void showMenu() = 0;
    virtual string getRole() const = 0;

    string getName() const { return name; }
    string getId()   const { return id; }
    bool authenticate(string pw) const { return password == pw; }

    virtual ~Person() {}
};

// ============================================================
//  SECTION 6: STAFF (Intermediate Abstract - Hierarchical Inh.)
// ============================================================

class Staff : public Person {
protected:
    string staffId, department;
public:
    Staff() {}
    Staff(string i, string n, string ph, string em, string pw, string sid, string dept)
        : Person(i, n, ph, em, pw), staffId(sid), department(dept) {}

    string getDepartment() const { return department; }
    virtual ~Staff() {}
};

// ============================================================
//  SECTION 7: DOCTOR (Multi-level: Person->Staff->Doctor)
// ============================================================

class Doctor : public Staff {
    string specialization;
    bool availability[7][2]; // [day 0-6][0=AM, 1=PM] - 2D array
    double consultationFee;
public:
    // Default constructor
    Doctor() : consultationFee(0.0) {
        for (int d = 0; d < 7; d++)
            for (int s = 0; s < 2; s++)
                availability[d][s] = true;
    }

    // Parameterized constructor
    Doctor(string i, string n, string ph, string em, string pw,
           string sid, string dept, string spec, double fee)
        : Staff(i, n, ph, em, pw, sid, dept), specialization(spec), consultationFee(fee) {
        for (int d = 0; d < 7; d++)
            for (int s = 0; s < 2; s++)
                availability[d][s] = true;
    }

    // Copy constructor (deep copy)
    Doctor(const Doctor& o)
        : Staff(o.id, o.name, o.phone, o.email, o.password, o.staffId, o.department),
          specialization(o.specialization), consultationFee(o.consultationFee) {
        for (int d = 0; d < 7; d++)
            for (int s = 0; s < 2; s++)
                availability[d][s] = o.availability[d][s];
    }

    bool isAvailable(int day, int slot) const {
        if (day < 0 || day > 6 || slot < 0 || slot > 1) return false;
        return availability[day][slot];
    }

    void blockSlot(int day, int slot) {
        if (day >= 0 && day < 7 && slot >= 0 && slot < 2)
            availability[day][slot] = false;
    }

    // Operator overloading: compare by fee (for sorting)
    bool operator<(const Doctor& o) const { return consultationFee < o.consultationFee; }
    bool operator==(const Doctor& o) const { return staffId == o.staffId; }

    void displayProfile() const override {
        cout << "\n  +---------------------------------+\n";
        cout << "  | Dr. " << name << "\n";
        cout << "  | Specialization: " << specialization << "\n";
        cout << "  | Department: " << department << "\n";
        cout << "  | Fee: KES " << consultationFee << "\n";
        cout << "  +---------------------------------+\n";
    }

    void showSchedule() const {
        string days[] = {"Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
        cout << "\n  Schedule for Dr." << name << ":\n";
        cout << "  Day  | AM    | PM\n";
        cout << "  -----|-------|------\n";
        for (int d = 0; d < 7; d++) {
            cout << "  " << days[d] << "  | "
                 << (availability[d][0] ? "FREE " : "BUSY ") << " | "
                 << (availability[d][1] ? "FREE" : "BUSY") << "\n";
        }
    }

    string getSpecialization() const { return specialization; }
    string getRole() const override { return "DOCTOR"; }
    void showMenu() override;  // Defined later
};

// ============================================================
//  SECTION 8: RECEPTIONIST (Hierarchical from Staff)
// ============================================================

class Receptionist : public Staff {
public:
    Receptionist() {}
    Receptionist(string i, string n, string ph, string em, string pw, string sid)
        : Staff(i, n, ph, em, pw, sid, "Front Desk") {}

    void displayProfile() const override {
        cout << "\n  Receptionist: " << name << " | Desk: " << department << "\n";
    }
    string getRole() const override { return "RECEPTIONIST"; }
    void showMenu() override;  // Defined later
};

// ============================================================
//  SECTION 9: PATIENT (Hierarchical from Person)
// ============================================================

class Patient : public Person {
    string bloodGroup;
    string* allergies;      // Dynamic array (pointer)
    int allergyCount;
    int apptCount;
    Appointment* appointments; // Dynamic array of appointments

public:
    // Default constructor
    Patient() : allergyCount(0), allergies(nullptr), apptCount(0), appointments(nullptr) {}

    // Parameterized constructor
    Patient(string i, string n, string ph, string em, string pw, string bg)
        : Person(i, n, ph, em, pw), bloodGroup(bg),
          allergyCount(0), allergies(nullptr), apptCount(0), appointments(nullptr) {}

    // Copy constructor (deep copy)
    Patient(const Patient& o)
        : Person(o.id, o.name, o.phone, o.email, o.password),
          bloodGroup(o.bloodGroup), allergyCount(o.allergyCount), apptCount(o.apptCount) {

        // Deep copy allergies
        if (o.allergyCount > 0) {
            allergies = new string[o.allergyCount];
            for (int i = 0; i < allergyCount; i++)
                allergies[i] = o.allergies[i];
        } else {
            allergies = nullptr;
        }

        // Deep copy appointments
        if (o.apptCount > 0) {
            appointments = new Appointment[o.apptCount];
            for (int i = 0; i < apptCount; i++)
                appointments[i] = o.appointments[i];
        } else {
            appointments = nullptr;
        }
    }

    // Destructor - free dynamic memory
    ~Patient() {
        delete[] allergies;
        delete[] appointments;
    }

    void addAllergy(string allergy) {
        string* temp = new string[allergyCount + 1];
        for (int i = 0; i < allergyCount; i++)
            temp[i] = allergies[i];
        temp[allergyCount] = allergy;
        delete[] allergies;
        allergies = temp;
        allergyCount++;
    }

    void bookAppointment(Doctor& doc, DateTime dt) {
        // Exception: invalid date
        if (!dt.isValid())
            throw BookingException("Invalid date/time. Hours must be 8-17.");

        // Exception: slot unavailable (simplified: check day 0 slot based on hour)
        int slot = (dt.hour < 13) ? 0 : 1;
        int day  = dt.day % 7;
        if (!doc.isAvailable(day, slot))
            throw SlotUnavailableException();

        // Book it
        doc.blockSlot(day, slot);
        Appointment* temp = new Appointment[apptCount + 1];
        for (int i = 0; i < apptCount; i++)
            temp[i] = appointments[i];
        temp[apptCount] = Appointment(name, doc.getName(), doc.getSpecialization(), dt);
        delete[] appointments;
        appointments = temp;
        apptCount++;

        cout << "\n  Booking Confirmed!\n";
        cout << appointments[apptCount - 1];
        cout << "\n";
    }

    void rescheduleAppointment(int apptId, DateTime newDt) {
        if (!newDt.isValid())
            throw BookingException("New date/time is invalid.");

        for (int i = 0; i < apptCount; i++) {
            if (appointments[i].id == apptId) {
                appointments[i].dateTime = newDt;
                cout << "\n  Appointment rescheduled to: " << newDt << "\n";
                return;
            }
        }
        throw BookingException("Appointment ID not found.");
    }

    void cancelAppointment(int apptId) {
        for (int i = 0; i < apptCount; i++) {
            if (appointments[i].id == apptId) {
                // Shift left
                for (int j = i; j < apptCount - 1; j++)
                    appointments[j] = appointments[j + 1];
                apptCount--;
                cout << "\n  Appointment cancelled.\n";
                return;
            }
        }
        throw BookingException("Appointment ID not found.");
    }

    void viewAppointments() const {
        if (apptCount == 0) {
            cout << "\n  No appointments booked.\n";
            return;
        }
        cout << "\n  === Your Appointments ===\n";
        // Pointer arithmetic to iterate
        Appointment* ptr = appointments;
        for (int i = 0; i < apptCount; i++, ptr++)
            cout << *ptr << "\n";
    }

    void displayProfile() const override {
        cout << "\n  +---------------------------------+\n";
        cout << "  | Patient: " << name << "\n";
        cout << "  | ID: " << id << "\n";
        cout << "  | Phone: " << phone << "\n";
        cout << "  | Blood Group: " << bloodGroup << "\n";
        cout << "  | Allergies: ";
        if (allergyCount == 0) cout << "None\n";
        else {
            for (int i = 0; i < allergyCount; i++)
                cout << allergies[i] << (i < allergyCount-1 ? ", " : "\n");
        }
        cout << "  +---------------------------------+\n";
    }

    string getRole() const override { return "PATIENT"; }
    void showMenu() override;  // Defined later
    string getId() const { return id; }
};

// ============================================================
//  SECTION 10: NOTIFICATION (Runtime Polymorphism)
// ============================================================

class Notification {
public:
    virtual void deliver(string recipient, string msg) const = 0;
    virtual ~Notification() {}
};

class SMSNotification : public Notification {
public:
    void deliver(string recipient, string msg) const override {
        cout << "  [SMS -> " << recipient << "]: " << msg << "\n";
    }
};

class WhatsAppNotification : public Notification {
public:
    void deliver(string recipient, string msg) const override {
        cout << "  [WhatsApp -> " << recipient << "]: " << msg << "\n";
    }
};

// ============================================================
//  SECTION 11: HOSPITALCONNECT MAIN SYSTEM (Singleton)
// ============================================================

class HospitalSystem {
private:
    static HospitalSystem* instance;

    // Dynamic arrays for patients and doctors
    Patient*  patients;
    Doctor*   doctors;
    Message** messages;       // Dynamic array of message pointers
    int patientCount, doctorCount, messageCount;

    // Private constructor (Singleton)
    HospitalSystem() : patientCount(0), doctorCount(0), messageCount(0) {
        patients  = new Patient[50];
        doctors   = new Doctor[20];
        messages  = new Message*[200];
        seedData();
    }

    void seedData() {
        // Pre-load 2 doctors
        doctors[0] = Doctor("D001","Alice Mwangi","0700000001","alice@hc.co.ke","doc1",
                            "STF001","General Medicine","General Practice",1500.0);
        doctors[1] = Doctor("D002","Brian Otieno","0700000002","brian@hc.co.ke","doc2",
                            "STF002","Paediatrics","Paediatrics",2000.0);
        doctorCount = 2;
    }

public:
    // Prevent copy/assignment (Singleton)
    HospitalSystem(const HospitalSystem&) = delete;
    HospitalSystem& operator=(const HospitalSystem&) = delete;

    static HospitalSystem* getInstance() {
        if (instance == nullptr)
            instance = new HospitalSystem();
        return instance;
    }

    ~HospitalSystem() {
        delete[] patients;
        delete[] doctors;
        for (int i = 0; i < messageCount; i++)
            delete messages[i];
        delete[] messages;
    }

    // ---- Register Patient ----
    Patient* registerPatient() {
        if (patientCount >= 50) throw BookingException("Patient limit reached.");
        string n, ph, em, pw, bg, pid;
        cout << "\n  === New Patient Registration ===\n";
        cout << "  Full Name   : "; cin.ignore(); getline(cin, n);
        cout << "  Phone       : "; getline(cin, ph);
        cout << "  Email       : "; getline(cin, em);
        cout << "  Blood Group : "; getline(cin, bg);
        cout << "  Password    : "; getline(cin, pw);
        pid = "P" + to_string(patientCount + 1);
        patients[patientCount] = Patient(pid, n, ph, em, pw, bg);
        cout << "\n  Registration successful! Your ID: " << pid << "\n";
        return &patients[patientCount++];
    }

    // ---- Login ----
    Person* login(string role) {
        string id, pw;
        cout << "\n  ID       : "; cin >> id;
        cout << "  Password : "; cin >> pw;

        if (role == "PATIENT") {
            for (int i = 0; i < patientCount; i++)
                if (patients[i].getId() == id && patients[i].authenticate(pw))
                    return &patients[i];
        } else if (role == "DOCTOR") {
            for (int i = 0; i < doctorCount; i++)
                if (doctors[i].getId() == id && doctors[i].authenticate(pw))
                    return &doctors[i];
        }
        throw AuthException();
    }

    // ---- Send Message (stores polymorphic message) ----
    void sendMessage(string from, string to, string content, bool isReminder = false) {
        if (messageCount >= 200) return;
        string ts = "2025-07-01 10:00";
        if (isReminder)
            messages[messageCount++] = new AppointmentReminder(from, to, content, ts);
        else
            messages[messageCount++] = new Message(from, to, content, ts);

        // Runtime polymorphism - pick notification channel
        Notification* notif;
        if (isReminder)
            notif = new WhatsAppNotification();
        else
            notif = new SMSNotification();
        notif->deliver(to, content);
        delete notif;
    }

    // ---- View Inbox ----
    void viewMessages(string forUser) const {
        cout << "\n  === Messages for " << forUser << " ===\n";
        bool found = false;
        for (int i = 0; i < messageCount; i++) {
            // Pointer dereference + polymorphic dispatch
            messages[i]->display();
            found = true;
        }
        if (!found) cout << "  No messages.\n";
    }

    // ---- List Doctors ----
    void listDoctors() const {
        cout << "\n  === Available Doctors ===\n";
        for (int i = 0; i < doctorCount; i++) {
            cout << "  [" << i+1 << "] ";
            doctors[i].displayProfile();
        }
    }

    Doctor* getDoctor(int idx) {
        if (idx < 0 || idx >= doctorCount)
            throw InvalidInputException();
        return &doctors[idx];
    }
    int getDoctorCount() const { return doctorCount; }

    // ---- Broadcast Health Campaign ----
    void broadcastCampaign(string message) {
        WhatsAppNotification wa;
        cout << "\n  === Health Campaign Broadcast ===\n";
        for (int i = 0; i < patientCount; i++)
            wa.deliver(patients[i].getName(), message);
        if (patientCount == 0)
            cout << "  No registered patients to broadcast to.\n";
    }
};

HospitalSystem* HospitalSystem::instance = nullptr;

// ============================================================
//  SECTION 12: MENU IMPLEMENTATIONS
// ============================================================

void Patient::showMenu() {
    HospitalSystem* sys = HospitalSystem::getInstance();
    int choice;
    do {
        cout << "\n  ==============================\n";
        cout << "   PATIENT MENU - Hi, " << name << "\n";
        cout << "  ==============================\n";
        cout << "  1. View My Profile\n";
        cout << "  2. Book Appointment\n";
        cout << "  3. View My Appointments\n";
        cout << "  4. Reschedule Appointment\n";
        cout << "  5. Cancel Appointment\n";
        cout << "  6. Send Message to Doctor\n";
        cout << "  7. View Messages\n";
        cout << "  8. Add Allergy\n";
        cout << "  0. Logout\n";
        cout << "  Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw InvalidInputException();
        }

        switch (choice) {
            case 1:
                displayProfile();
                break;

            case 2: {
                sys->listDoctors();
                int docIdx;
                cout << "  Select Doctor (1-" << sys->getDoctorCount() << "): ";
                cin >> docIdx;
                docIdx--;

                int d, m, y, h;
                cout << "  Enter date (day month year hour): ";
                cin >> d >> m >> y >> h;
                DateTime dt(d, m, y, h);

                try {
                    Doctor* doc = sys->getDoctor(docIdx);
                    bookAppointment(*doc, dt);
                    // Send reminder via WhatsApp
                    sys->sendMessage("HospitalConnect", name,
                        "Appointment with Dr." + doc->getName() + " on " + to_string(d)+"/"+to_string(m), true);
                } catch (HospitalException& e) {
                    cerr << "\n  ERROR: " << e.what() << "\n";
                }
                break;
            }

            case 3:
                viewAppointments();
                break;

            case 4: {
                viewAppointments();
                int apptId, d, m, y, h;
                cout << "  Enter Appointment ID to reschedule: ";
                cin >> apptId;
                cout << "  New date (day month year hour): ";
                cin >> d >> m >> y >> h;
                try {
                    rescheduleAppointment(apptId, DateTime(d, m, y, h));
                } catch (HospitalException& e) {
                    cerr << "\n  ERROR: " << e.what() << "\n";
                }
                break;
            }

            case 5: {
                viewAppointments();
                int apptId;
                cout << "  Enter Appointment ID to cancel: ";
                cin >> apptId;
                try {
                    cancelAppointment(apptId);
                } catch (HospitalException& e) {
                    cerr << "\n  ERROR: " << e.what() << "\n";
                }
                break;
            }

            case 6: {
                string msg;
                cout << "  Message: ";
                cin.ignore();
                getline(cin, msg);
                sys->sendMessage(name, "Doctor", msg, false);
                break;
            }

            case 7:
                sys->viewMessages(name);
                break;

            case 8: {
                string allergy;
                cout << "  Allergy name: ";
                cin.ignore();
                getline(cin, allergy);
                addAllergy(allergy);
                cout << "  Allergy added.\n";
                break;
            }

            case 0:
                cout << "  Logging out...\n";
                break;

            default:
                cout << "  Invalid choice.\n";
        }
    } while (choice != 0);
}

void Doctor::showMenu() {
    HospitalSystem* sys = HospitalSystem::getInstance();
    int choice;
    do {
        cout << "\n  ==============================\n";
        cout << "   DOCTOR MENU - Dr." << name << "\n";
        cout << "  ==============================\n";
        cout << "  1. View My Profile\n";
        cout << "  2. View My Schedule\n";
        cout << "  3. View Messages\n";
        cout << "  4. Send Patient Message\n";
        cout << "  0. Logout\n";
        cout << "  Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayProfile(); break;
            case 2: showSchedule(); break;
            case 3: sys->viewMessages(name); break;
            case 4: {
                string patient, msg;
                cout << "  Patient name: "; cin.ignore(); getline(cin, patient);
                cout << "  Message: ";     getline(cin, msg);
                sys->sendMessage(name, patient, msg, false);
                break;
            }
            case 0: cout << "  Logging out...\n"; break;
            default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);
}

void Receptionist::showMenu() {
    HospitalSystem* sys = HospitalSystem::getInstance();
    int choice;
    do {
        cout << "\n  ==============================\n";
        cout << "   RECEPTIONIST MENU\n";
        cout << "  ==============================\n";
        cout << "  1. View Profile\n";
        cout << "  2. List All Doctors\n";
        cout << "  3. Broadcast Health Campaign\n";
        cout << "  0. Logout\n";
        cout << "  Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayProfile(); break;
            case 2: sys->listDoctors(); break;
            case 3: {
                string msg;
                cout << "  Campaign message: ";
                cin.ignore(); getline(cin, msg);
                sys->broadcastCampaign(msg);
                break;
            }
            case 0: cout << "  Logging out...\n"; break;
            default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);
}

// ============================================================
//  SECTION 13: MAIN ENTRY POINT
// ============================================================

int main() {
    HospitalSystem* sys = HospitalSystem::getInstance();

    // Pre-load a receptionist for demo (multi-level use)
    Receptionist receptionist("R001","Jane Kamau","0711111111","jane@hc.co.ke","rec1","REC001");

    int choice;
    cout << "\n";
    cout << "  ==========================================\n";
    cout << "        HOSPITALCONNECT v1.0\n";
    cout << "    WhatsApp-Style Healthcare System\n";
    cout << "  ==========================================\n";
    cout << "  Demo Accounts:\n";
    cout << "  Doctors  : ID=D001 pw=doc1 | ID=D002 pw=doc2\n";
    cout << "  Reception: ID=R001 pw=rec1  (select Staff login)\n";
    cout << "  ==========================================\n";

    do {
        cout << "\n  === MAIN MENU ===\n";
        cout << "  1. Patient Login\n";
        cout << "  2. Doctor Login\n";
        cout << "  3. Staff (Receptionist) Login\n";
        cout << "  4. Register as New Patient\n";
        cout << "  0. Exit\n";
        cout << "  Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input. Try again.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    // Runtime polymorphism: Person pointer holds Patient
                    Person* user = sys->login("PATIENT");
                    user->showMenu();
                    break;
                }
                case 2: {
                    Person* user = sys->login("DOCTOR");
                    user->showMenu();
                    break;
                }
                case 3: {
                    // Hardcoded receptionist login (single instance demo)
                    string id, pw;
                    cout << "\n  ID       : "; cin >> id;
                    cout << "  Password : "; cin >> pw;
                    if (id == "R001" && pw == "rec1")
                        receptionist.showMenu();
                    else
                        throw AuthException();
                    break;
                }
                case 4: {
                    Patient* p = sys->registerPatient();
                    // Immediately enter patient menu after registration
                    p->showMenu();
                    break;
                }
                case 0:
                    cout << "\n  Thank you for using HospitalConnect. Goodbye!\n\n";
                    break;
                default:
                    cout << "  Invalid choice.\n";
            }
        } catch (AuthException& e) {
            cerr << "\n  AUTH ERROR: " << e.what() << "\n";
        } catch (HospitalException& e) {
            cerr << "\n  SYSTEM ERROR: " << e.what() << "\n";
        } catch (...) {
            cerr << "\n  UNKNOWN ERROR occurred.\n";
        }

    } while (choice != 0);

    return 0;
}