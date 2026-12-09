// Assignment 1: Line coding schemes
// a) Unipolar NRZ, Polar NRZ-L
// b) NRZ-I, Bipolar (AMI)
// c) Manchester, Differential Manchester
//
// Every bit is split into two halves, so each signal is a vector of 2*n levels (+1, 0, -1).
// Conventions used:
//   NRZ-I               : bit 1 = transition at the start of the bit, bit 0 = no transition (starts low)
//   Bipolar AMI         : bit 0 = zero level, bit 1 = alternating +V / -V (first 1 is +V)
//   Manchester          : bit 1 = low->high in the middle, bit 0 = high->low in the middle
//   Differential Manch. : always a transition in the middle; bit 0 = extra transition at the start, bit 1 = none (starts low)

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

vector<int> unipolarNRZ(const string &bits)
{
    vector<int> s;
    for (char c : bits)
    {
        int v = (c == '1') ? 1 : 0;
        s.push_back(v);
        s.push_back(v);
    }
    return s;
}

vector<int> polarNRZL(const string &bits)
{
    vector<int> s;
    for (char c : bits)
    {
        int v = (c == '1') ? 1 : -1;
        s.push_back(v);
        s.push_back(v);
    }
    return s;
}

vector<int> nrzI(const string &bits)
{
    vector<int> s;
    int level = -1;
    for (char c : bits)
    {
        if (c == '1')
            level = -level;
        s.push_back(level);
        s.push_back(level);
    }
    return s;
}

vector<int> bipolarAMI(const string &bits)
{
    vector<int> s;
    int last = -1;
    for (char c : bits)
    {
        int v = 0;
        if (c == '1')
        {
            last = -last;
            v = last;
        }
        s.push_back(v);
        s.push_back(v);
    }
    return s;
}

vector<int> manchester(const string &bits)
{
    vector<int> s;
    for (char c : bits)
    {
        if (c == '1')
        {
            s.push_back(-1);
            s.push_back(1);
        }
        else
        {
            s.push_back(1);
            s.push_back(-1);
        }
    }
    return s;
}

vector<int> differentialManchester(const string &bits)
{
    vector<int> s;
    int level = -1;
    for (char c : bits)
    {
        if (c == '0')
            level = -level; // transition at the start of the bit
        s.push_back(level);
        level = -level;     // transition in the middle (always)
        s.push_back(level);
    }
    return s;
}

void show(const string &name, const string &bits, const vector<int> &lv)
{
    cout << "\n=== " << name << " ===\n";

    cout << "Bits   : ";
    for (char c : bits)
        cout << "  " << c << " ";
    cout << "\n";

    cout << "Levels : ";
    for (size_t i = 0; i < lv.size(); i += 2)
    {
        for (int k = 0; k < 2; k++)
            cout << (lv[i + k] > 0 ? '+' : (lv[i + k] < 0 ? '-' : '0'));
        cout << "  ";
    }
    cout << "\n";

    const char *label[3] = {" +V |", "  0 |", " -V |"};
    int row[3] = {1, 0, -1};
    for (int r = 0; r < 3; r++)
    {
        cout << "         " << label[r];
        for (size_t i = 0; i < lv.size(); i++)
            cout << (lv[i] == row[r] ? "--" : "  ");
        cout << "\n";
    }
}

int main()
{
    string bits;
    cout << "Enter binary data: ";
    cin >> bits;

    for (char c : bits)
    {
        if (c != '0' && c != '1')
        {
            cout << "Only 0 and 1 are allowed!" << endl;
            return 1;
        }
    }

    show("Unipolar NRZ", bits, unipolarNRZ(bits));
    show("Polar NRZ-L", bits, polarNRZL(bits));
    show("NRZ-I (NRZ Inverted)", bits, nrzI(bits));
    show("Bipolar AMI", bits, bipolarAMI(bits));
    show("Manchester", bits, manchester(bits));
    show("Differential Manchester", bits, differentialManchester(bits));

    return 0;
}
