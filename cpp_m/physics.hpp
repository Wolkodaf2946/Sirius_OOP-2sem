#pragma once

#include <iostream>
#include <string>
#include <array>
#include <map>
#include <vector>
#include <cmath>
#include <stdexcept>

namespace physics {

    class InabilityFoldError : public std::invalid_argument {
    public:
        InabilityFoldError() : std::invalid_argument("it is impossible to add up the values (different vectors)") {}
    };

    class NoArgumentsError : public std::invalid_argument {
    public:
        NoArgumentsError() : std::invalid_argument("no arguments passed") {}
    };

    // --- Размерности (Dimensions) ---
    struct Dimensions {
        std::array<int, 7> dims{};

        bool operator==(const Dimensions& other) const { return dims == other.dims; }
        bool operator!=(const Dimensions& other) const { return dims != other.dims; }
        bool operator<(const Dimensions& other) const  { return dims < other.dims; }

        Dimensions operator*(const Dimensions& other) const {
            Dimensions result;
            for (size_t i = 0; i < 7; ++i) {
                result.dims[i] = dims[i] + other.dims[i];
            }
            return result;
        }

        // При делении величин их размерности вычитаются
        Dimensions operator/(const Dimensions& other) const {
            Dimensions result;
            for (size_t i = 0; i < 7; ++i) {
                result.dims[i] = dims[i] - other.dims[i];
            }
            return result;
        }

        // Возведение в степень (у размерностей степени умножаются на n)
        Dimensions Pow(int n) const {
            Dimensions result;
            for (size_t i = 0; i < 7; ++i) {
                result.dims[i] = dims[i] * n;
            }
            return result;
        }
    };

    // Базовые величины
    inline const Dimensions DimDimensionless = {{0, 0, 0, 0, 0, 0, 0}};
    inline const Dimensions DimMass          = {{1, 0, 0, 0, 0, 0, 0}};
    inline const Dimensions DimLength        = {{0, 1, 0, 0, 0, 0, 0}};
    inline const Dimensions DimTime          = {{0, 0, 1, 0, 0, 0, 0}};
    inline const Dimensions DimCurrent       = {{0, 0, 0, 1, 0, 0, 0}};
    inline const Dimensions DimTemperature   = {{0, 0, 0, 0, 1, 0, 0}};
    inline const Dimensions DimAmount        = {{0, 0, 0, 0, 0, 1, 0}};
    inline const Dimensions DimIntensity     = {{0, 0, 0, 0, 0, 0, 1}};

    // Производные величины (Механика)
    inline const Dimensions DimVelocity     = {{0, 1, -1, 0, 0, 0, 0}};
    inline const Dimensions DimAcceleration = {{0, 1, -2, 0, 0, 0, 0}};
    inline const Dimensions DimForce        = {{1, 1, -2, 0, 0, 0, 0}};
    inline const Dimensions DimMomentum     = {{1, 1, -1, 0, 0, 0, 0}};
    inline const Dimensions DimEnergy       = {{1, 2, -2, 0, 0, 0, 0}};
    inline const Dimensions DimPower        = {{1, 2, -3, 0, 0, 0, 0}};
    inline const Dimensions DimPressure     = {{1, -1, -2, 0, 0, 0, 0}};
    inline const Dimensions DimFrequency    = {{0, 0, -1, 0, 0, 0, 0}};
    inline const Dimensions DimArea         = {{0, 2, 0, 0, 0, 0, 0}};
    inline const Dimensions DimVolume       = {{0, 3, 0, 0, 0, 0, 0}};
    inline const Dimensions DimDensity      = {{1, -3, 0, 0, 0, 0, 0}};

    // Электричество и Магнетизм
    inline const Dimensions DimElectricCharge      = {{0, 0, 1, 1, 0, 0, 0}};
    inline const Dimensions DimVoltage             = {{1, 2, -3, -1, 0, 0, 0}};
    inline const Dimensions DimCapacitance         = {{-1, -2, 4, 2, 0, 0, 0}};
    inline const Dimensions DimResistance          = {{1, 2, -3, -2, 0, 0, 0}};
    inline const Dimensions DimConductance         = {{-1, -2, 3, 2, 0, 0, 0}};
    inline const Dimensions DimMagneticFlux        = {{1, 2, -2, -1, 0, 0, 0}};
    inline const Dimensions DimMagneticFluxDensity = {{1, 0, -2, -1, 0, 0, 0}};
    inline const Dimensions DimInductance          = {{1, 2, -2, -2, 0, 0, 0}};

    // Термодинамика и Химия
    inline const Dimensions DimEntropy       = {{1, 2, -2, 0, -1, 0, 0}};
    inline const Dimensions DimMolarMass     = {{1, 0, 0, 0, 0, -1, 0}};
    inline const Dimensions DimConcentration = {{0, -3, 0, 0, 0, 1, 0}};

    struct Value {
        double Val;
        Dimensions Dim;

        // Сложение
        Value operator+(const Value& other) const {
            if (Dim != other.Dim) throw InabilityFoldError();
            return {Val + other.Val, Dim};
        }

        // Вычитание
        Value operator-(const Value& other) const {
            if (Dim != other.Dim) throw InabilityFoldError();
            return {Val - other.Val, Dim};
        }

        // Умножение величин
        Value operator*(const Value& other) const {
            return {Val * other.Val, Dim * other.Dim};
        }

        // Деление величин
        Value operator/(const Value& other) const {
            return {Val / other.Val, Dim / other.Dim};
        }

        // Умножение на число (Value * double)
        Value operator*(double k) const {
            return {Val * k, Dim};
        }

        // Умножение на число (double * Value)
        friend Value operator*(double k, const Value& v) {
            return {v.Val * k, v.Dim};
        }

        // Деление на число (Value / double)
        Value operator/(double k) const {
            return {Val / k, Dim};
        }

        // Возведение в степень
        Value Pow(int n) const {
            return {std::pow(Val, static_cast<double>(n)), Dim.Pow(n)};
        }
    };

    struct UnitInfo {
        std::string Name;
        std::string Symbol;
    };

    inline const std::map<Dimensions, UnitInfo> knownUnits = {
        {DimDimensionless, {"Безразмерная", ""}},
        {DimMass, {"Масса", "кг"}},
        {DimLength, {"Длина", "м"}},
        {DimTime, {"Время", "с"}},
        {DimCurrent, {"Сила тока", "А"}},
        {DimTemperature, {"Температура", "К"}},
        {DimAmount, {"Количество вещества", "моль"}},
        {DimIntensity, {"Сила света", "кд"}},

        {DimVelocity, {"Скорость", "м/с"}},
        {DimAcceleration, {"Ускорение", "м/с²"}},
        {DimForce, {"Сила", "Н"}},
        {DimEnergy, {"Энергия", "Дж"}},
        {DimPower, {"Мощность", "Вт"}},
        {DimPressure, {"Давление", "Па"}},
        {DimFrequency, {"Частота", "Гц"}},
        
        {DimElectricCharge, {"Электрический заряд", "Кл"}},
        {DimVoltage, {"Напряжение", "В"}},
        {DimResistance, {"Сопротивление", "Ом"}},
        {DimCapacitance, {"Емкость", "Ф"}},
        {DimMagneticFlux, {"Магнитный поток", "Вб"}},
        {DimMagneticFluxDensity, {"Индукция магн. поля", "Тл"}},
        {DimInductance, {"Индуктивность", "Гн"}},
    };

    inline const std::array<std::string, 7> baseSymbols = {"kg", "m", "s", "A", "K", "mol", "cd"};

    // Вспомогательная функция для перевода в строку
    std::string ToString(const Dimensions& d) {
        auto it = knownUnits.find(d);
        if (it != knownUnits.end()) {
            if (!it->second.Symbol.empty()) {
                return it->second.Name + " (" + it->second.Symbol + ")";
            }
            return it->second.Name;
        }

        std::vector<std::string> parts;
        for (size_t i = 0; i < 7; ++i) {
            if (d.dims[i] == 0) continue;
            if (d.dims[i] == 1) {
                parts.push_back(baseSymbols[i]);
            } else {
                parts.push_back(baseSymbols[i] + "^" + std::to_string(d.dims[i]));
            }
        }

        if (parts.empty()) return "dimensionless";

        std::string result = parts[0];
        for (size_t i = 1; i < parts.size(); ++i) {
            result += "·" + parts[i];
        }
        return result;
    }

    std::ostream& operator<<(std::ostream& os, const Dimensions& d) {
        os << ToString(d);
        return os;
    }

    std::ostream& operator<<(std::ostream& os, const Value& v) {
        os << "{Val: " << v.Val << ", Dim: " << ToString(v.Dim) << "}";
        return os;
    }

}