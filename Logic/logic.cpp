#include <fstream>
#include <string>

using namespace std;

ifstream fin("logic.in");
ofstream fout("logic.out");

int main()
{
    int c, n;
    fin >> c >> n;

    string porti[9];
    for (int nivel = 1; nivel <= n; nivel++)
        fin >> porti[nivel];

    if (c == 1)
    {
        int k;
        fin >> k;

        while (k--)
        {
            string biti;
            fin >> biti;

            for (int nivel = n; nivel >= 1; nivel--)
            {
                string rezultat;

                for (int j = 0; j < (int)porti[nivel].size(); j++)
                {
                    int a = biti[2 * j] - '0';
                    int b = biti[2 * j + 1] - '0';

                    int x;
                    if (porti[nivel][j] == '&')
                        x = a & b;
                    else
                        x = a | b;

                    rezultat += char('0' + x);
                }

                biti = rezultat;
            }

            fout << biti[0] << '\n';
        }
    }
    else
    {
        int cerut;
        fin >> cerut;
        const int MOD = 666013;
        long long zero[256], unu[256];

        for (int j = 0; j < (1 << n); j++)
        {
            zero[j] = 1;
            unu[j] = 1;
        }

        for (int nivel = n; nivel >= 1; nivel--)
        {
            for (int j = 0; j < (int)porti[nivel].size(); j++)
            {
                long long s0 = zero[2 * j], d0 = zero[2 * j + 1];
                long long s1 = unu[2 * j], d1 = unu[2 * j + 1];

                if (porti[nivel][j] == '&')
                {
                    zero[j] = (s0 * d0 + s0 * d1 + s1 * d0) % MOD;
                    unu[j] = (s1 * d1) % MOD;
                }
                else
                {
                    zero[j] = (s0 * d0) % MOD;
                    unu[j] = (s0 * d1 + s1 * d0 + s1 * d1) % MOD;
                }
            }
        }

        if (cerut == 0) fout << zero[0] << '\n';
        else fout << unu[0] << '\n';
    }

    return 0;
}