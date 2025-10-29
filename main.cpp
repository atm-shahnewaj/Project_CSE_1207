#include <bits/stdc++.h>
#include <conio.h>
using namespace std;

void menu();

class user
{
private:
    string name;
    string pass;
    string empid;
    string phone;
    string email;
public:
    user() {}
    user(string n, string p, string e, string ph, string em) : name(n), pass(p), empid(e), phone(ph), email(em) {}
    friend class hotel;
    bool operator==(const user& other)
    {
        return name == other.name && pass == other.pass;
    }
};

class hotel
{
public:
    bool register_user()
    {
        system("cls");
        string uname, upass, empid, phone, email;
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\t\t Registration Screen\n";
        cout << "\t\t============\n";
        cout << "\t\t Enter username      : ";
        cin >> uname;
        cout << "\t\t Enter employee ID   : ";
        cin >> empid;
        cout << "\t\t Enter phone number  : ";
        cin >> phone;
        cout << "\t\t Enter email address : ";
        cin >> email;
        cout << "\t\t Enter password (min 8 chars) : ";
        upass = get_hidden_password();
        if (upass.length() < 8)
        {
            cout << "\n\t\t Registration failed: Password too short\n";
            cout << "\n\t\t Press any key to return to main menu...\n";
            _getch();
            return false;
        }
        ofstream file("users.txt", ios::app);
        file << uname << " " << upass << " " << empid << " " << phone << " " << email << "\n";
        file.close();
        cout << "\n\t\t Registration successful\n";
        cout << "\n\t\t Press any key to return to main menu...\n";
        _getch();
        return true;
    }

    bool login_user()
    {
        system("cls");
        string uname, upass;
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\t\t Login Screen\n";
        cout << "\t\t============\n";
        cout << "\t\t Enter username : ";
        cin >> uname;
        cout << "\t\t Enter password : ";
        upass = get_hidden_password();
        user input(uname, upass, "", "", "");
        ifstream file("users.txt");
        string n, p, e, ph, em;
        while (file >> n >> p >> e >> ph >> em)
        {
            user stored(n, p, e, ph, em);
            if (input == stored)
            {
                return true;
            }
        }
        cout << "\n\t\t Invalid credentials\n";
        cout << "\n\t\t Press any key to return to main menu...\n";
        _getch();
        return false;
    }

private:
    string get_hidden_password()
    {
        string pass = "";
        char ch;
        while ((ch = _getch()) != '\r')
        {
            if (ch == '\b')
            {
                if (!pass.empty())
                {
                    pass.pop_back();
                    cout << "\b \b";
                }
            }
            else
            {
                pass += ch;
                cout << '*';
            }
        }
        return pass;
    }
};



class Guest
{
private:
    string name, number, nid, email, address;
    string room, checkIn, checkOut;

public:
    Guest()
    {
        checkOut = "Not Applicable";
    }

    void inputData()
    {
        system("cls");
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n";
        cout << "\nEnter guest information:-\n\n";
        cin.ignore();

        cout << "\tName: ";
        getline(cin, name);
        cout << "\tPhone Number: ";
        getline(cin, number);
        cout << "\tNID Number: ";
        getline(cin, nid);
        cout << "\tEmail: ";
        getline(cin, email);
        cout << "\tAddress: ";
        getline(cin, address);
        cout << "\tRoom Number: ";
        getline(cin, room);
        cout << "\tCheck-in Date: ";
        getline(cin, checkIn);
        checkOut = "Not Applicable";
    }

    void saveToFile()
    {
        ofstream file("guest.txt", ios::app);
        if (!file)
        {
            cerr << "Error opening file.\n";
            _getch();
            return;
        }
        file << name << "|" << number << "|" << nid << "|" << email << "|" << address << "|"
             << room << "|" << checkIn << "|" << checkOut << "\n";
        file.close();
        cout << "\n\tSuccessfully Checked-in guest\n";
        _getch();
    }

    static void checkOutGuest()
    {
        system("cls");
        string roomNum;
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\tEnter room no.: ";
        cin >> roomNum;

        ifstream inFile("guest.txt");
        ofstream outFile("temp.txt");
        bool found = false;
        string line;

        while (getline(inFile, line))
        {
            stringstream ss(line);
            Guest g;
            getline(ss, g.name, '|');
            getline(ss, g.number, '|');
            getline(ss, g.nid, '|');
            getline(ss, g.email, '|');
            getline(ss, g.address, '|');
            getline(ss, g.room, '|');
            getline(ss, g.checkIn, '|');
            getline(ss, g.checkOut, '|');

            if (g.room == roomNum && g.checkOut == "Not Applicable")
            {
                cout << "\n\tGuest Info:\n" << g;
                cout << "\n\tEnter Check-out date: ";
                cin.ignore();
                getline(cin, g.checkOut);
                found = true;
            }

            outFile << g.name << "|" << g.number << "|" << g.nid << "|" << g.email << "|" << g.address << "|"
                    << g.room << "|" << g.checkIn << "|" << g.checkOut << "\n";
        }

        inFile.close();
        outFile.close();
        remove("guest.txt");
        rename("temp.txt", "guest.txt");

        if (found)
            cout << "\n\tCheck-out Successful\n";
        else
            cout << "\n\tNo guest found in this room.\n";

        _getch();
    }

    friend ostream& operator<<(ostream& os, const Guest& g)
    {
        os << "\tName: " << g.name << "\n";
        os << "\tPhone Number: " << g.number << "\n";
        os << "\tNID Number: " << g.nid << "\n";
        os << "\tEmail: " << g.email << "\n";
        os << "\tAddress: " << g.address << "\n";
        os << "\tRoom Number: " << g.room << "\n";
        os << "\tCheck-in Date: " << g.checkIn << "\n";
        os << "\tCheck-out Date: " << g.checkOut << "\n";
        return os;
    }

    bool operator==(const string& roomNum) const
    {
        return room == roomNum;
    }
};


    void returnToMenu();

    class Room
{
    string number;
    string capacity;
    string rent;

public:
    Room() {}
    Room(string num, string cap, string r) : number(num), capacity(cap), rent(r) {}

    friend class RoomManager;

    bool operator==(const string& roomNum) const
    {
        return number == roomNum;
    }

    bool operator!=(const string& roomNum) const
    {
        return number != roomNum;
    }

    friend ostream& operator<<(ostream& os, const Room& r)
    {
        os << "\tRoom Number: " << r.number << "\n";
        os << "\tCapacity: " << r.capacity << "\n";
        os << "\tRent (per day): " << r.rent << "\n";
        return os;
    }
};

class RoomManager
{
public:
    void room_menu()
    {
        system("cls");
        int choice;
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\t\t1. Show Available Rooms\n";
        cout << "\t\t2. Check Availability\n";
        cout << "\t\t3. Add Room\n";
        cout << "\t\t4. Delete Room\n";
        cout << "\t\t5. Exit\n";
        cout << "\t\t6. Main menu\n";
        cout << "\n\t\tEnter an option: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            showAllRooms();
            break;
        case 2:
            searchRoom();
            break;
        case 3:
            addRoom();
            break;
        case 4:
            deleteRoom();
            break;
        case 5:
            exit(0);
        case 6:
            menu();
        default:
            cout << "\n\t\tInvalid option\n";
            menu();
        }
    }

    void showAllRooms()
    {
        system("cls");
        ifstream file("room.txt");
        string line;
        int count = 0;

        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\tSl.\tRoom Number\tCapacity\tRent (Per Day)\n\n";

        while (getline(file, line))
        {
            stringstream ss(line);
            string num, cap, rent;
            getline(ss, num, '|');
            getline(ss, cap, '|');
            getline(ss, rent, '|');

            cout << "\t" << ++count << "\t" << num << "\t\t" << cap << "\t\t" << rent << "\n\n";
        }

        file.close();
        if (count == 0)
            cout << "\tNo Rooms Available\n";

        returnToMenu();
    }

    void searchRoom()
{
    system("cls");
    string roomNum;
    cout << "\n\tEnter Room Number: ";
    getline(cin, roomNum);

    ifstream file("room.txt");
    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);
        string num, cap, rent;
        getline(ss, num, '|');
        getline(ss, cap, '|');
        getline(ss, rent, '|');

        Room r(num, cap, rent);
        if (r == roomNum)
        {
            cout << "\n\tRoom Available\n\n" << r;
            found = true;
            break;
        }
    }

    file.close();
    if (!found)
        cout << "\n\tRoom Not Found\n";

    returnToMenu();
}

    void addRoom()
    {
        system("cls");
        string num, cap, rent;
        cout << "\n\tEnter Room Details:\n";
        cout << "\tRoom Number: ";
        getline(cin, num);
        cout << "\tCapacity: ";
        getline(cin, cap);
        cout << "\tRent (per day): ";
        getline(cin, rent);

        ofstream file("room.txt", ios::app);
        if (!file)
        {
            cerr << "\n\tError opening file.\n";
            return;
        }

        file << num << "|" << cap << "|" << rent << "\n";
        file.close();

        cout << "\n\tRoom Added Successfully\n";
        returnToMenu();
    }

    void deleteRoom()
    {
        system("cls");
        string roomNum;
        cout << "\n\tEnter Room Number to Delete: ";
        getline(cin, roomNum);

        ifstream file("room.txt");
        ofstream temp("temp.txt");
        string line;
        bool deleted = false;

        while (getline(file, line))
        {
            stringstream ss(line);
            string num, cap, rent;
            getline(ss, num, '|');
            getline(ss, cap, '|');
            getline(ss, rent, '|');

            if (num == roomNum)
            {
                deleted = true;
                continue;
            }

            temp << num << "|" << cap << "|" << rent << "\n";
        }

        file.close();
        temp.close();
        remove("room.txt");
        rename("temp.txt", "room.txt");

        if (deleted)
            cout << "\n\tRoom Deleted Successfully\n";
        else
            cout << "\n\tRoom Not Found\n";

        returnToMenu();
    }



private:
    void returnToMenu()
    {
        char choice;
        cout << "\n\tReturn to main menu? (y/n): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'y' || choice == 'Y')
            room_menu();
        else
            exit(0);
    }
};




class Guest_info
{
private:
    string name, number, nid, address, email, room, in, out;

public:
    string get_name() { return name; }
    string get_number() { return number; }
    string get_nid() { return nid; }
    string get_address() { return address; }
    string get_email() { return email; }
    string get_room() { return room; }
    string get_in() { return in; }
    string get_out() { return out; }

    void set_name(string val) { name = val; }
    void set_number(string val) { number = val; }
    void set_nid(string val) { nid = val; }
    void set_address(string val) { address = val; }
    void set_email(string val) { email = val; }
    void set_room(string val) { room = val; }
    void set_in(string val) { in = val; }
    void set_out(string val) { out = val; }

    // Load from line
    void fromLine(const string& line)
    {
        stringstream ss(line);
        getline(ss, name, '|');
        getline(ss, number, '|');
        getline(ss, nid, '|');
        getline(ss, email, '|');
        getline(ss, address, '|');
        getline(ss, room, '|');
        getline(ss, in, '|');
        getline(ss, out, '|');
    }


    string toLine() const
    {
        return name + "|" + number + "|" + nid + "|" + email + "|" + address + "|" +
               room + "|" + in + "|" + out;
    }


    Guest_info& operator=(const Guest_info& other)
    {
        if (this != &other)
        {
            name = other.name;
            number = other.number;
            nid = other.nid;
            address = other.address;
            email = other.email;
            room = other.room;
            in = other.in;
            out = other.out;
        }
        return *this;
    }

    bool operator<(const Guest_info& other) const
    {
        int d1, m1, y1, d2, m2, y2;
        char dot;

        stringstream ss1(in);
        ss1 >> d1 >> dot >> m1 >> dot >> y1;

        stringstream ss2(other.in);
        ss2 >> d2 >> dot >> m2 >> dot >> y2;

        if (y1 != y2) return y1 < y2;
        if (m1 != m2) return m1 < m2;
        return d1 < d2;
    }
};

void all_info()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";

    vector<Guest_info> guests;
    string line;

    ifstream fp("guest.txt");
    if (!fp.is_open())
    {
        cout << "\tNO Guest_info Found\n";
        return;
    }

    while (getline(fp, line))
    {
        Guest_info temp;
        temp.fromLine(line);
        guests.push_back(temp);
    }
    fp.close();

    sort(guests.begin(), guests.end());

    for (size_t i = 0; i < guests.size(); ++i)
    {
        cout << "\tGuest " << i + 1 << ":\n\n";
        cout << "\t\tName: " << guests[i].get_name() << "\n";
        cout << "\t\tPhone Number: " << guests[i].get_number() << "\n";
        cout << "\t\tNID Number: " << guests[i].get_nid() << "\n";
        cout << "\t\tEmail: " << guests[i].get_email() << "\n";
        cout << "\t\tAddress: " << guests[i].get_address() << "\n";
        cout << "\t\tRoom Number: " << guests[i].get_room() << "\n";
        cout << "\t\tCheck-in Date: " << guests[i].get_in() << "\n";
        cout << "\t\tCheck-out Date: " << guests[i].get_out() << "\n\n";
    }

    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    cin.ignore();
    if (x == 'y' || x == 'Y') menu();
    else exit(0);
}





void search_num()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n\n";
    cout << "\tEnter contact number of guest: ";
    string contact_num;
    cin >> contact_num;

    Guest_info sample;
    int y = 1;
    string line;

    ifstream fp("guest.txt");
    if (!fp.is_open())
    {
        cout << "\n\t\tNo Guest_info Found\n";
        return;
    }

    while (getline(fp, line))
    {
        sample.fromLine(line);
        if (contact_num == sample.get_number())
        {
            cout << "\tGuest " << y++ << ":\n\n";
            cout << "\t\tName: " << sample.get_name() << "\n";
            cout << "\t\tPhone Number: " << sample.get_number() << "\n";
            cout << "\t\tNID Number: " << sample.get_nid() << "\n";
            cout << "\t\tEmail: " << sample.get_email() << "\n";
            cout << "\t\tAddress: " << sample.get_address() << "\n";
            cout << "\t\tRoom Number: " << sample.get_room() << "\n";
            cout << "\t\tCheck-in Date: " << sample.get_in() << "\n";
            cout << "\t\tCheck-out Date: " << sample.get_out() << "\n\n";
        }
    }

    fp.close();
    if (y == 1) cout << "\n\t\tNo Guest_info Found\n";
    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    cin.ignore();
    if (x == 'y' || x == 'Y') menu();
    else exit(0);
}




void search_name()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n\n";
    cout << "\tEnter name of guest: ";
    string name;
    cin.ignore();
    getline(cin, name);

    Guest_info sample;
    int y = 1;
    string line;

    ifstream fp("guest.txt");
    if (!fp.is_open())
    {
        cout << "\n\t\tNo Guest_info Found\n";
        return;
    }

    while (getline(fp, line))
    {
        sample.fromLine(line);
        if (name == sample.get_name())
        {
            cout << "\tGuest " << y++ << ":\n\n";
            cout << "\t\tName: " << sample.get_name() << "\n";
            cout << "\t\tPhone Number: " << sample.get_number() << "\n";
            cout << "\t\tNID Number: " << sample.get_nid() << "\n";
            cout << "\t\tEmail: " << sample.get_email() << "\n";
            cout << "\t\tAddress: " << sample.get_address() << "\n";
            cout << "\t\tRoom Number: " << sample.get_room() << "\n";
            cout << "\t\tCheck-in Date: " << sample.get_in() << "\n";
            cout << "\t\tCheck-out Date: " << sample.get_out() << "\n\n";
        }
    }

    fp.close();
    if (y == 1) cout << "\n\t\tNo Guest_info Found\n";
    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    cin.ignore();
    if (x == 'y' || x == 'Y') menu();
    else exit(0);
}


void edit_info()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n\n";
    cout << "\tEnter room no.: ";
    string room_num;
    cin >> room_num;
    cout << "\tEnter check-in date: ";
    string checkin;
    cin.ignore();
    getline(cin, checkin);

    Guest_info sample;
    string line;
    bool edited = false;

    ifstream fp("guest.txt");
    ofstream tmp("temp.txt");

    while (getline(fp, line))
    {
        sample.fromLine(line);
        if (sample.get_room() == room_num && sample.get_in() == checkin)
        {
            cout << "\n\tGuest info:\n\n";
            cout << "\t\tName: " << sample.get_name() << "\n";
            cout << "\t\tPhone Number: " << sample.get_number() << "\n";
            cout << "\t\tNID Number: " << sample.get_nid() << "\n";
            cout << "\t\tEmail: " << sample.get_email() << "\n";
            cout << "\t\tAddress: " << sample.get_address() << "\n";
            cout << "\t\tRoom Number: " << sample.get_room() << "\n";
            cout << "\t\tCheck-in Date: " << sample.get_in() << "\n";
            cout << "\t\tCheck-out Date: " << sample.get_out() << "\n\n";

            string input;
            cout << "\t\tEnter new name(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_name(input);

            cout << "\t\tEnter new Phone number(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_number(input);

            cout << "\t\tEnter new NID(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_nid(input);

            cout << "\t\tEnter new Email(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_email(input);

            cout << "\t\tEnter new Address(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_address(input);

            cout << "\t\tEnter new Room number(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_room(input);

            cout << "\t\tEnter new Check-in date(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_in(input);

            cout << "\t\tEnter new Check-out date(* to skip): ";
            getline(cin, input);
            if (input != "*") sample.set_out(input);

            edited = true;
        }
        tmp << sample.toLine() << "\n";
    }

    fp.close();
    tmp.close();
    remove("guest.txt");
    rename("temp.txt", "guest.txt");

    cout << (edited ? "\n\tEdit Successful\n" : "\n\tNo guest found\n");
    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    cin.ignore();
    if (x == 'y' || x == 'Y') menu();
    else exit(0);
}


void delete_info()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n\n";
    cout << "\tEnter room no.: ";
    string room_num;
    cin >> room_num;

    cout << "\tEnter check-in date: ";
    string checkin;
    cin.ignore();
    getline(cin, checkin);

    ifstream fp("guest.txt");
    if (!fp.is_open())
    {
        cout << "\n\tError opening guest.txt\n";
        return;
    }

    ofstream tmp("temp.txt");
    if (!tmp.is_open())
    {
        cout << "\n\tError creating temp.txt\n";
        fp.close();
        return;
    }

    string line;
    bool deleted = false;

    while (getline(fp, line))
    {
        Guest_info sample;
        sample.fromLine(line);

        if (sample.get_room() == room_num && sample.get_in() == checkin)
        {
            deleted = true;
            continue;
        }

        tmp << sample.toLine() << "\n";
    }

    fp.close();
    tmp.close();

    remove("guest.txt");
    rename("temp.txt", "guest.txt");

    cout << (deleted ? "\n\tDelete Successful\n" : "\n\tNo guest found\n");

    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    cin.ignore();

    if (x == 'y' || x == 'Y')
    {
        menu();
    }
    else
    {
        exit(0);
    }
}




void info()
{
    system("cls");

    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n\n";
    cout << "1.  Show all info" << endl;
    cout << "2.  Search by contact no." << endl;
    cout << "3.  Search by name" << endl;
    cout << "4.  Delete info" << endl;
    cout << "5.  Edit info" << endl;
    cout << "5.  Main menu" << endl;

    cout << "\nEnter an option : ";

    int z;
    cin >> z;

    switch (z)
    {
    case 1:
        all_info();
        break;

    case 2:
        search_num();
        break;

    case 3:
        search_name();
        break;

    case 4:
        delete_info();
        break;

    case 5:
        edit_info();
        break;

    case 6:
        menu();
        break;

    default :
        system("clear");
        menu();
    }
}





class Reservation
{
private:
    string name;
    string number;
    string room;
    string checkin;
    string time;

public:
    Reservation() {}
    Reservation(string n, string num, string r, string in, string t)
        : name(n), number(num), room(r), checkin(in), time(t) {}

    string get_name() const { return name; }
    string get_number() const { return number; }
    string get_room() const { return room; }
    string get_checkin() const { return checkin; }
    string get_time() const { return time; }

    void set_name(string n) { name = n; }
    void set_number(string n) { number = n; }
    void set_room(string r) { room = r; }
    void set_checkin(string c) { checkin = c; }
    void set_time(string t) { time = t; }


    bool operator==(const Reservation& r) const
    {
        return (room == r.room && checkin == r.checkin);
    }


    Reservation operator+(const Reservation& other) const
    {
        Reservation merged;
        merged.name = name + " & " + other.name;
        merged.number = number + ", " + other.number;
        merged.room = room;
        merged.checkin = checkin;
        int total_days = stoi(time) + stoi(other.time);
        merged.time = to_string(total_days);
        return merged;
    }


    friend class ReservationManager;
    friend Reservation parseReservation(const string& line);
};


class ReservationManager
{
public:
    void new_reservation();
    void all_reservation();
    void delete_reservation();
    void res_menu();
};

Reservation parseReservation(const string& line)
{
    Reservation r;
    stringstream ss(line);
    getline(ss, r.name, '|');
    getline(ss, r.number, '|');
    getline(ss, r.room, '|');
    getline(ss, r.checkin, '|');
    getline(ss, r.time, '|');
    return r;
}



void ReservationManager::new_reservation()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
    cout << "\tEnter Guest Information:\n\n";

    Reservation newRes;
    cin.ignore();
    cout << "\tGuest Name: ";
    getline(cin, newRes.name);
    cout << "\tContact Number: ";
    getline(cin, newRes.number);
    cout << "\tRoom Number: ";
    getline(cin, newRes.room);
    cout << "\tArrival Date: ";
    getline(cin, newRes.checkin);
    cout << "\tStaying Period (days): ";
    getline(cin, newRes.time);

    ofstream fp("reservation.txt", ios::app);
    if (!fp)
    {
        cout << "Error opening file.\n";
        return;
    }
    fp << newRes.name << "|" << newRes.number << "|" << newRes.room << "|"
       << newRes.checkin << "|" << newRes.time << "\n";
    fp.close();

    cout << "\n\tReservation Successful!";
    cout << "\n\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    if (x == 'Y' || x == 'y') res_menu();
    else exit(0);
}

void ReservationManager::all_reservation()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";

    ifstream fp("reservation.txt");
    if (!fp)
    {
        cout << "\tNo Reservation Found.\n";
    }
    else
    {
        string line;
        int count = 1;
        while (getline(fp, line))
        {
            Reservation sample = parseReservation(line);
            cout << "\tReservation " << count++ << ":\n";
            cout << "\t\tName: " << sample.get_name() << "\n";
            cout << "\t\tContact Number: " << sample.get_number() << "\n";
            cout << "\t\tRoom Number: " << sample.get_room() << "\n";
            cout << "\t\tArrival Date: " << sample.get_checkin() << "\n";
            cout << "\t\tStaying Period: " << sample.get_time() << " days\n\n";
        }
        if (count == 1) cout << "\tNo Reservation Found.\n";
        fp.close();
    }

    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    if (x == 'Y' || x == 'y') res_menu();
    else exit(0);
}

void ReservationManager::delete_reservation()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
    cout << "\tEnter room number: ";
    string room_num;
    cin >> room_num;
    cout << "\tEnter Arrival date: ";
    string checkin;
    cin.ignore();
    getline(cin, checkin);

    Reservation target;
    target.set_room(room_num);
    target.set_checkin(checkin);

    ifstream fp("reservation.txt");
    if (!fp)
    {
        cout << "\n\tNo Reservation File Found.\n";
        return;
    }

    ofstream tmp("temp.txt");
    string line;
    bool found = false;

    while (getline(fp, line))
    {
        Reservation temp = parseReservation(line);
        if (temp == target)
        {
            found = true;
            continue;
        }
        tmp << temp.get_name() << "|" << temp.get_number() << "|" << temp.get_room() << "|"
            << temp.get_checkin() << "|" << temp.get_time() << "\n";
    }

    fp.close();
    tmp.close();
    remove("reservation.txt");
    rename("temp.txt", "reservation.txt");

    cout << (found ? "\n\tDelete Successful!\n" : "\n\tNo Reservation Found.\n");
    cout << "\n\tMain menu?(y/n): ";
    char x;
    cin >> x;
    if (x == 'Y' || x == 'y') res_menu();
    else exit(0);
}

void ReservationManager::res_menu()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
    cout << "\t\t1. New Reservation\n";
    cout << "\t\t2. Show All Reservations\n";
    cout << "\t\t3. Delete Reservation\n";
    cout << "\t\t4. Exit\n";
    cout << "\t\t5. Main Menu\n";
    cout << "\n\tEnter an option: ";

    int choice;
    cin >> choice;

    switch (choice)
    {
    case 1:
        new_reservation();
        break;
    case 2:
        all_reservation();
        break;
    case 3:
        delete_reservation();
        break;
    case 4:
        exit(0);
    case 5:
        menu();
    default:
        menu();
    }
}

void menu()
{
    system("cls");
    cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
    cout << "\t\t Main Menu\n";
    cout << "\t\t============\n";
    cout << "\t\t 1. Check In\n";
    cout << "\t\t 2. Check Out\n";
    cout << "\t\t 3. Available Rooms\n";
    cout << "\t\t 4. Guest Information\n";
    cout << "\t\t 5. Reservation\n";
    cout << "\t\t 6. Exit\n";
    cout << "\t\t============\n\n";
    cout << "\t\t Enter an option : ";
}



int main()
{
       std::cout << "\033[1;32m";

    hotel h;
    int choice;
    bool showMessage = false;
    string message = "";

    while (true)
    {
        if (showMessage)
        {
            cout << "\n\t\t " << message << "\n";
            showMessage = false;
        }
        system("cls");
        cout << "\n\n\t\t******** HOTEL MANAGEMENT SYSTEM ********\n\n";
        cout << "\t\t Welcome\n";
        cout << "\t\t============\n";
        cout << "\t\t 1. Register\n";
        cout << "\t\t 2. Login\n";
        cout << "\t\t 3. Exit\n";
        cout << "\t\t============\n\n";
        cout << "\t\t Enter choice : ";
        cin >> choice;

        if (choice == 1)
        {
            bool success = h.register_user();
            message = success ? "Registration successful" : "Registration failed";
            showMessage = true;
        }
        else if (choice == 2)
        {
            if (h.login_user())
            {
                while (true)
                {
                    menu();
                    int opt;
                    cin >> opt;
                    if (opt == 1)
                    {
                        Guest g;
                        g.inputData();
                        g.saveToFile();

                    }

                    else if (opt == 2)
                    {
                        Guest::checkOutGuest();
                    }

                    else if (opt == 3)
                    {
                        RoomManager manager;
                        manager.room_menu();

                    }
                    else if (opt == 4)
                        info();
                    else if (opt == 5)
                    {
                        ReservationManager manager;
                        manager.res_menu();
                    }
                    else if (opt == 6)
                        break;
                    else
                        cout << "\n\t\t Invalid option\n";
                }
                break;
            }
            else
            {
                message = "Invalid credentials";
                showMessage = true;
            }
        }
        else if (choice == 3)
        {
            break;
        }
        else
        {
            message = "Invalid option";
            showMessage = true;
        }
    }

    system("cls");
    cout << "\n\t\t Program Terminated\n";
    return 0;
}
