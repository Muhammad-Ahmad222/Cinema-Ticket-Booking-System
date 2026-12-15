
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
#include <fstream>
#include <sstream>
using namespace std;

// ================= SEAT BASE CLASS =================

class Seat {
protected:
    char row;
    int number;
    bool booked;

public:
    Seat(char r, int n) {
        row = r;
        number = n;
        booked = false;
    }

    virtual double getPrice() = 0;
    virtual string getType() = 0;
    virtual char getSymbol() = 0;

    string getLabel() {
        return string(1, row) + to_string(number);
    }

    bool isBooked() {
        return booked;
    }

    void bookSeat() {
        booked = true;
    }

    void releaseSeat() {
        booked = false;
    }

    virtual ~Seat() {}
};

// ================= CHILD SEAT CLASSES =================

class StandardSeat : public Seat {
public:
    StandardSeat(char r, int n) : Seat(r, n) {}

    double getPrice() {
        return 800;
    }

    string getType() {
        return "Standard";
    }

    char getSymbol() {
        return 'S';
    }
};

class PremiumSeat : public Seat {
public:
    PremiumSeat(char r, int n) : Seat(r, n) {}

    double getPrice() {
        return 1300;
    }

    string getType() {
        return "Premium";
    }

    char getSymbol() {
        return 'P';
    }
};

class VIPSeat : public Seat {
public:
    VIPSeat(char r, int n) : Seat(r, n) {}

    double getPrice() {
        return 2000;
    }

    string getType() {
        return "VIP";
    }

    char getSymbol() {
        return 'V';
    }
};

// ================= MOVIE CLASS =================

class Movie {
private:
    int id;
    string title;
    string genre;
    int duration;

public:
    Movie() {
        id = 0;
        duration = 0;
    }

    void setMovie(int i, string t, string g, int d) {
        id = i;
        title = t;
        genre = g;
        duration = d;
    }

    int getId() {
        return id;
    }

    string getTitle() {
        return title;
    }

    void display() {
        cout << left << setw(5) << id
             << setw(25) << title
             << setw(15) << genre
             << duration << " minutes" << endl;
    }
};

// ================= SHOW CLASS =================

class Show {
private:
    int showId;
    Movie* movie;
    string hall;
    string time;
    Seat* seats[80];

public:
    Show() {
        movie = NULL;

        for (int i = 0; i < 80; i++) {
            seats[i] = NULL;
        }
    }

    void setShow(int id, Movie* m, string h, string t) {
        showId = id;
        movie = m;
        hall = h;
        time = t;

        for (int i = 0; i < 80; i++) {
            int rowNumber = i / 10;
            char rowLetter = 'A' + rowNumber;
            int seatNumber = (i % 10) + 1;

            if (rowNumber < 3) {
                seats[i] = new StandardSeat(rowLetter, seatNumber);
            }
            else if (rowNumber < 6) {
                seats[i] = new PremiumSeat(rowLetter, seatNumber);
            }
            else {
                seats[i] = new VIPSeat(rowLetter, seatNumber);
            }
        }
    }

    ~Show() {
        for (int i = 0; i < 80; i++) {
            delete seats[i];
        }
    }

    int getShowId() {
        return showId;
    }

    Movie* getMovie() {
        return movie;
    }

    string getHall() {
        return hall;
    }

    string getTime() {
        return time;
    }

    Seat* findSeat(string label) {
        if (label.length() < 2 || label.length() > 3) {
            return NULL;
        }

        label[0] = toupper(label[0]);

        if (label[0] < 'A' || label[0] > 'H') {
            return NULL;
        }

        int rowNumber = label[0] - 'A';
        int seatNumber = 0;

        for (int i = 1; i < label.length(); i++) {
            if (label[i] < '0' || label[i] > '9') {
                return NULL;
            }

            seatNumber = seatNumber * 10 + (label[i] - '0');
        }

        if (seatNumber < 1 || seatNumber > 10) {
            return NULL;
        }

        int index = rowNumber * 10 + seatNumber - 1;

        return seats[index];
    }

    int availableSeats() {
        int count = 0;

        for (int i = 0; i < 80; i++) {
            if (!seats[i]->isBooked()) {
                count++;
            }
        }

        return count;
    }

    void displaySeatMap() {
        cout << "\n             SCREEN\n\n";

        for (int i = 0; i < 80; i++) {
            if (i % 10 == 0) {
                cout << char('A' + i / 10) << "   ";
            }

            if (seats[i]->isBooked()) {
                cout << "[X] ";
            }
            else {
                cout << "[" << seats[i]->getSymbol() << "] ";
            }

            if (i % 10 == 9) {
                cout << endl;
            }
        }

        cout << "\nS = Standard | P = Premium"
             << " | V = VIP | X = Booked\n";
    }
};

// ================= BOOKING CLASS =================

class Booking {
private:
    int bookingId;
    string customerName;
    string phone;
    Show* show;
    Seat* selectedSeats[20];

    int ticketCount;
    double subtotal;
    double discount;
    double total;
    double refund;
    bool active;

public:
    Booking() {
        bookingId = 0;
        ticketCount = 0;
        subtotal = 0;
        discount = 0;
        total = 0;
        refund = 0;
        active = false;
        show = NULL;
    }

    void createBooking(int id, string name, string p,
                       Show* s, Seat* chosen[], int count) {

        bookingId = id;
        customerName = name;
        phone = p;
        show = s;
        ticketCount = count;

        subtotal = 0;

        for (int i = 0; i < count; i++) {
            selectedSeats[i] = chosen[i];

            subtotal = subtotal + chosen[i]->getPrice();
            chosen[i]->bookSeat();
        }

        if (count >= 4) {
            discount = subtotal * 10 / 100;
        }
        else {
            discount = 0;
        }

        total = subtotal - discount;
        refund = 0;
        active = true;
    }

    int getBookingId() {
        return bookingId;
    }

    string getPhone() {
        return phone;
    }

    bool isActive() {
        return active;
    }

    int getTicketCount() {
        return ticketCount;
    }

    double getTotal() {
        return total;
    }

    double getRefund() {
        return refund;
    }

    // Save one booking record in a text file.
    void saveToFile(ofstream& file) {
        file << bookingId << "|" << customerName << "|" << phone << "|"
             << show->getShowId() << "|" << ticketCount << "|";

        for (int i = 0; i < ticketCount; i++) {
            file << selectedSeats[i]->getLabel();
            if (i < ticketCount - 1) file << ",";
        }

        file << "|" << active << endl;
    }

    // Restore a cancelled booking without printing messages.
    void restoreCancelled() {
        for (int i = 0; i < ticketCount; i++) {
            selectedSeats[i]->releaseSeat();
        }
        active = false;
        refund = total * 90 / 100;
    }

    void printTicket() {
        cout << "\n====================================\n";
        cout << "       CINEMA BOOKING TICKET\n";
        cout << "====================================\n";

        cout << "Booking ID : " << bookingId << endl;
        cout << "Customer   : " << customerName << endl;
        cout << "Phone      : " << phone << endl;
        cout << "Movie      : " << show->getMovie()->getTitle() << endl;
        cout << "Hall       : " << show->getHall() << endl;
        cout << "Show Time  : " << show->getTime() << endl;

        cout << "\nSelected Seats:\n";

        for (int i = 0; i < ticketCount; i++) {
            cout << selectedSeats[i]->getLabel()
                 << " - " << selectedSeats[i]->getType()
                 << " - Rs " << selectedSeats[i]->getPrice()
                 << endl;
        }

        cout << "\nSubtotal : Rs " << subtotal << endl;
        cout << "Discount : Rs " << discount << endl;
        cout << "Total    : Rs " << total << endl;

        if (active) {
            cout << "Status   : CONFIRMED\n";
        }
        else {
            cout << "Status   : CANCELLED\n";
            cout << "Refund   : Rs " << refund << endl;
        }

        cout << "====================================\n";
    }

    void cancelBooking() {
        if (!active) {
            cout << "Booking already cancelled.\n";
            return;
        }

        refund = total * 90 / 100;

        for (int i = 0; i < ticketCount; i++) {
            selectedSeats[i]->releaseSeat();
        }

        active = false;

        cout << "\nBooking cancelled successfully!\n";
        cout << "90% Refund: Rs " << refund << endl;
    }
};

// ================= CINEMA SYSTEM CLASS =================

class CinemaSystem {
private:
    Movie movies[5];
    Show shows[5];
    Booking bookings[100];

    int bookingCount;
    int nextBookingId;
    string adminPassword;

    // Name must contain English letters and spaces only.
    bool isValidName(string name) {
        bool hasLetter = false;

        if (name.empty()) return false;

        for (int i = 0; i < name.length(); i++) {
            unsigned char ch = name[i];

            if (isalpha(ch)) {
                hasLetter = true;
            }
            else if (ch != ' ') {
                return false;
            }
        }

        return hasLetter;
    }

    // Phone number must contain exactly 11 digits.
    bool isValidPhone(string phone) {
        if (phone.length() != 11) return false;

        for (int i = 0; i < phone.length(); i++) {
            if (!isdigit((unsigned char)phone[i])) {
                return false;
            }
        }

        return true;
    }

    // Rewrite all bookings so new and cancelled bookings are both saved.
    void saveBookings() {
        ofstream file("bookings.txt");

        if (!file) {
            cout << "Error: Could not save bookings to file!\n";
            return;
        }

        for (int i = 0; i < bookingCount; i++) {
            bookings[i].saveToFile(file);
        }

        file.close();
    }

    // Load previous bookings when the program starts.
    void loadBookings() {
        ifstream file("bookings.txt");

        if (!file) return; // First run: file does not exist yet.

        string line;

        while (getline(file, line) && bookingCount < 100) {
            stringstream ss(line);
            string idText, name, phone, showText, countText, labelsText, activeText;

            if (!getline(ss, idText, '|') ||
                !getline(ss, name, '|') ||
                !getline(ss, phone, '|') ||
                !getline(ss, showText, '|') ||
                !getline(ss, countText, '|') ||
                !getline(ss, labelsText, '|') ||
                !getline(ss, activeText)) {
                continue;
            }

            int id = atoi(idText.c_str());
            int showId = atoi(showText.c_str());
            int count = atoi(countText.c_str());

            if (showId < 1 || showId > 5 || count < 1 || count > 20) {
                continue;
            }

            Seat* chosen[20];
            stringstream seatStream(labelsText);
            string label;
            bool validRecord = true;

            for (int i = 0; i < count; i++) {
                if (!getline(seatStream, label, ',')) {
                    validRecord = false;
                    break;
                }

                chosen[i] = shows[showId - 1].findSeat(label);

                if (chosen[i] == NULL || chosen[i]->isBooked()) {
                    validRecord = false;
                    break;
                }
            }

            if (!validRecord) continue;

            bookings[bookingCount].createBooking(
                id, name, phone, &shows[showId - 1], chosen, count
            );

            if (activeText == "0") {
                bookings[bookingCount].restoreCancelled();
            }

            bookingCount++;

            if (id >= nextBookingId) {
                nextBookingId = id + 1;
            }
        }

        file.close();
    }

public:

    CinemaSystem() {
        bookingCount = 0;
        nextBookingId = 1001;
        adminPassword = "admin123";

        // Initialize Movies

        movies[0].setMovie(1, "Interstellar", "Sci-Fi", 150);
        movies[1].setMovie(2, "The Last Laugh", "Comedy", 105);
        movies[2].setMovie(3, "Midnight Chase", "Action", 125);
        movies[3].setMovie(4, "The Exorcist", "Horror", 122);
        movies[4].setMovie(5, "IT", "Horror", 135);

        // Initialize Shows

        shows[0].setShow(1, &movies[0], "Hall 1", "10:00 AM");
        shows[1].setShow(2, &movies[1], "Hall 2", "02:00 PM");
        shows[2].setShow(3, &movies[2], "Hall 3", "06:00 PM");
        shows[3].setShow(4, &movies[3], "Hall 4", "08:00 PM");
        shows[4].setShow(5, &movies[4], "Hall 5", "10:00 PM");

        // Restore saved bookings from the previous program run.
        loadBookings();
    }

    void viewMovies() {
        cout << "\n========== AVAILABLE MOVIES ==========\n";

        cout << left << setw(5) << "ID"
             << setw(25) << "Movie"
             << setw(15) << "Genre"
             << "Duration\n";

        for (int i = 0; i < 5; i++) {
            movies[i].display();
        }
    }

    void viewShowtimes() {
        cout << "\n========== SHOWTIMES ==========\n";

        for (int i = 0; i < 5; i++) {
            cout << "Show ID: " << shows[i].getShowId()
                 << " | Movie: " << shows[i].getMovie()->getTitle()
                 << " | Hall: " << shows[i].getHall()
                 << " | Time: " << shows[i].getTime()
                 << " | Available Seats: "
                 << shows[i].availableSeats()
                 << "/80\n";
        }
    }

    void viewPrices() {
        cout << "\n========== SEAT PRICES ==========\n";

        cout << "Standard Seat : Rs 800\n";
        cout << "Premium Seat  : Rs 1300\n";
        cout << "VIP Seat      : Rs 2000\n";

        cout << "\nGroup Discount:\n";
        cout << "4 or more tickets = 10% discount\n";

        cout << "\nCancellation Refund = 90%\n";
    }

    Show* selectShow() {
        viewShowtimes();

        int id;
        cout << "\nEnter Show ID: ";
        cin >> id;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Show ID!\n";
            return NULL;
        }

        if (id < 1 || id > 5) {
            cout << "Invalid Show ID!\n";
            return NULL;
        }

        return &shows[id - 1];
    }

    void checkSeats() {
        Show* s = selectShow();

        if (s != NULL) {
            s->displaySeatMap();
        }
    }

    void bookTickets() {
        if (bookingCount >= 100) {
            cout << "Booking limit reached.\n";
            return;
        }

        Show* s = selectShow();

        if (s == NULL) {
            return;
        }

        string name, phone;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Keep asking until the customer enters a valid English name.
        while (true) {
            cout << "Enter Customer Name (English letters only): ";
            getline(cin, name);

            if (isValidName(name)) {
                break;
            }

            cout << "Invalid name! Use English letters and spaces only.\n";
        }

        // Keep asking until the customer enters exactly 11 digits.
        while (true) {
            cout << "Enter Phone Number (11 digits): ";
            getline(cin, phone);

            if (isValidPhone(phone)) {
                break;
            }

            cout << "Invalid phone number! Enter exactly 11 digits.\n";
        }

        s->displaySeatMap();

        int count;

        cout << "\nHow many tickets? (1-20): ";
        cin >> count;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            return;
        }

        if (count < 1 || count > 20 ||
            count > s->availableSeats()) {
            cout << "Invalid ticket quantity or not enough seats.\n";
            return;
        }

        Seat* chosen[20];

        for (int i = 0; i < count; i++) {
            string label;
            bool valid = false;

            while (!valid) {
                cout << "Enter seat " << i + 1 << ": ";
                cin >> label;

                Seat* seat = s->findSeat(label);

                if (seat == NULL) {
                    cout << "Invalid seat! Try again.\n";
                    continue;
                }

                if (seat->isBooked()) {
                    cout << "This seat is already booked!\n";
                    continue;
                }

                bool duplicate = false;

                for (int j = 0; j < i; j++) {
                    if (chosen[j] == seat) {
                        duplicate = true;
                    }
                }

                if (duplicate) {
                    cout << "You already selected this seat!\n";
                    continue;
                }

                chosen[i] = seat;
                valid = true;
            }
        }

        bookings[bookingCount].createBooking(
            nextBookingId,
            name,
            phone,
            s,
            chosen,
            count
        );

        cout << "\nBooking Successful!\n";

        bookings[bookingCount].printTicket();

        bookingCount++;
        nextBookingId++;

        saveBookings();
        cout << "Booking data saved in bookings.txt\n";
    }

    void viewBooking() {
        int id;

        cout << "Enter Booking ID: ";
        cin >> id;

        for (int i = 0; i < bookingCount; i++) {
            if (bookings[i].getBookingId() == id) {
                bookings[i].printTicket();
                return;
            }
        }

        cout << "Booking not found!\n";
    }

    void cancelBooking() {
        int id;
        string phone;

        cout << "Enter Booking ID: ";
        cin >> id;

        for (int i = 0; i < bookingCount; i++) {
            if (bookings[i].getBookingId() == id) {

                if (!bookings[i].isActive()) {
                    cout << "Booking already cancelled!\n";
                    return;
                }

                cout << "Enter registered phone number: ";
                cin >> phone;

                if (phone != bookings[i].getPhone()) {
                    cout << "Incorrect phone number!\n";
                    return;
                }

                bookings[i].printTicket();
                bookings[i].cancelBooking();

                saveBookings();
                cout << "Updated booking data saved in bookings.txt\n";

                return;
            }
        }

        cout << "Booking not found!\n";
    }

    void adminReport() {
        int active = 0;
        int cancelled = 0;
        int tickets = 0;

        double revenue = 0;
        double refunds = 0;

        for (int i = 0; i < bookingCount; i++) {
            if (bookings[i].isActive()) {
                active++;
                tickets += bookings[i].getTicketCount();
                revenue += bookings[i].getTotal();
            }
            else {
                cancelled++;
                revenue += bookings[i].getTotal();
                refunds += bookings[i].getRefund();
            }
        }

        cout << "\n========== ADMIN REPORT ==========\n";

        cout << "Total Bookings    : " << bookingCount << endl;
        cout << "Active Bookings   : " << active << endl;
        cout << "Cancelled Bookings: " << cancelled << endl;
        cout << "Tickets Sold      : " << tickets << endl;
        cout << "Total Refunds     : Rs " << refunds << endl;
        cout << "Net Revenue       : Rs " << revenue - refunds << endl;

        cout << "==================================\n";
    }

    void adminLogin() {
        string password;

        cout << "\nEnter Admin Password: ";
        cin >> password;

        if (password != adminPassword) {
            cout << "Wrong Password!\n";
            return;
        }

        cout << "\nAdmin Login Successful!\n";

        adminReport();
    }

    void run() {
        int choice;

        do {
            cout << "\n";
            cout << "====================================\n";
            cout << "     CINEMA TICKET BOOKING SYSTEM\n";
            cout << "====================================\n";

            cout << "1. View Movies\n";
            cout << "2. View Showtimes\n";
            cout << "3. Seat Types and Prices\n";
            cout << "4. Check Seat Availability\n";
            cout << "5. Book Tickets\n";
            cout << "6. View Booking\n";
            cout << "7. Cancel Booking\n";
            cout << "8. Admin Login\n";
            cout << "9. Exit\n";

            cout << "\nEnter Your Choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a valid number!\n";
                continue;
            }

            switch (choice) {
                case 1:
                    viewMovies();
                    break;

                case 2:
                    viewShowtimes();
                    break;

                case 3:
                    viewPrices();
                    break;

                case 4:
                    checkSeats();
                    break;

                case 5:
                    bookTickets();
                    break;

                case 6:
                    viewBooking();
                    break;

                case 7:
                    cancelBooking();
                    break;

                case 8:
                    adminLogin();
                    break;

                case 9:
                    cout << "\nThank you for using our system!\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
            }

        } while (choice != 9);
    }
};

// ================= MAIN FUNCTION =================

int main() {
    CinemaSystem cinema;

    cinema.run();

    return 0;
}
