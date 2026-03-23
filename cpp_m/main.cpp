#include <iostream>
#include "physics.hpp"

using namespace physics;
using namespace std;

int main() {
    Value force = {50.0, DimForce};
    Value area  = {5.0, DimArea}; 

    Value pressure = force / area;
    cout << pressure << endl; 
    
    pressure = Value{50.0, DimForce} / Value{5.0, DimArea};
    cout << pressure << endl;

    Value m = {3.0, DimMass};
    Value L = {0.3, DimLength};
    Value d = {0.05, DimLength};

    Value M = (m * 2.0 * (L - d * 3.0)) / L;
    cout << M << endl;

    Dimensions pis = DimLength / (DimTime * DimTime);
    cout << "м/с^2 = " << pis << endl;

    Dimensions resistance = DimVoltage / DimCurrent;
    cout << "В/А = " << resistance << endl;

    // кг * м^5
    Dimensions weirdUnit = DimMass * DimLength.Pow(5);
    cout << "Странная величина: " << weirdUnit << endl;

    return 0;
}