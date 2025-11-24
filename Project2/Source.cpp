#include <iostream>
#include <string>

class Vehicle {
protected:
    double speed;       
    int capacity;     

public:
    Vehicle(double spd, int cap) : speed(spd), capacity(cap) {}
    virtual ~Vehicle() = default;

    virtual void move() const = 0; 
    void display() const {
        std::cout << "Скорость: " << speed << " км/ч, Вместимость: " << capacity << " человек" << std::endl;
    }
};


class WaterVehicle : virtual public Vehicle {
protected:
    std::string waterType; 

public:
    WaterVehicle(double spd, int cap, const std::string& water_type)
        : Vehicle(spd, cap), waterType(water_type) {}

    void move() const override {
        std::cout << "Морское средство движется по " << waterType << " воде со скоростью " << speed << " км/ч." << std::endl;
    }
};


class AirVehicle : virtual public Vehicle {
protected:
    int altitude; 

public:
    AirVehicle(double spd, int cap, int alt)
        : Vehicle(spd, cap), altitude(alt) {}

    void move() const override {
        std::cout << "Воздушное средство летит на высоте " << altitude << " метров со скоростью " << speed << " км/ч." << std::endl;
    }
};


class LandVehicle : virtual public Vehicle {
protected:
    std::string terrain; 

public:
    LandVehicle(double spd, int cap, const std::string& terr)
        : Vehicle(spd, cap), terrain(terr) {}

    void move() const override {
        std::cout << "Наземное средство движется по " << terrain << " со скоростью " << speed << " км/ч." << std::endl;
    }
};


class SeaPlane : public WaterVehicle, public AirVehicle {
public:
    SeaPlane(double spd, int cap, const std::string& water_type, int alt)
        : Vehicle(spd, cap), WaterVehicle(spd, cap, water_type), AirVehicle(spd, cap, alt) {}

    void move() const override {
        std::cout << "SeaPlane выполняет взлёт с воды и полёт в воздухе." << std::endl;
        WaterVehicle::move();
        AirVehicle::move();
    }
};


class Hovercraft : public WaterVehicle, public LandVehicle {
public:
    Hovercraft(double spd, int cap, const std::string& water_type, const std::string& terr)
        : Vehicle(spd, cap), WaterVehicle(spd, cap, water_type), LandVehicle(spd, cap, terr) {}

    void move() const override {
        std::cout << "Hovercraft перемещается по воде и суше на воздушной подушке." << std::endl;
        WaterVehicle::move();
        LandVehicle::move();
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    SeaPlane seaplane(700, 20, "солёной", 3000);
    seaplane.display();
    seaplane.move();

    std::cout << "------------------------" << std::endl;

    Hovercraft hover(80, 8, "пресной", "болотистой");
    hover.display();
    hover.move();

    return 0;
}