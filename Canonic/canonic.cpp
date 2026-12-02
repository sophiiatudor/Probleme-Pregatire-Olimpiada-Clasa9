#include <fstream>

using namespace std;

ifstream fin("canonic.in");
ofstream fout("canonic.out");

long long v[500001];
int stiva[500001];

int main()
{
    int c, n;
    fin >> c >> n;
    for (int i = 1; i <= n; i++) fin >> v[i];

    int varf = 0, maxim = 0;
    long long total = 0;

    for (int i = n; i >= 1; i--)
    {
        while (varf > 0 && v[stiva[varf]] % v[i] == 0) varf--;

        int j = n + 1;
        if (varf > 0) j = stiva[varf];
        int lungime = j - i;
        if (lungime > maxim) maxim = lungime;

        total += lungime;
        stiva[++varf] = i;
    }

    if (c == 1) fout << maxim << '\n';
    else fout << total << '\n';

    return 0;
}