#include <iostream>
#include <string>

using namespace std;

int factor(string& s, int& i);
int termen(string& s, int& i);
int expresie(string& s, int& i);

int expresie(string& s, int& i)
{
    int result = 0;
    while (i < (int)s.size() && s[i] != ')') result += termen(s, i);
    return result;
}

int termen(string& s, int& i)
{
    int result = factor(s, i);
    if (i < (int)s.size() && s[i] >= '2' && s[i] <= '9')
    {
        result *= s[i] - '0';
        i++;
    }
    return result;
}

int factor(string& s, int& i)
{
    if (s[i] == '(')
    {
        i++; 
        int result = expresie(s, i);
        i++; 
        return result;
    }

    char atom = s[i];
    i++;
    if (atom == 'H') return 1;
    if (atom == 'C') return 12;
    return 16;
}

int main()
{
    string s;
    cin >> s; 
    int i = 0;
    cout << expresie(s, i) << '\n';
    return 0;
}