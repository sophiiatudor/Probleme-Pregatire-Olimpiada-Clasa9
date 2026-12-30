#include <iostream>
#include <string>

using namespace std;

void expresie(string& s, int& i, int minim);

int prioritate(char op)
{
    if (op == '+') return 1;
    if (op == '-') return 2;
    if (op == '*') return 3;
    if (op == '/') return 4;
    if (op == '^') return 5;
    return 0;
}

void factor(string& s, int& i)
{
    if (s[i] == '(')
    {
        i++;
        expresie(s, i, 1);
        i++;
    }
    else
    {
        cout << s[i];
        i++;
    }
}

void expresie(string& s, int& i, int minim)
{
    factor(s, i);

    while (i < (int)s.size() && prioritate(s[i]) >= minim)
    {
        char op = s[i];
        i++;
        int prag = prioritate(op);
        if (op != '^') prag++;

        expresie(s, i, prag);
        cout << op;
    }
}

int main()
{
    int t;
    cin >> t;

    while (t--)
    {
        string s;
        cin >> s;
        int i = 0;
        expresie(s, i, 1);
        cout << '\n';
    }
    return 0;
}