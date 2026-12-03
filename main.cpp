//
// Created by ARJUNA on 03/12/2026.
//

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

class Room {
    int Room_Number = 0;
    void Set_Room_Number() {

    }
    int Get_Room_Number() {

    }
public:
    virtual ~Room() = default;
    virtual int cost(int units) const = 0;
};

class Standard : public Room {
public:
    int cost(int units) const override {

    }
};

class Suite : public Room {
    int cost(int units) const override {

    }
};

class hotelManager {
    std::vector<std::unique_ptr<Standard>> Rooms;
public:
    void Add_Room() {

    }
    void Remove_Room() {

    }
    void Show_List() {

    }
    void checkout() {

    }
};

int main() {

}