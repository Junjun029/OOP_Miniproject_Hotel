/* Hotel Manager
 * K = 69
 * rate = 6900
 * rate 2 = 13800
 * max = 8
 */

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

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

class room {
    int Room_Number = 0;
public:
    virtual ~room() = default;

    void Set_Room_Number(int Room_Index) {
        if (Room_Index > 0) {
            Room_Number = Room_Index;
        }
    }

    int Get_Room_Number() const {
        return Room_Number;
    }

    virtual int cost(int units) const = 0;
};

class Standard : public room {
public:
    Standard(int Room_Index) {
        Set_Room_Number(Room_Index);
    }
    int cost(int units) const override {
        return units * 6900;
    }
};

class Suite : public room {
public:
    Suite(int Room_Index) {
        Set_Room_Number(Room_Index);
    }
    int cost(int units) const override {
        return units * 13800;
    }
};

class HotelManager {
    int Standard_Index = 0;
    int Suite_Index = 0;
    std::vector<std::unique_ptr<room>> rooms;
public:
    void addRoom(int Room_Type) {
        switch (Room_Type) {
            case 1:
                Standard_Index += 1;
                rooms.push_back(std::make_unique<Standard>(Standard_Index));
                return;
            case 2:
                Suite_Index += 1;
                rooms.push_back(std::make_unique<Suite>(Suite_Index));
                return;
            default:
                std::cout << "Invalid room type.\n";
        }
    }
    void removeRoom(int Room_Type) {
        int toErase = 0;
        switch (Room_Type) {
            case 1:
                toErase = readInt("Room number: ");
                rooms.erase(rooms.begin() + toErase - 1);
        }
    }
    void showRoomList(int Room_Type) {
        switch (Room_Type) {
            case 1:
                std::cout << "Rented Standard:\n";
                break;
            case 2:
                std::cout << "Rented Suite:\n";
                break;
            default:
                std::cout << "Invalid room type.\n";
                break;
        }
        for (const auto& n_room : rooms) {
            switch (Room_Type) {
                case 1:
                    if (auto* isStandard = dynamic_cast<Standard*>(n_room.get())) {
                        std::cout << "Room no. " << n_room->Get_Room_Number() << "\n";
                    }
                    break;
                case 2:
                    if (auto* isSuite = dynamic_cast<Suite*>(n_room.get())) {
                        std::cout << "Room no. "<< n_room->Get_Room_Number() << "\n";
                    }
                    break;
                default:
                    std::cout << "Invalid room type.\n";
                    break;
            }
        }
    }
    void checkout() {
    }
};


int main() {
    HotelManager manager;
    while (true) {
        std::cout << "\n=== MENU ===\n"
                  << "1. Rent a room\n"
                  << "2. List all rented rooms\n"
                  << "3. Checkout a room\n"
                  << "0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0) break;
        switch (choice) {
            case 1:
                std::cout << "Choose room type:\n ";
                std::cout << "1. Standard\n";
                std::cout << "2. Suite\n";
                std::cout << "0. Cancel\n";
                choice = readInt("Choice: ");
                if (choice == 0) {
                    choice = -1;
                    break;
                }
                switch (choice) {
                    case 1:
                        manager.addRoom(1);
                        break;
                    case 2:
                        manager.addRoom(2);
                        break;
                    default:
                        manager.addRoom(choice);
                        break;
                }
                break;
            case 2:
                std::cout << "Choose room type:\n ";
                std::cout << "1. Standard\n";
                std::cout << "2. Suite\n";
                std::cout << "0. Cancel\n";
                choice = readInt("Choice: ");
                if (choice == 0) {
                    choice = -1;
                    break;
                }
                switch (choice) {
                    case 1:
                        manager.showRoomList(1);
                        break;
                    case 2:
                        manager.showRoomList(2);
                        break;
                    default:
                        manager.showRoomList(choice);
                }
                break;
            case 3: std::cout << "TODO: choose an item, ask units, print cost\n"; break;
            default: std::cout << "Unknown choice.\n";
        }
    }
    std::cout << "Bye.\n";
}
