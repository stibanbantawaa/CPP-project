#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <conio.h> // for getch() to hide password
using namespace std;

static void replaceFile(const char* from, const char* to) {
    remove(to);
    rename(from, to);
}

string getHiddenPassword() {
    string password;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13) { // Enter key
            cout << endl;
            break;
        } else if (ch == 8) { // Backspace
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        } else {
            password.push_back(ch);
            cout << '*';
        }
    }
    return password;
}

class Room {
public:
    int id;
    string owner;
    string location;
    double price;
    string type;
    string status;

    Room() {}
    Room(int id, string owner, string location, double price, string type, string status) {
        this->id = id;
        this->owner = owner;
        this->location = location;
        this->price = price;
        this->type = type;
        this->status = status;
    }

    void display() const {
        cout << setw(5) << id
             << setw(15) << owner
             << setw(15) << location
             << setw(10) << price
             << setw(10) << type
             << setw(10) << status << endl;
    }

    static Room parseRoom(const string& line) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        size_t p5 = line.find('|', p4 + 1);

        int id = stoi(line.substr(0, p1));
        string owner = line.substr(p1 + 1, p2 - p1 - 1);
        string location = line.substr(p2 + 1, p3 - p2 - 1);
        double price = stod(line.substr(p3 + 1, p4 - p3 - 1));
        string type = line.substr(p4 + 1, p5 - p4 - 1);
        string status = line.substr(p5 + 1);

        return Room(id, owner, location, price, type, status);
    }

    string toline() const {
        return to_string(id) + "|" + owner + "|" + location + "|" +
               to_string(price) + "|" + type + "|" + status;
    }
};

class user {
public:
    string username;
    string password;
    string role;

    user() {}
    user(string u, string p, string r) {
        username = u;
        password = p;
        role = r;
    }

    static user parseuser(const string& line) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        string u = line.substr(0, p1);
        string p = line.substr(p1 + 1, p2 - p1 - 1);
        string r = line.substr(p2 + 1);

        return user(u, p, r);
    }

    string toline() const {
        return username + "|" + password + "|" + role;
    }
};

class roomFinder {
public:
    void addRoom() {
        Room r;
        ofstream fout("rooms.dat", ios::app);
        if (!fout) {
            cout << "Cannot open rooms.dat for writing.\n";
            return;
        }

        cout << "\n Enter the ID: ";
        cin >> r.id;
        cin.ignore();

        cout << "\n Enter owner name: ";
        getline(cin, r.owner);

        cout << "\n Enter a location: ";
        getline(cin, r.location);

        cout << "\n Enter a Price: ";
        cin >> r.price;
        cin.ignore();

        cout << "\n Enter a Type(Single/ Shared / Flat): ";
        getline(cin, r.type);

        r.status = "Available";

        fout << r.toline() << "\n";
        cout << "\n Room added successfully! \n";
    }

    void viewAllRooms() {
        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "\n No rooms found! \n";
            return;
        }
        cout << "\n*****All Rooms*****\n";
        cout << setw(5) << "id"
             << setw(15) << "owner"
             << setw(15) << "location"
             << setw(10) << "price"
             << setw(10) << "type"
             << setw(10) << "status" << endl;
        cout << "----------------------------------------------------------------\n";

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);
            r.display();
        }
        fin.close();
    }

    void searchRooms() {
        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "\n No rooms found!\n";
            return;
        }
        int choice;
        string key;
        double maxprice;

        cout << "\n Search by: \n 1. Location \n 2. Price <= X \n 3. Type \n Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "Enter Location: ";
            getline(cin, key);
        } else if (choice == 2) {
            cout << "Enter Max Price: ";
            cin >> maxprice;
            cin.ignore();
        } else if (choice == 3) {
            cout << "Enter Type(Single/ Shared/Flat): ";
            getline(cin, key);
        }
        cout << "\n*****Search Results*****\n";
        cout << setw(5) << "Id"
             << setw(15) << "Owner"
             << setw(15) << "Location"
             << setw(10) << "Price"
             << setw(10) << "Type"
             << setw(10) << "Status" << endl;
        cout << "----------------------------------------------------------------\n";

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);

            if ((choice == 1 && r.location == key) ||
                (choice == 2 && r.price <= maxprice) ||
                (choice == 3 && r.type == key)) {
                r.display();
            }
        }
        fin.close();
    }

    void bookRoom() {
        int id;
        cout << "\n Enter Room ID to Book: ";
        cin >> id;

        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "\n No rooms available! \n";
            return;
        }

        ofstream fout("temp.dat");
        string line;
        bool changed = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);

            if (r.id == id && r.status == "Available") {
                r.status = "Pending";
                changed = true;
            }
            fout << r.toline() << endl;
        }

        fin.close();
        fout.close();

        if (!changed) {
            cout << "\n Room not found or not available.\n";
            remove("temp.dat"); // cleanup
            return;
        }
        replaceFile("temp.dat", "rooms.dat");
        cout << "Booked (Pending confirmation).\n";
    }

    void confirmBooking() {
        int id;
        cout << "\n Enter Room ID to confirm Booking: ";
        cin >> id;

        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "\n No rooms available! \n ";
            return;
        }

        ofstream fout("temp.dat");
        string line;
        bool changed = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);

            if (r.id == id && r.status == "Pending") {
                r.status = "Booked";
                changed = true;
            }
            fout << r.toline() << endl;
        }

        fin.close();
        fout.close();
        replaceFile("temp.dat", "rooms.dat");
        cout << (changed ? "Booking Confirmed! \n" : "Room not found or not pending.\n");
    }

    void deleteRoomByAdmin() {
        int id;
        cout << "\nEnter Room Id to delete: ";
        cin >> id;

        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "No rooms file found.\n";
            return;
        }
        ofstream fout("temp.dat");
        string line;
        bool deleted = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);

            if (r.id == id) {
                deleted = true;
                continue;
            }
            fout << r.toline() << endl;
        }

        fin.close();
        fout.close();
        replaceFile("temp.dat", "rooms.dat");

        cout << (deleted ? "Room deleted.\n" : "Room not found.\n");
    }

    void changeRoomStatusAdmin() {
        int id;
        cout << "\nEnter Room ID to change status: ";
        cin >> id;

        cout << "Enter new status (Available/Pending/Booked): ";
        string newStatus;
        cin >> newStatus;

        ifstream fin("rooms.dat");
        if (!fin) {
            cout << "No rooms file found.\n";
            return;
        }
        ofstream fout("temp.dat");
        string line;
        bool updated = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            Room r = Room::parseRoom(line);

            if (r.id == id) {
                r.status = newStatus;
                updated = true;
            }

            fout << r.toline() << endl;
        }

        fin.close();
        fout.close();
        replaceFile("temp.dat", "rooms.dat");

        cout << (updated ? "Status updated.\n" : "Room not found.\n");
    }
};

class loginsystem {
public:
    void registeruser() {
        string u, p, r;

        cout << "\n Enter Username: ";
        cin >> u;

        cout << "Enter Password: ";
        p = getHiddenPassword(); // hidden password input

        cin.ignore();
        cout << "Enter Role (Customer/Owner/Admin): ";
        getline(cin, r);

        ofstream fout("users.dat", ios::app);
        if (!fout) {
            cout << "Cannot Open users.dat for writing.\n";
            return;
        }
        fout << user(u, p, r).toline() << endl;
        cout << "\n User registered successfully! \n";
    }

    user loginuser() {
        string u, p;
        cout << "\n Enter Username: ";
        cin >> u;
        cout << "Enter Password: ";
        p = getHiddenPassword(); // hidden password input

        ifstream fin("users.dat");
        if (!fin) {
            cout << "\n No users yet. Register first.\n";
            return user("", "", "");
        }

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            user usr = user::parseuser(line);
            if (usr.username == u && usr.password == p) {
                cout << "\n Login successful ! Role: " << usr.role << "\n";
                fin.close();
                return usr;
            }
        }
        fin.close();
        cout << "\n Invalid Credentials! \n";
        return user("", "", "");
    }

    void editAccount(user &currentuser) {
        int choice;
        do {
            cout << "\n ------ Account Editor -------\n";
            cout << "1. Edit Username\n";
            cout << "2. Edit Password\n";
            cout << "3. Delete Account\n";
            cout << "0. Go Back\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) {
                string newUsername;
                cout << "Enter new username: ";
                cin >> newUsername;
                updateUser(currentuser.username, newUsername, currentuser.password, currentuser.role);
                currentuser.username = newUsername;
                cout << "Username Updated successfully!\n";
            } else if (choice == 2) {
                string newPassword;
                cout << "Enter new password: ";
                newPassword = getHiddenPassword();
                updateUser(currentuser.username, currentuser.username, newPassword, currentuser.role);
                currentuser.password = newPassword;
                cout << "Password updated successfully! \n";
            } else if (choice == 3) {
                deleteUser(currentuser.username);
                cout << "Account deleted....\n";
                exit(0);
            }
        } while (choice != 0);
    }

    void viewAllUsers() {
        ifstream fin("users.dat");
        if (!fin) {
            cout << "No users file found.\n";
            return;
        }
        string line;

        cout << "\n----- All Registered Users -----\n";
        cout << setw(15) << "Username"
             << setw(15) << "Password"
             << setw(10) << "Role" << endl;
        cout << "-----------------------------------------\n";

        while (getline(fin, line)) {
            if (line.empty()) continue;
            user u = user::parseuser(line);

            cout << setw(15) << u.username
                 << setw(15) << u.password
                 << setw(10) << u.role << endl;
        }

        fin.close();
    }

    void deleteUserByAdmin() {
        string uname;
        cout << "\nEnter username to delete: ";
        cin >> uname;

        ifstream fin("users.dat");
        if (!fin) {
            cout << "No users file found.\n";
            return;
        }
        ofstream fout("temp.dat");
        string line;
        bool deleted = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            user u = user::parseuser(line);

            if (u.username == uname) {
                deleted = true;
                continue;
            }
            fout << u.toline() << endl;
        }

        fin.close();
        fout.close();
        replaceFile("temp.dat", "users.dat");

        cout << (deleted ? "User deleted.\n" : "User not found.\n");
    }

private:
    void updateUser(const string& oldusername, const string& newUsername, const string& newPassword, const string& role) {
        ifstream fin("users.dat");
        ofstream fout("temp.dat");
        string line;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            user u = user::parseuser(line);
            if (u.username == oldusername) {
                u.username = newUsername;
                u.password = newPassword;
                u.role = role;
            }
            fout << u.toline() << endl;
        }
        fin.close();
        fout.close();
        replaceFile("temp.dat", "users.dat");
    }

    void deleteUser(const string& username) {
        ifstream fin("users.dat");
        ofstream fout("temp.dat");
        string line;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            user u = user::parseuser(line);
            if (u.username != username) {
                fout << u.toline() << endl;
            }
        }
        fin.close();
        fout.close();
        replaceFile("temp.dat", "users.dat");
    }
};

int main() {
    roomFinder finder;
    loginsystem auth;
    user currentuser;

    int option;
    cout << "1. Register \n2. Login \nChoose option: ";
    cin >> option;

    if (option == 1) {
        auth.registeruser();
    }

    currentuser = auth.loginuser();
    if (currentuser.username.empty()) {
        cout << "Exitting.....\n";
        return 0;
    }
    int choice = -1;

    do {
        cout << "\n******* Room Finder System *********\n";
        if (currentuser.role == "Owner") {
            cout << "\n 1. Add Room (Owner)";
            cout << "\n 2. View All Rooms";
            cout << "\n 3. Search Rooms";
            cout << "\n 4. Book Room";
            cout << "\n 5. Confirm Booking";
            cout << "\n 6. Account Setting";
            cout << "\n 0. Exit";
            cout << "\n Enter Choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: finder.addRoom(); break;
                case 2: finder.viewAllRooms(); break;
                case 3: finder.searchRooms(); break;
                case 4: finder.bookRoom(); break;
                case 5: finder.confirmBooking(); break;
                case 6: auth.editAccount(currentuser); break;
                case 0: cout << "\nExiting...\n"; break;
                default: cout << "\n? Invalid Choice!\n";
            }
        } else if (currentuser.role == "Customer") {
            cout << "1. View All Rooms\n";
            cout << "2. Search Rooms\n";
            cout << "3. Book Room\n";
            cout << "4. Confirm Booking\n";
            cout << "5. Account setting\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            cin.ignore();
            switch (choice) {
                case 1: finder.viewAllRooms(); break;
                case 2: finder.searchRooms(); break;
                case 3: finder.bookRoom(); break;
                case 4: finder.confirmBooking(); break;
                case 5: auth.editAccount(currentuser); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid!\n";
            }
        } else if (currentuser.role == "Admin") {
            cout << "\n------ Admin Panel ------\n";
            cout << "1. View All Rooms\n";
            cout << "2. View All Users\n";
            cout << "3. Delete a User\n";
            cout << "4. Delete a Room\n";
            cout << "5. Change Room Status\n";
            cout << "6. Account Settings\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: finder.viewAllRooms(); break;
                case 2: auth.viewAllUsers(); break;
                case 3: auth.deleteUserByAdmin(); break;
                case 4: finder.deleteRoomByAdmin(); break;
                case 5: finder.changeRoomStatusAdmin(); break;
                case 6: auth.editAccount(currentuser); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid!\n";
            }
        } else {
            cout << "Unknown role. Exiting.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}

