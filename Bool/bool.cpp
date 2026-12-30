#include <fstream>
#include <string>

using namespace std;

ifstream fin("bool.in");
ofstream fout("bool.out");

bool v[26];

bool valoare(string& s, int& i);
bool factor(string& s, int& i);
bool termen(string& s, int& i);
bool expresie(string& s, int& i);

bool citeste(string& s, int& i, const string& cuvant)
{
    while (i < (int)s.size() && s[i] == ' ')  i++;
    if (s.compare(i, cuvant.size(), cuvant) != 0) return false;

    i += cuvant.size();
    return true;
}

bool expresie(string& s, int& i)
{
    bool result = termen(s, i);
    while (citeste(s, i, "OR"))
    {
        bool x = termen(s, i);
        result = result || x;
    }
    return result;
}

bool termen(string& s, int& i)
{
    bool result = factor(s, i);
    while (citeste(s, i, "AND"))
    {
        bool x = factor(s, i);
        result = result && x;
    }
    return result;
}

bool factor(string& s, int& i)
{
    if (citeste(s, i, "NOT")) return !factor(s, i);

    if (citeste(s, i, "("))
    {
        bool result = expresie(s, i);
        i++; 
        return result;
    }

    return valoare(s, i);
}

bool valoare(string& s, int& i)
{
    if (citeste(s, i, "TRUE")) return true;
    if (citeste(s, i, "FALSE")) return false;

    char litera = s[i];
    i++;
    return v[litera - 'A'];
}

int main()
{
    string s;
    getline(fin, s);

    int n;
    fin >> n;

    for (int j = 0; j < n; j++)
    {
        char litera;
        fin >> litera;
        v[litera - 'A'] = !v[litera - 'A'];

        int i = 0;
        fout << expresie(s, i);
    }

    return 0;
}