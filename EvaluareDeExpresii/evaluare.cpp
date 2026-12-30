#include <fstream>
#include <string>

using namespace std;

ifstream fin ("evaluare.in");
ofstream fout ("evaluare.out");


int numar(string& s, int& i);
int factor(string& s, int& i);
int termen(string& s, int& i);
int expresie(string& s, int& i);

int expresie(string& s, int& i) 
{
    int result = termen(s, i);
    while (i < s.size() && (s[i] == '+' || s[i] == '-')) 
    {
        int sgn = (s[i] == '+' ? 1 : -1);
        i++;
        result += sgn * termen(s, i);
    }
    return result;
}

int termen(string& s, int& i)
{
    int result = factor(s, i);
    while (i < s.size() && (s[i] == '*' || s[i] == '/'))
    {
        bool inmult = (s[i] == '*');
        i++;
        int x = factor(s, i);

        if (inmult) result *= x;
        else result /= x;
    }

    return result;
}

int factor(string& s, int& i)
{
    if (s[i]=='(')
    {
        i++;
        int result = expresie(s, i);
        i++;
        return result;
    }
    else return numar(s, i);
}

int numar(string& s, int& i)
{
    int x = 0;
    while (i < s.size() && isdigit(s[i]))
    {
        x = x * 10 + s[i] - 48;
        i++;
    }
    return x;
}

int main ()
{
    string s;
    fin >> s;
    int i = 0;
    fout << expresie(s, i);
    return 0;
}