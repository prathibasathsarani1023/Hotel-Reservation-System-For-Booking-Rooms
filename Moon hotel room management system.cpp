#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>

struct RoomDetail
{
    int id;
    std::string type;
    double rate;
    bool isVacant;
};

struct BookingDetail
{
    int roomId;
    std::string customerName;
    std::string phone;
    std::string identityNumber;
    int stayLength;
};

std::vector<RoomDetail> roomInventory = {
    {1, "Single Room (AC)", 4000.0, true},
    {2, "Double Room (AC)", 5000.0, true},
    {3, "Twin Room (AC)", 6000.0, true},
    {4, "Family Room (AC)", 7000.0, true},
    {5, "Standard Room (AC)", 8000.0, true},
    {6, "Deluxe Room (AC)", 9000.0, true},
    {7, "Single Room (NON-AC)", 3500.0, true},
    {8, "Double Room (NON-AC)", 4500.0, true},
    {9, "Twin Room (NON-AC)", 5500.0, true},
    {10, "Family Room (NON-AC)", 6500.0, true},
    {11, "Standard Room (NON-AC)", 7500.0, true},
    {12, "Deluxe Room (NON-AC)", 8500.0, true}};

std::vector<BookingDetail> bookingRecords;

void markRoomAsOccupied(int roomId)
{
    auto it = std::find_if(roomInventory.begin(), roomInventory.end(), 
        [roomId](const RoomDetail &room) { return room.id == roomId; });
    if (it != roomInventory.end())
    {
        it->isVacant = false;
    }
}

void retrieveBookings()
{
    std::ifstream file("bookings.txt");
    BookingDetail booking;
    
    while (file >> booking.roomId >> booking.stayLength >> std::ws &&
           std::getline(file, booking.customerName, ',') &&
           std::getline(file, booking.phone, ',') &&
           std::getline(file, booking.identityNumber))
    {
        bookingRecords.push_back(booking);
        markRoomAsOccupied(booking.roomId);
    }
    file.close();
}

void saveBookingDetails()
{
    std::ofstream file("bookings.txt", std::ios::trunc);
    for (const auto &booking : bookingRecords)
    {
        file << booking.roomId << " " << booking.stayLength << " "
             << booking.customerName << "," << booking.phone << ","
             << booking.identityNumber << "\n";
    }
    file.close();
}

bool verifyCredentials()
{
    std::string username, password;

    while (true) // Loop until correct credentials are entered
    {
        std::cout << "Enter username: ";
        std::cin >> username;
        std::cout << "Enter password: ";
        std::cin >> password;

        std::ifstream file("users.txt");
        std::string line;
        bool authenticated = false;

        while (std::getline(file, line))
        {
            if (line == username + ", " + password)
            {
                authenticated = true;
                break;
            }
        }
        file.close();

        if (authenticated)
        {
            std::cout << "\nWelcome to Moon Hotel Room Management System!\n";
            std::cout << "----------------------------------------------\n";
            return true; // Successfully authenticated
        }
        else
        {
            std::cout << "Invalid username or password! Please try again.\n";
        }
    }

    return false; // This will never be reached, but can be kept for safety
}


void displayAvailableRooms()
{
    std::cout << "Available Rooms:\n";
    for (const auto &room : roomInventory)
    {
        if (room.isVacant)
        {
            std::cout << "Room ID: " << room.id << " - " << room.type << " - LKR" << room.rate << "\n";
        }
    }
}

void createBooking()
{
    int numRooms;
    std::cout << "Enter the number of rooms to book: ";
    std::cin >> numRooms;
    std::cin.ignore();

    for (int i = 0; i < numRooms; ++i)
    {
        int roomId;
        std::string guestName, contactNumber, NIC;
        int duration;

        displayAvailableRooms();
        std::cout << "Enter Room ID: ";
        std::cin >> roomId;
        std::cin.ignore();

        auto roomIt = std::find_if(roomInventory.begin(), roomInventory.end(),
            [roomId](const RoomDetail &room) { return room.id == roomId && room.isVacant; });

        if (roomIt != roomInventory.end())
        {
            std::cout << "Enter Guest Name: ";
            std::getline(std::cin, guestName);
            std::cout << "Enter Contact Number: ";
            std::getline(std::cin, contactNumber);
            std::cout << "Enter NIC: ";
            std::getline(std::cin, NIC);
            std::cout << "Enter Number of Nights: ";
            std::cin >> duration;
            std::cin.ignore();

            roomIt->isVacant = false;
            bookingRecords.push_back({roomId, guestName, contactNumber, NIC, duration});
            std::cout << "Booking successful for " << roomIt->type << "\n";
        }
        else
        {
            std::cout << "Room ID " << roomId << " is not available.\n";
        }
    }
    saveBookingDetails();
}

void displayBookings()
{
    std::cout << "Current Bookings:\n";
    for (const auto &booking : bookingRecords)
    {
        std::cout << "Room ID: " << booking.roomId << ", Guest Name: " << booking.customerName
                  << ", Contact: " << booking.phone << ", NIC: " << booking.identityNumber
                  << ", Nights: " << booking.stayLength << "\n";
    }
}

void lookupRoomByID()
{
    int id;
    std::cout << "Enter Room ID to search: ";
    std::cin >> id;

    auto it = std::find_if(roomInventory.begin(), roomInventory.end(),
        [id](const RoomDetail &room) { return room.id == id; });

    if (it != roomInventory.end())
    {
        std::string status = it->isVacant ? "Available" : "Occupied";
        std::cout << "Room ID: " << it->id << ", Type: " << it->type
                  << ", Status: " << status << ", Rate: LKR" << it->rate << "\n";
    }
    else
    {
        std::cout << "No room found with that ID." << std::endl;
    }
}

void prepareBill()
{
    int roomId;
    std::cout << "Enter Room ID: ";
    std::cin >> roomId;

    double totalAmount = 0.0;
    auto bookingIt = bookingRecords.begin();

    while (bookingIt != bookingRecords.end())
    {
        if (bookingIt->roomId == roomId)
        {
            auto roomIt = std::find_if(roomInventory.begin(), roomInventory.end(),
                [roomId](const RoomDetail &room) { return room.id == roomId; });

            if (roomIt != roomInventory.end())
            {
                double total = roomIt->rate * bookingIt->stayLength;
                totalAmount += total;

                std::cout << "---------------------------------\n";
                std::cout << "Room ID: " << roomIt->id << "\n";
                std::cout << "Customer Name: " << bookingIt->customerName << "\n";
                std::cout << "Room Type: " << roomIt->type << "\n";
                std::cout << "Stay Length: " << bookingIt->stayLength << " nights\n";
                std::cout << "Total Amount: LKR" << total << "\n";
                std::cout << "---------------------------------\n";

                bookingIt = bookingRecords.erase(bookingIt); 
            }
        }
        else
        {
            ++bookingIt;
        }
    }

    if (totalAmount > 0.0)
    {
        std::cout << "Total Amount for Room ID " << roomId << ": LKR" << totalAmount << "\n";
    }
    else
    {
        std::cout << "No booking found for Room ID " << roomId << "\n";
    }

    saveBookingDetails();
}


void mainMenu()
{
    int option;
    do
    {
        std::cout << "\n1. Add Booking\n2. Display Bookings\n3. Display Available Rooms\n4. Search Room by ID\n5. Prepare Bill\n6. Exit\n";
        std::cout << "Enter option: ";
        std::cin >> option;

        switch (option)
        {
        case 1:
            createBooking();
            break;
        case 2:
            displayBookings();
            break;
        case 3:
            displayAvailableRooms();
            break;
        case 4:
            lookupRoomByID();
            break;
        case 5:
            prepareBill();
            break;
        case 6:
            std::cout << "Exiting system...\n";
            break;
        default:
            std::cout << "Invalid option. Please try again.\n";
            break;
        }
    } while (option != 6);
}

int main()
{
    retrieveBookings();

    if (verifyCredentials())
    {
        mainMenu();
    }
    else
    {
        std::cout << "Authentication failed! Exiting...\n";
    }

    return 0;
}
