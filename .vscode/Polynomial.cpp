#include "Polynomial.h"
#include <iostream>

using namespace std;

void Polynomial::cleanupZeros() {
    if (numberOfTerms <= 0) return;

    for (int i = 0; i < numberOfTerms; ++i) {
        for (int j = i + 1; j < numberOfTerms; ++j) {
            if (terms[i].getExponent() == terms[j].getExponent()) {
                terms[i] = terms[i] + terms[j];
                for (int k = j; k < numberOfTerms - 1; ++k) {
                    terms[k] = terms[k + 1];
                }
                numberOfTerms--;
                j--;
            }
        }
    }
}

Polynomial::Polynomial() : terms(nullptr), numberOfTerms(0) {}

Polynomial::Polynomial(const Term array[], int count) : numberOfTerms(count) {
    if (count > 0) {
        terms = new Term[count];
        for (int i = 0; i < count; ++i) {
            terms[i] = array[i];
        }
        cleanupZeros();
    } else {
        terms = nullptr;
    }
}

Polynomial::Polynomial(const Polynomial& other) : numberOfTerms(other.numberOfTerms) {
    if (numberOfTerms > 0) {
        terms = new Term[numberOfTerms];
        for (int i = 0; i < numberOfTerms; ++i) {
            terms[i] = other.terms[i];
        }
    } else {
        terms = nullptr;
    }
}

Polynomial::~Polynomial() {
    delete[] terms;
}

Term Polynomial::getTerm(int index) const {
    if (index >= 0 && index < numberOfTerms) {
        return terms[index];
    }
    return Term(0, 'x', 0);
}

Polynomial& Polynomial::operator=(const Polynomial& rhs) {
    if (this != &rhs) {
        delete[] terms;
        numberOfTerms = rhs.numberOfTerms;
        if (numberOfTerms > 0) {
            terms = new Term[numberOfTerms];
            for (int i = 0; i < numberOfTerms; ++i) {
                terms[i] = rhs.terms[i];
            }
        } else {
            terms = nullptr;
        }
    }
    return *this;
}

Polynomial Polynomial::operator+(const Polynomial& rhs) const {
    int totalCapacity = numberOfTerms + rhs.numberOfTerms;
    if (totalCapacity == 0) return Polynomial();

    Term* combined = new Term[totalCapacity];
    int idx = 0;

    for (int i = 0; i < numberOfTerms; ++i) {
        combined[idx++] = terms[i];
    }
    for (int i = 0; i < rhs.numberOfTerms; ++i) {
        combined[idx++] = rhs.terms[i];
    }

    Polynomial result(combined, totalCapacity);
    delete[] combined;
    return result;
}

Polynomial Polynomial::operator-(const Polynomial& rhs) const {
    int totalCapacity = numberOfTerms + rhs.numberOfTerms;
    if (totalCapacity == 0) return Polynomial();

    Term* combined = new Term[totalCapacity];
    int idx = 0;

    for (int i = 0; i < numberOfTerms; ++i) {
        combined[idx++] = terms[i];
    }
    for (int i = 0; i < rhs.numberOfTerms; ++i) {
        Term negated = rhs.terms[i];
        negated.setCoefficient(-negated.getCoefficient());
        combined[idx++] = negated;
    }

    Polynomial result(combined, totalCapacity);
    delete[] combined;
    return result;
}

Polynomial Polynomial::operator*(const Polynomial& rhs) const {
    int maxProductTerms = numberOfTerms * rhs.numberOfTerms;
    if (maxProductTerms == 0) return Polynomial();

    Term* productTerms = new Term[maxProductTerms];
    int idx = 0;

    for (int i = 0; i < numberOfTerms; ++i) {
        for (int j = 0; j < rhs.numberOfTerms; ++j) {
            productTerms[idx++] = terms[i] * rhs.terms[j];
        }
    }

    Polynomial result(productTerms, maxProductTerms);
    delete[] productTerms;
    return result;
}

bool Polynomial::operator==(const Polynomial& rhs) const {
    if (numberOfTerms != rhs.numberOfTerms) return false;

    for (int i = 0; i < numberOfTerms; ++i) {
        bool matchFound = false;
        for (int j = 0; j < rhs.numberOfTerms; ++j) {
            if (terms[i] == rhs.terms[j]) {
                matchFound = true;
                break;
            }
        }
        if (!matchFound) return false;
    }
    return true;
}

ostream& operator<<(ostream& os, const Polynomial& poly) {
    if (poly.numberOfTerms == 0) {
        os << "0";
        return os;
    }

    for (int i = 0; i < poly.numberOfTerms; ++i) {
        if (i > 0 && poly.terms[i].getCoefficient() > 0) {
            os << " + ";
        } else if (i > 0 && poly.terms[i].getCoefficient() < 0) {
            os << " ";
        }
        os << poly.terms[i];
    }
    return os;
}