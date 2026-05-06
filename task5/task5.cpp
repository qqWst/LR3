#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>


using namespace std;

double cofe(double Tk, double Tsr, double r, double x) { //x - time
    return (Tsr + (Tk - Tsr) * exp(-r * x));
}

pair<double, double> aprox(double Tk, double Tsr, double r, double allTime, mt19937& rng, vector<pair<double, double>> &allXYs){
    pair<double, double> result;
    double nowTime = 0;
    pair<double, double> xy;

    double sumXY = 0, sumY = 0, sumX = 0, sumSqX = 0;
     
    double endTime = allTime / 10;
    for(int i = 0; i < 9; i++) {
        uniform_int_distribution<int> rangeOfTime((nowTime + 1) * 10, endTime * 10);
        
        xy.first = nowTime;
        xy.second = cofe(Tk, Tsr, r, nowTime);

        sumXY += xy.first * xy.second;
        sumX += xy.first;
        sumSqX += xy.first * xy.first;
        sumY += xy.second;

        nowTime = rangeOfTime(rng) / 10;
        endTime += allTime / 10;
        allXYs.push_back(xy);      
    }
    xy.first = allTime;
    xy.second = cofe(Tk, Tsr, r, allTime);
    allXYs.push_back(xy);

    result.first = (10 * sumXY - sumX * sumY) / (10 * sumSqX - sumX * sumX);
    result.second = (sumY - result.first * sumX) / 10;
    cout << result.first << " " << result.second << endl;
    return result;
}

double korrel(vector<pair<double, double>> &allXYs ) {
    double Xsr = 0, Ysr = 0;
    for (int i = 0; i < allXYs.size(); ++i) {
        Xsr += allXYs[i].first;
        Ysr += allXYs[i].second;
    }
    Xsr /= allXYs.size(); Ysr /= allXYs.size();

    double upSum = 0, sumX = 0, sumY = 0;
    for (int i = 0; i < allXYs.size(); ++i) {
        upSum += (allXYs[i].first - Xsr) * (allXYs[i].second - Ysr);
        sumX += (allXYs[i].first - Xsr) * (allXYs[i].first - Xsr);
        sumY += (allXYs[i].second - Ysr) * (allXYs[i].second - Ysr);
    }
    return upSum / sqrt(sumX * sumY);
}

int main() {

    mt19937 rng;

    double Tk, Tsr, r, t;
    cout << "Enter Tk: ";
    cin >> Tk;
    cout << "Enter Tsr: ";
    cin >> Tsr;
    cout << "Enter r: ";
    cin >> r;
    cout << "Enter t: ";
    cin >> t;
    if (Tk < Tsr || r < 0 || Tsr < 0) {
        cout << "WRONG: Tk > Tsr and r > 0 and Tsr > 0!!!";
        return 0;
    }

    vector<pair<double, double>> allXYs;
    pair<double, double> AB = aprox(Tk, Tsr, r, t, rng, allXYs);

    double kofKorrel = korrel(allXYs);
    double R = kofKorrel * kofKorrel;
    double Taprox;


    cout << "t" << setw(12) << "T_orig" << setw(12) << "T_aprox" << setw(12) << "diff"<< endl;
    for (int i = 0; i < allXYs.size(); ++i) {
        Taprox = AB.first * allXYs[i].first + AB.second;

        cout << allXYs[i].first << setw(12) << allXYs[i].second << setw(12) << Taprox << setw(12) << allXYs[i].first - Taprox << endl;
    }


    cout << "Korrel R = " << kofKorrel << "\tR^2 = " << R << endl;
    if (R == 0) {
        cout << "Korrel == 0: no connection." << endl;
    }else if (R >= 0.5) {
        cout << "Korrel >= 0.5: good connection" << endl;
    }else if (R < 0.5) {
        cout << "Korrel < 0.5: bad connection." << endl;
    }

    return 0;
}
