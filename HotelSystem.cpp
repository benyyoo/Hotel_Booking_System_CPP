#include<iostream>
#include<string>
#include<vector>
#include<iomanip>

using namespace std;

class Room {

    int number;
    string type;
    double price;
    bool available;

public:

    Room(int number, string type, double price){
         this->number=number;
        this->type=type;
        this->price=price;
        this->available=true;
    }

    int getNumber() const {
        return number;
    }

    string getType() const {
        return type;
    }

    double getPrice() const {
        return price;
    }

    bool isAvailable() const {
        return available;
    }

    void occupyRoom() {
        available = false;
    }

    void releaseRoom() {
        available = true;
    }
};

class Hotel {

    string name;
    string location;
    double rating;
    vector<Room> rooms;

public:

    Hotel(string name, string location, double rating){
        this->name=name;
        this->location=location;
        this->rating=rating;
    }

    string getName() const {
        return name;
    }

    void showRooms() const {
        cout << "===== " << name << " =====" << endl;
        cout << "Location: " << location << endl;
        cout << "Rating: " << rating << endl;

        for (const Room& r : rooms) {
            cout << "Room " << r.getNumber()
                 << " | " << r.getType()
                 << " | " << r.getPrice() << " $"
                 << " | " << (r.isAvailable() ? "Available" : "Taken")
                 << endl;
        }
    }

    void addRoom(int number, string type, double price) {
        rooms.push_back(Room(number, type, price));
    }

    Room* findRoom(int roomNumber) {
        for (Room& r : rooms) {
            if (r.getNumber() == roomNumber && r.isAvailable()) {
                return &r;
            }
        }
        return nullptr;
    }
};

class Booking {

    static int nextId;
    int id;
    string hotelName;
    int roomNumber;
    string roomType;
    int numberNights;
    double totalPrice;
    Room* room;

public:
    Booking(string hotelName, Room* room, int numberNights){
        
        this->id = nextId++;
        this->hotelName = hotelName;
        this->room = room;                   
        this->roomNumber = room->getNumber();
        this->roomType = room->getType();
        this->numberNights = numberNights;
        this->totalPrice = room->getPrice() * numberNights;

    }

    int getId() const {
        return id;
    }

    Room* getRoom() const {
        return room;
    }

    void showDetails() const {
        cout << "Reservation #" << id << endl;
        cout << "Hotel: " << hotelName << endl;
        cout << "Room number: " << roomNumber << endl;
        cout << "Room type: " << roomType << endl;
        cout << "Number of nights: " << numberNights << endl;
        cout << "Total price: " << totalPrice << " $" << endl;
    }
};

int Booking::nextId = 1001;

class User {

    string name;
    string surname;
    string email;
    string password;

    vector<Booking> reservation;

public:

    User(string name, string surname, string email, string password){
        this->name=name;
        this->surname=surname;
        this->email=email;
        this->password=password;
        }

    void addReservation(Booking b) {
        reservation.push_back(b);
        }

    void showReservation() const {

        if (reservation.empty()) {
            cout << "No reservations found." << endl;
            return;
        }

        for (const Booking& b : reservation) {
            b.showDetails();
        }
    }

    bool authenticate(const string& e, const string& p) const {
        return email == e && password == p;
    }

    bool cancelReservation(int id) {

        for (int i = 0; i < (int)reservation.size(); i++) {

            if (reservation[i].getId() == id) {

                // Release room again
                reservation[i].getRoom()->releaseRoom();

                reservation.erase(reservation.begin() + i);

                return true;
            }
        }

        return false;
    }
};

bool login(User& user) {

    for (int i = 1; i <= 3; i++) {

        string email;
        string pass;

        cout << "Email: ";
        cin >> email;

        cout << "Password: ";
        cin >> pass;

        if (user.authenticate(email, pass)) {
            cout << "WELCOME!" << endl;
            return true;
        }

        cout << "Wrong email or password! Attempt " << i << "/3" << endl;
    }

    return false;
}

int main() {

    vector<Hotel> hotels;

    Hotel h1("Hotel Europe", "Sarajevo, Centar", 4.8);

    h1.addRoom(101, "Single Room", 85.00);
    h1.addRoom(102, "Double Room", 120.00);
    h1.addRoom(103, "Suite", 250.00);

    hotels.push_back(h1);

    Hotel h2("Swissotel", "Sarajevo", 4.9);

    h2.addRoom(201, "Single Room", 150.00);
    h2.addRoom(202, "Luxury Suite", 400.00);

    hotels.push_back(h2);

    string name;
    string surname;
    string email;
    string pass;

    cout << "===== CREATE ACCOUNT ====="<<endl;

    cout << "Name: ";
    cin >> name;

    cout << "Surname: ";
    cin >> surname;

    cout << "Email: ";
    cin >> email;

    cout << "Password: ";
    cin >> pass;

    User user(name, surname, email, pass);

    if (!login(user)) {
        return 0;
    }

    int choice;

    do {

        cout << "===== HOTEL MENU =====" << endl;
        cout << "1. Show hotels" << endl;
        cout << "2. Reserve a room" << endl;
        cout << "3. My reservations" << endl;
        cout << "4. Cancel reservation" << endl;
        cout << "0. Quit" << endl;

        cin >> choice;

        if (choice == 1) {

            for (int i = 0; i < hotels.size(); i++) {

                cout << "\nHotel " << i + 1 << endl;
                hotels[i].showRooms();
            }
        }

        else if (choice == 2) {

            int hotelChoice;

            cout << "Which hotel do you want: ";
            cin >> hotelChoice;

            int hotelIndex = hotelChoice - 1;

            // Validation
            if (hotelIndex < 0 || hotelIndex >= hotels.size()) {
                cout << "Invalid hotel selection!" << endl;
                continue;
            }

            hotels[hotelIndex].showRooms();

            int roomChoice;

            cout << "What room do you want: ";
            cin >> roomChoice;

            Room* selectedRoom = hotels[hotelIndex].findRoom(roomChoice);

            if (!selectedRoom) {
                cout << "Room does not exist or is already taken!" << endl;
            }

            else {

                int nights;

                cout << "Number of nights: ";
                cin >> nights;

                if (nights <= 0) {
                    cout << "Invalid number of nights!" << endl;
                    continue;
                }

                Booking b(hotels[hotelIndex].getName(), selectedRoom, nights);

                selectedRoom->occupyRoom();

                user.addReservation(b);

                cout << "Reservation successful!" << endl;
            }
        }

        else if (choice == 3) {
            user.showReservation();
        }

        else if (choice == 4) {

            int reservationId;

            cout << "Insert reservation ID: ";
            cin >> reservationId;

            if (user.cancelReservation(reservationId)) {
                cout << "Reservation canceled successfully." << endl;
            }

            else {
                cout << "Reservation not found." << endl;
            }
        }

    } while (choice != 0);

    cout << "Thank you for using the Hotel Booking System!" << endl;

    return 0;
}