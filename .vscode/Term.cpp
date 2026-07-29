#include "Term.h"

Term::Term() {
    coefficient = 0;
    variable = 'x';
    exponent = 0;
}

Term::Term(double coefficient, char variable, int exponent) {
    this->coefficient = coefficient;
    this->variable = variable;
    this->exponent = exponent;
}

double Term::getCoefficient() const {
    return coefficient;
}

void Term::setCoefficient(double coefficient) {
    this->coefficient = coefficient;
}

int Term::getExponent() const {
    return exponent;
}

char Term::getVariable() const {
    return variable;
}

void Term::setExponent(int exponent) {
    this->exponent = exponent;
}

bool Term::operator==(const Term& other) const {
    return coefficient == other.coefficient &&
           variable == other.variable &&
           exponent == other.exponent;
}

Term Term::operator+(const Term& other) const {
    return Term(
        coefficient + other.coefficient,
        variable,
        exponent
    );
}

Term Term::operator*(const Term& other) const {
    return Term(
        coefficient * other.coefficient,
        variable,
        exponent + other.exponent
    );
}

std::ostream& operator<<(std::ostream& out, const Term& term) {

    if (term.coefficient == 0) {
        out << "0";
        return out;
    }

    out << term.coefficient;

    if (term.exponent > 0) {
        out << term.variable;

        if (term.exponent > 1) {
            out << "^" << term.exponent;
        }
    }

    return out;
}