#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const int MAX_ROOMS = 100;
const int MAX_STUDENTS = 200;

struct Room {
    int roomID;
    string roomType;
    double monthlyFee;
    int maxOccupants;
    int currentOccupants;
};

struct Student {
    int studentID;
    string studentName;
    int age;
    string contactNumber;
    string school;
    int roomID;
};

void saveRooms(Room rooms[], int roomCount) {

    ofstream file("rooms.txt");

    for (int i = 0; i < roomCount; i++) {
        file << rooms[i].roomID << "|"
             << rooms[i].roomType << "|"
             << rooms[i].monthlyFee << "\n";
    }

    file.close();
}

void saveStudents(Student students[], int studentCount) {

    ofstream file("students.txt");

    for (int i = 0; i < studentCount; i++) {
        file << students[i].studentID << "|"
             << students[i].studentName << "|"
             << students[i].age << "|"
             << students[i].contactNumber << "|"
             << students[i].school << "|"
             << students[i].roomID << "\n";
    }

    file.close();
}

void loadRooms(Room rooms[], int &roomCount) {

    ifstream file("rooms.txt");
    string line;

    while (getline(file, line) && roomCount < MAX_ROOMS) {

        stringstream ss(line);
        string id, type, fee;

        getline(ss, id, '|');
        getline(ss, type, '|');
        getline(ss, fee, '|');

        if (id.empty() || type.empty() || fee.empty())
            continue;

        rooms[roomCount].roomID = stoi(id);
        rooms[roomCount].roomType = type;
        rooms[roomCount].monthlyFee = stod(fee);

       if (type == "Solo")
            rooms[roomCount].maxOccupants = 1;
        else if (type == "Dual")
            rooms[roomCount].maxOccupants = 2;
        else
            continue;

        rooms[roomCount].currentOccupants = 0;

        roomCount++;
    }

    file.close();
}

void loadStudents(Student students[], int &studentCount) {

    ifstream file("students.txt");
    string line;

    while (getline(file, line) && studentCount < MAX_STUDENTS) {

        stringstream ss(line);

        string id, name, age, contact, school, room;

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, contact, '|');
        getline(ss, school, '|');
        getline(ss, room, '|');

        if (id.empty() || name.empty() || age.empty() ||
            contact.empty() || school.empty() || room.empty())
            continue;

        students[studentCount].studentID = stoi(id);
        students[studentCount].studentName = name;
        students[studentCount].age = stoi(age);
        students[studentCount].contactNumber = contact;
        students[studentCount].school = school;
        students[studentCount].roomID = stoi(room);

        studentCount++;
    }

    file.close();
}

void addRoom(Room rooms[], int &roomCount) {

    if (roomCount >= MAX_ROOMS) {
        cout << "Room storage is full!\n";
        return;
    }

    int id;
    string type;
    double fee;

    cout << "\n===== ADD NEW ROOM =====\n";

    cout << "Enter Room ID: ";
    cin >> id;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomID == id) {
            cout << "Room ID already exists!\n";
            return;
        }
    }

    cout << "Room Type (Solo/Dual): ";
    cin >> type;

    if (type != "Solo" && type != "Dual") {
        cout << "Invalid room type!\n";
        return;
    }

    cout << "Enter Total Monthly Fee: ";
    cin >> fee;

    if (fee <= 0) {
        cout << "Invalid rental fee!\n";
        return;
    }

    rooms[roomCount].roomID = id;
    rooms[roomCount].roomType = type;
    rooms[roomCount].monthlyFee = fee;

    if (type == "Solo")
        rooms[roomCount].maxOccupants = 1;
    else
        rooms[roomCount].maxOccupants = 2;

    rooms[roomCount].currentOccupants = 0;

    roomCount++;

    saveRooms(rooms, roomCount);

    cout << "\nRoom successfully added!\n";
}

void displayAvailableRooms(Room rooms[], int roomCount) {

    cout << "\n===== AVAILABLE ROOMS =====\n";

    bool found = false;

    for (int i = 0; i < roomCount; i++) {

        if (rooms[i].currentOccupants <
            rooms[i].maxOccupants) {

            found = true;

            cout << "\nRoom ID: " << rooms[i].roomID;
            cout << "\nRoom Type: " << rooms[i].roomType;
            cout << "\nMonthly Fee Per Student: P"
                 << rooms[i].monthlyFee /
                    rooms[i].maxOccupants;

            cout << "\nOccupants: "
                 << rooms[i].currentOccupants
                 << "/" << rooms[i].maxOccupants;

            cout << "\n-------------------------\n";
        }
    }

    if (!found)
        cout << "No available rooms.\n";
}

void displayUnavailableRooms(Room rooms[], int roomCount) {

    cout << "\n===== UNAVAILABLE ROOMS =====\n";

    bool found = false;

    for (int i = 0; i < roomCount; i++) {

        if (rooms[i].currentOccupants ==
            rooms[i].maxOccupants) {

            found = true;

            cout << "\nRoom ID: " << rooms[i].roomID;
            cout << "\nRoom Type: " << rooms[i].roomType;
            cout << "\nMonthly Fee Per Student: P"
                 << rooms[i].monthlyFee /
                    rooms[i].maxOccupants;

            cout << "\nOccupants: "
                 << rooms[i].currentOccupants
                 << "/" << rooms[i].maxOccupants;

            cout << "\nStatus: Fully Occupied";
            cout << "\n-------------------------\n";
        }
    }

    if (!found)
        cout << "No fully occupied rooms.\n";
}

//
void displayAllRooms(Room rooms[], int roomCount) {

    cout << "\n===== ALL RENTAL ROOMS =====\n";

    if (roomCount == 0) {
        cout << "No rooms registered.\n";
        return;
    }

    for (int i = 0; i < roomCount; i++) {

        cout << "\nRoom ID: " << rooms[i].roomID;
        cout << "\nRoom Type: " << rooms[i].roomType;
        cout << "\nTotal Monthly Fee: P"
             << rooms[i].monthlyFee;

        cout << "\nFee Per Student: P"
             << rooms[i].monthlyFee /
                rooms[i].maxOccupants;

        cout << "\nOccupants: "
             << rooms[i].currentOccupants
             << "/" << rooms[i].maxOccupants;

        if (rooms[i].currentOccupants <
            rooms[i].maxOccupants)
            cout << "\nStatus: Available";
        else
            cout << "\nStatus: Unavailable";

        cout << "\n-------------------------\n";
    }
}

void registerStudent(Student students[],
                     int &studentCount) {

    if (studentCount >= MAX_STUDENTS) {
        cout << "Student storage is full!\n";
        return;
    }

    int id;

    cout << "\n===== STUDENT REGISTRATION =====\n";

    cout << "Enter Student ID: ";
    cin >> id;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            cout << "Student ID already exists!\n";
            return;
        }
    }

    students[studentCount].studentID = id;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, students[studentCount].studentName);

    cout << "Enter Age: ";
    cin >> students[studentCount].age;

    cout << "Enter Contact Number: ";
    cin >> students[studentCount].contactNumber;

    cin.ignore();

    cout << "Enter School: ";
    getline(cin, students[studentCount].school);

    students[studentCount].roomID = 0;

    studentCount++;

    saveStudents(students, studentCount);

    cout << "\nStudent successfully registered!\n";
}

void rentRoom(Room rooms[], int roomCount,
              Student students[], int studentCount) {

    int studentID, roomID;
    int studentIndex = -1;
    int roomIndex = -1;

    cout << "\n===== RENT A ROOM =====\n";

    cout << "Enter Student ID: ";
    cin >> studentID;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            studentIndex = i;
            break;
        }
    }

    if (studentIndex == -1) {
        cout << "Student not found!\n";
        return;
    }

    if (students[studentIndex].roomID != 0) {
        cout << "Student already has a room!\n";
        return;
    }

    cout << "Enter Room ID: ";
    cin >> roomID;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomID == roomID) {
            roomIndex = i;
            break;
        }
    }

    if (roomIndex == -1) {
        cout << "Room not found!\n";
        return;
    }

    if (rooms[roomIndex].currentOccupants >=
        rooms[roomIndex].maxOccupants) {

        cout << "Room is already full!\n";
        return;
    }

    rooms[roomIndex].currentOccupants++;

    students[studentIndex].roomID = roomID;

    cout << "\nRoom successfully rented!\n";
    cout << "Student: "
         << students[studentIndex].studentName;

    cout << "\nRoom ID: " << roomID;

    cout << "\nMonthly Fee: P"
         << rooms[roomIndex].monthlyFee /
            rooms[roomIndex].maxOccupants;

    cout << "\n";

    saveRooms(rooms, roomCount);
    saveStudents(students, studentCount);
}

void searchRoom(Room rooms[], int roomCount) {

    int id;
    bool found = false;

    cout << "\n===== SEARCH ROOM =====\n";
    cout << "Enter Room ID: ";
    cin >> id;

    for (int i = 0; i < roomCount; i++) {

        if (rooms[i].roomID == id) {

            found = true;

            cout << "\nRoom Found!";
            cout << "\nRoom ID: " << rooms[i].roomID;
            cout << "\nRoom Type: " << rooms[i].roomType;

            cout << "\nTotal Monthly Fee: P"
                 << rooms[i].monthlyFee;

            cout << "\nFee Per Student: P"
                 << rooms[i].monthlyFee /
                    rooms[i].maxOccupants;

            cout << "\nOccupants: "
                 << rooms[i].currentOccupants
                 << "/" << rooms[i].maxOccupants;

            if (rooms[i].currentOccupants <
                rooms[i].maxOccupants)
                cout << "\nStatus: Available";
            else
                cout << "\nStatus: Unavailable";

            cout << "\n";
            break;
        }
    }

    if (!found)
        cout << "Room not found!\n";
}

void vacateRoom(Room rooms[], int roomCount,
                Student students[], int studentCount) {

    int id;
    int studentIndex = -1;
    int roomIndex = -1;

    cout << "\n===== VACATE ROOM =====\n";

    cout << "Enter Student ID: ";
    cin >> id;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            studentIndex = i;
            break;
        }
    }

    if (studentIndex == -1) {
        cout << "Student not found!\n";
        return;
    }

    int roomID = students[studentIndex].roomID;

    if (roomID == 0) {
        cout << "Student has no rented room!\n";
        return;
    }

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomID == roomID) {
            roomIndex = i;
            break;
        }
    }

    if (roomIndex == -1) {
        cout << "Room record not found!\n";
        return;
    }

    if (rooms[roomIndex].currentOccupants > 0)
        rooms[roomIndex].currentOccupants--;

    students[studentIndex].roomID = 0;

    cout << "\nRoom successfully vacated!\n";

    saveRooms(rooms, roomCount);
    saveStudents(students, studentCount);
}

int main() {

    Room rooms[MAX_ROOMS];
    Student students[MAX_STUDENTS];

    int roomCount = 0;
    int studentCount = 0;
    int choice;

    loadRooms(rooms, roomCount);
    loadStudents(students, studentCount);

    for (int i = 0; i < roomCount; i++)
        rooms[i].currentOccupants = 0;

    for (int i = 0; i < studentCount; i++) {

        for (int j = 0; j < roomCount; j++) {

            if (students[i].roomID == rooms[j].roomID) {
                rooms[j].currentOccupants++;
                break;
            }
        }
    }

    saveRooms(rooms, roomCount);

    do {

        cout << "\n====================================\n";
        cout << " STUDENT RENTAL ROOM MANAGEMENT\n";
        cout << "====================================\n";

        cout << "[1] Add New Room\n";
        cout << "[2] Display Available Rooms\n";
        cout << "[3] Display Unavailable Rooms\n";
        cout << "[4] Display All Rooms\n";
        cout << "[5] Register Student\n";
        cout << "[6] Rent a Room\n";
        cout << "[7] Search Room\n";
        cout << "[8] Vacate Room\n";
        cout << "[9] Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addRoom(rooms, roomCount);
                break;

            case 2:
                displayAvailableRooms(rooms, roomCount);
                break;

            case 3:
                displayUnavailableRooms(rooms, roomCount);
                break;

            case 4:
                displayAllRooms(rooms, roomCount);
                break;

            case 5:
                registerStudent(students, studentCount);
                break;

            case 6:
                rentRoom(rooms, roomCount,
                         students, studentCount);
                break;

            case 7:
                searchRoom(rooms, roomCount);
                break;

            case 8:
                vacateRoom(rooms, roomCount,
                           students, studentCount);
                break;

            case 9:
                saveRooms(rooms, roomCount);
                saveStudents(students, studentCount);

                cout << "\nRecords successfully saved!\n";
                cout << "Thank you for using our system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}
