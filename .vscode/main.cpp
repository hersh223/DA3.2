#include <iostream>
#include "Term.h"
#include "Polynomial.h"

using namespace std;

int main() {
    Term t1(3, 'x', 2);
    Term t2(4, 'x', 2);
    Term t3(2, 'x', 1);

    cout << "Term 1: " << t1 << endl;
    cout << "Term 2: " << t2 << endl;
    cout << "Term 1 + Term 2: " << (t1 + t2) << endl;
    cout << "Term 1 * Term 3: " << (t1 * t3) << endl;

    Term p1Terms[] = { Term(3, 'x', 2), Term(4, 'x', 1), Term(2, 'x', 0) };
    Term p2Terms[] = { Term(2, 'x', 2), Term(-1, 'x', 1), Term(5, 'x', 0) };

    Polynomial poly1(p1Terms, 3);
    Polynomial poly2(p2Terms, 3);

    cout << "Poly1: " << poly1 << endl;
    cout << "Poly2: " << poly2 << endl;

    Polynomial polySum = poly1 + poly2;
    cout << "Poly1 + Poly2: " << polySum << endl;

    Polynomial polyDiff = poly1 - poly2;
    cout << "Poly1 - Poly2: " << polyDiff << endl;

    Polynomial polyProd = poly1 * poly2;
    cout << "Poly1 * Poly2: " << polyProd << endl;

    cout << "Poly1 == Poly2? " << (poly1 == poly2 ? "True" : "False") << endl;

    return 0;
}