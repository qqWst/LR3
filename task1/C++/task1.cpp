#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

using namespace ::std;

double lhsRound(double x) {
    return round(sqrt(1 - pow((x + 6),2)) * 100) / 100;
}

double rhsRound(double x) {
    return round((sqrt(1 - pow(x - 6, 2)) + 1) * 100) / 100;
}

double lhsStraight(double x) {
    return round(((-4.0) / 3.0 * x - 7) * 100) / 100; 
}

double rhsStraight(double x) {
    return x - 4;
}

double module(double x) {
    return -abs(x) + 1;
}

double graph(double x) {
    if (x <= -6) return lhsRound(x);
    else if (x <= - 3) return lhsStraight(x);
    else if (x <= 2) return module(x);
    else if (x <= 6) return rhsStraight(x);
    else return rhsRound(x);
}

void calculation(double x1, double x2, double dx) {
    vector<double> Y, X;
    while (x1 < x2) {
        Y.push_back(graph(x1));
        X.push_back(x1);
        x1 += dx;
    }
    Y.push_back(graph(x2));
    X.push_back(x2);
    cout << setw(4) << "step" << setw(8) << "X" << setw(8) << "Y" << endl;
    for (size_t i = 0; i < X.size(); ++i) {
        cout << setw(4) << i + 1 << setw(8) << X[i] << setw(8) << Y[i] << endl;
    }
}

bool isValid(double x) {
    return (x >= (-7)) && (x <= 7);
}

int main() {
    double x1, x2, dx;
    cout << "Enter x1 [-7; 7]:";
    cin >> x1;
    cout << "Enter x2 [x1; 7]: ";
    cin >> x2;
    cout << "Enter dx [0.1; 2]: ";
    cin >> dx;
    if (!isValid(x1) || !isValid(x2)) {
        cout << "x1 or x2 are incorrect!!!" << endl;
        return 0;
    }
    if (dx < 0.1 || dx > 2) {
        cout << "dx is invalid!!!" << endl;
        return 0;
    }

    calculation(x1, x2, dx);
    return 0;
}