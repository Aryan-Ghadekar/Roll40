// Line coding: Unipolar NRZ, Polar NRZ-L, NRZ-I, Bipolar AMI, Manchester, Differential Manchester
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string d, out;
    int level, last;

    cout << "Enter binary data: ";
    cin >> d;

    // Unipolar NRZ: 1 = +, 0 = 0
    out = "";
    for (char c : d)
        out += (c == '1') ? "+ " : "0 ";
    cout << "Unipolar NRZ: " << out << endl;

    // Polar NRZ-L: 1 = +, 0 = -
    out = "";
    for (char c : d)
        out += (c == '1') ? "+ " : "- ";
    cout << "Polar NRZ-L: " << out << endl;

    // NRZ-I: 1 = level changes, 0 = level stays (starts at -)
    out = "";
    level = -1;
    for (char c : d)
    {
        if (c == '1')
            level = -level;
        out += (level > 0) ? "+ " : "- ";
    }
    cout << "NRZ-I: " << out << endl;

    // Bipolar AMI: 0 = 0, 1 = alternating + and - (first 1 is +)
    out = "";
    last = -1;
    for (char c : d)
    {
        if (c == '1')
        {
            last = -last;
            out += (last > 0) ? "+ " : "- ";
        }
        else
            out += "0 ";
    }
    cout << "Bipolar AMI: " << out << endl;

    // Manchester: 1 = low->high (-+), 0 = high->low (+-)
    out = "";
    for (char c : d)
        out += (c == '1') ? "-+ " : "+- ";
    cout << "Manchester              : " << out << endl;

    // Differential Manchester: always a transition in the middle,
    // 0 = extra transition at the start of the bit, 1 = none (starts at -)
    out = "";
    level = -1;
    for (char c : d)
    {
        if (c == '0')
            level = -level;
        out += (level > 0) ? '+' : '-';
        level = -level;
        out += (level > 0) ? '+' : '-';
        out += ' ';
    }
    cout << "Differential Manchester : " << out << endl;

    return 0;
}
