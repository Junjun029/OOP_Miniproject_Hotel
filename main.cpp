// Building manager

#include <iostream>
#include <vector>

class Room {
    bool isRented;
    double rentDuration;
public:
    Room(double RD) : rentDuration(RD) , isRented(true) {
    }

    virtual ~Room() = default;

    double getRentDuration() {
        if (rentDuration < 0.0) {
            return 0.0;
        }else {
            return rentDuration;
        }
    }

    virtual double Rent_Fee() {
        return getRentDuration() * 50000.0;
    }
};

class Office_Room : public Room {
public:
    double Rent_Fee() override {
        return getRentDuration() * 250000.0;
    }
};

class Dorm_Room : public Room {
public:
    double Rent_Fee() override {
        return getRentDuration() * 100000.0;
    }
};

class Conference_Room : public Room {
public:
    double Rent_Fee() override {
        return getRentDuration() * 500000.0;
    }
};

int main() {
    std::vector<Room> building_1;
    std::string choice;

    double Rent_Duration = 0.0;

    while (true) {
        std::cout << "[1] Rent a room" << std::endl;
        std::cout << "[2] Pay rent" << std::endl;
        std::cout << "[3] Room list" << std::endl;
        std::cout << "[Q] Exit" << std::endl;

        std::getline(std::cin, choice);
        if (choice == "1") {
            std::cout << "Room type: " << std::endl;
            std::cout << "[1] Office Room" << std::endl;
            std::cout << "[2] Dorm Room" << std::endl;
            std::cout << "[Q] Conference Room" << std::endl;
            std::getline(std::cin, choice);
            if (choice == "1") {
                std::cout << "Duration (days) : ";
                std::cin >> Rent_Duration;
                building_1.push_back(Office_Room(Rent_Duration));
            }else if (choice == "2") {
                std::cout << "Duration (days) : ";
                std::cin >> Rent_Duration;
                building_1.push_back(Room(Rent_Duration));
                std::cout << "Duration (days) : ";
            }
        }

    }

    return 0;
}