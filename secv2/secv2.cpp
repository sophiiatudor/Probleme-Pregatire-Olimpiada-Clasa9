#include <fstream>

using namespace std;

ifstream fin("secv2.in");
ofstream fout("secv2.out");

int sp[50001];

int main()
{
    int n, k;
    fin >> n >> k;
    sp[0] = 0;

    for (int i = 1; i <= n; i++)
    {
        int x;
        fin >> x;
        sp[i] = sp[i - 1] + x;
    }

    int sp_min = 0, poz_sp_min = 0, maxim = sp[k], st = 1, dr = k;

    for (int i = k; i <= n; i++)
    {
        if (sp[i - k] < sp_min)
        {
            sp_min = sp[i - k];
            poz_sp_min = i - k;
        }

        int suma_curenta = sp[i] - sp_min;

        if (suma_curenta > maxim)
        {
            maxim = suma_curenta;
            st = poz_sp_min + 1;
            dr = i;
        }
    }

    fout << st << ' ' << dr << ' ' << maxim << '\n';
    return 0;
}