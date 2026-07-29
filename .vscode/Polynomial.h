#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <iostream>
#include "Term.h"

class Polynomial {
private:
    Term* terms;
    int numberOfTerms;

    void cleanupZeros();

public:
    Polynomial();
    Polynomial(const Term array[], int count);
    Polynomial(const Polynomial& other);
    ~Polynomial();

    int getNumberOfTerms() const { return numberOfTerms; }
    Term getTerm(int index) const;

    Polynomial& operator=(const Polynomial& rhs);
    Polynomial operator+(const Polynomial& rhs) const;
    Polynomial operator-(const Polynomial& rhs) const;
    Polynomial operator*(const Polynomial& rhs) const;
    bool operator==(const Polynomial& rhs) const;

    friend std::ostream& operator<<(std::ostream& os, const Polynomial& poly);
};

#endif