// Created by BAGUS ARJUNA WIRA ATMAJA on 26/11/2026.
// NIM: 558698
// DOMAIN: Hotel
// K = 69
// rate = 6900
// rate 2 = 13800
// max = 8


#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

void clear_screen() {
    std::cout << "\033[2J\033[H";
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number.\n";
    }
}

std::string readWord(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::cin >> s;
    return s;
}

class Room {
    std::string Room_Name = " ";
    int Room_Number = 0;
    static inline int Next_Room_Number = 1;
public:
    Room() {
        Room_Name = "Room";
        Room_Number = Next_Room_Number;
        Next_Room_Number += 1;
    }
    int Get_Room_Number() const {
        return Room_Number;
    }

    void Assign_Name() {
        std::string name = readWord("Please enter a room name: ");
        if (name == "") {
            std::cout << "Invalid room name.\n";
        }else {
            Room_Name = name;
        }
    }

    std::string Get_Room_Name() const {
        return Room_Name;
    }

    // virtuals
    virtual ~Room() = default;
    virtual int cost(int units) const = 0;
    virtual void Show_Room() const = 0;
    bool isValid(int units) const {
        return units > 0 && units <= 8;
    }
};

class StandardRoom : public Room {
public:
    int cost(int units) const override {
        return units * 6900;
    }
    void Show_Room() const override {
        std::cout << "Room " << Get_Room_Number() << ": " << Get_Room_Name() << " (Standard)\n";
    }
};

class Suite : public Room {
public:
    int cost(int units) const override {
        return units * 6900 * 2;
    }
    void Show_Room() const override {
        std::cout << "Room " << Get_Room_Number() << ": " << Get_Room_Name() << " (Suite)\n";
    }
};

class HotelManager {
    std::vector<std::unique_ptr<Room>> Rooms;
public:
    void Add_Room(int Room_Type) {
        switch (Room_Type) {
            case 1: {
                std::unique_ptr<Room> room = std::make_unique<StandardRoom>();
                room->Assign_Name();
                Rooms.push_back(std::move(room));
            }
                break;
            case 2:{
                std::unique_ptr<Room> room = std::make_unique<Suite>();
                room->Assign_Name();
                Rooms.push_back(std::move(room));
            }
                break;
            default:
                return;
        }
        clear_screen();
        std::cout << "Room added. ";
    }
    void Show_List() {
        clear_screen();
        std::cout << "Room list:\n";
        for (auto& room : Rooms) {
            room->Show_Room();
        }
    }
    void Process_Transaction() {
        Show_List();
        std::cout << "Pick a room to checkout\n";
        int price = 0;
        int duration = 0;
        int choice = readInt("ENTER ROOM NUMBER: ");
        for (auto& room : Rooms) {
            if (room->Get_Room_Number() == choice) {
                duration = readInt("DURATION (NIGHTS) : ");
                if (!room->isValid(duration)) {
                    clear_screen();
                    std::cout << "Invalid duration.\n";
                    return;
                }
                price = room->cost(duration);
                clear_screen();
                std::cout << "Rp. " << price << " is to be paid when it's due on room " << room->Get_Room_Number() << ".\n";
                return;
            }
        }
        std::cout << "Room not found.\n";
    }
};

int main() {
    HotelManager manager;
    while (true) {
        std::cout << "\n=== MENU ===\n"
                  << "1. Add room\n"
                  << "2. List all rooms\n"
                  << "3. Process a transaction\n"
                  << "0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0) break;
        switch (choice) {
            case 1:
                std::cout << "[1] Standard\n[2] Suite\n";
                manager.Add_Room(readInt("Pick: "));
                break;
            case 2:
                manager.Show_List();
                break;
            case 3:
                manager.Process_Transaction();
                break;
            default: std::cout << "Unknown choice.\n";
        }
    }
    std::cout << "Bye.\n";
}