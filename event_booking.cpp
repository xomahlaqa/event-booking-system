#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

// ─── Base Class
class Person {
protected:
    int    id;
    string name;

public:
    Person() : id(0), name("Unknown") {}
    Person(int i, string n) : id(i), name(n) {}

    virtual void display() {
        cout << "ID: " << id << " | Name: " << name << endl;
    }

    void   setPerson(int i, string n) { id = i; name = n; }
    int    getId()   const { return id; }
    string getName() const { return name; }

    virtual ~Person() {}
};

// User Class 
class User : public Person {
protected:
    string username;

public:
    User() : username("default") {}

    void   setUser(string u)    { username = u; }
    string getUsername() const  { return username; }

    virtual ~User() {}
};

//  Event Class 
class Event {
protected:
    int    eventId;
    string eventName;
    string venue;
    float  price;

 
    static const string eventTypes[5];

public:
    Event() : eventId(0), eventName("None"), venue("None"), price(0.0f) {}

    void addEvent() {
        cout << "\nAvailable Event Types:\n";
        for (int i = 0; i < 5; i++)
            cout << i + 1 << ". " << eventTypes[i] << "\n";

        cout << "Enter Event ID: ";
        cin >> eventId;
        cin.ignore();

        cout << "Enter Event Name: ";
        getline(cin, eventName);

        cout << "Enter Venue: ";
        getline(cin, venue);

        cout << "Enter Ticket Price: ";
        cin >> price;
        cin.ignore();

        
        ofstream file("events.txt", ios::app);
        if (!file) { cout << "Error opening file!\n"; return; }

        file << eventId << "|" << eventName << "|" << venue << "|" << price << "\n";
        file.close();
        cout << "Event Added Successfully!\n";
    }

    void displayEvents() {
        ifstream file("events.txt");
        if (!file) { cout << "No event records found!\n"; return; }

        string line;
        cout << "\nAvailable Events:\n";
        cout << "------------------------------------------------------------\n";

        
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string eIdStr, eName, eVenue, ePriceStr;
            getline(ss, eIdStr,   '|');
            getline(ss, eName,    '|');
            getline(ss, eVenue,   '|');
            getline(ss, ePriceStr,'|');

            cout << "ID: "     << eIdStr
                 << " | Name: " << eName
                 << " | Venue: " << eVenue
                 << " | Price: Rs." << ePriceStr << "\n";
        }
        cout << "------------------------------------------------------------\n";
        file.close();
    }

    // Helper: check if an event ID exists
    bool eventExists(int eid) {
        ifstream file("events.txt");
        if (!file) return false;
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string eIdStr;
            getline(ss, eIdStr, '|');
            if (stoi(eIdStr) == eid) { file.close(); return true; }
        }
        file.close();
        return false;
    }

    virtual ~Event() {}
};

const string Event::eventTypes[5] = {"Wedding", "Concert", "Seminar", "Birthday", "Corporate"};

//  Payment Class
class Payment {
protected:
    float amount;

public:
    Payment() : amount(0.0f) {}

    // Function Overloading
    void makePayment(int a) {
        amount = static_cast<float>(a);
        cout << "Payment of Rs." << amount << " (integer) processed successfully!\n";
    }

    void makePayment(float a) {
        amount = a;
        cout << "Payment of Rs." << amount << " processed successfully!\n";
    }

    virtual ~Payment() {}
};

// Booking Class (Multiple Inheritance) 
class Booking : public Event, public Payment {
protected:
    int bookingId;

public:
    Booking() : bookingId(0) {}

    void bookEvent(const string& customerName) {
        displayEvents();

        cout << "Enter Booking ID: ";
        cin >> bookingId;

        cout << "Enter Event ID to Book: ";
        cin >> eventId;

        //  validate that the event actually exists before booking
        if (!eventExists(eventId)) {
            cout << "Error: Event ID " << eventId << " does not exist!\n";
            return;
        }

        cout << "Enter Payment Amount: Rs.";
        cin >> amount;
        cin.ignore();

        makePayment(amount);

        ofstream file("bookings.txt", ios::app);
        if (!file) { cout << "Error saving booking!\n"; return; }
        file << bookingId << "|" << customerName << "|" << eventId << "|" << amount << "\n";
        file.close();
        cout << "Booking Successful!\n";
    }

    void viewBookings() {
        ifstream file("bookings.txt");
        if (!file) { cout << "No booking records found!\n"; return; }

        string line;
        cout << "\nBooking Records:\n";
        cout << "------------------------------------------------------------\n";

        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string bIdStr, cName, eIdStr, amtStr;
            getline(ss, bIdStr, '|');
            getline(ss, cName,  '|');
            getline(ss, eIdStr, '|');
            getline(ss, amtStr, '|');

            cout << "Booking ID: " << bIdStr
                 << " | Customer: " << cName
                 << " | Event ID: " << eIdStr
                 << " | Paid: Rs." << amtStr << "\n";
        }
        cout << "------------------------------------------------------------\n";
        file.close();
    }

    virtual ~Booking() {}
};

// Customer Class 
class Customer : public User {
public:
    void display() override {
        cout << "Customer ID: " << id
             << " | Name: " << name
             << " | Username: " << username << "\n";
    }

    void registerCustomer() {
        cout << "Enter Customer ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Username: ";
        getline(cin, username);

        ofstream file("customers.txt", ios::app);
        if (!file) { cout << "Error saving customer record!\n"; return; }

        file << id << "|" << name << "|" << username << "\n";
        file.close();
        cout << "Customer Registered Successfully!\n";
    }

    virtual ~Customer() {}
};

// Admin Class
class Admin : public User {
public:
    // FIX: override display()
    void display() override {
        cout << "Admin | ID: " << id << " | Name: " << name << "\n";
    }

    void adminMenu() {
        Event   e;
        Booking b;
        int     choice;

        do {
            cout << "\n--- Admin Menu ---\n";
            cout << "1. Add Event\n";
            cout << "2. View Events\n";
            cout << "3. View Bookings\n";
            cout << "4. Exit Admin Menu\n";
            cout << "Enter choice: ";
            cin  >> choice;

            switch (choice) {
                case 1: e.addEvent();      break;
                case 2: e.displayEvents(); break;
                case 3: b.viewBookings();  break;
                case 4: cout << "Exiting Admin Menu...\n"; break;
                default: cout << "Invalid choice! Try again.\n";
            }
        } while (choice != 4);
    }

    virtual ~Admin() {}
};



int main() {
    int mainChoice;

    do {
        cout << "\n===== Event Booking and Management System =====\n";
        cout << "1. Admin Panel\n";
        cout << "2. Customer Registration\n";
        cout << "3. Book an Event\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin  >> mainChoice;

        switch (mainChoice) {
            case 1: {
                Admin admin;
                admin.adminMenu();
                break;
            }

            case 2: {
                Customer customer;
                customer.registerCustomer();
                break;
            }

            case 3: {
                Booking booking;
                string  customerName;
                cin.ignore();   // FIX: clear newline before getline
                cout << "Enter Customer Name: ";
                getline(cin, customerName);
                booking.bookEvent(customerName);
                break;
            }

            case 4:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (mainChoice != 4);

    return 0;
}
