#ifndef TERM_H
#define TERM_H

#include <iostream>

class Term {
private:
    double coefficient;
    char variable;
    int exponent;

public:
    Term();
    Term(double coefficient, char variable, int exponent);

    double getCoefficient() const;
    void setCoefficient(double coefficient);

    int getExponent() const;

    char getVariable() const;

    void setExponent(int exponent);

    bool operator==(const Term& other) const;

    Term operator+(const Term& other) const;
    Term operator*(const Term& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Term& term);
};

#endif