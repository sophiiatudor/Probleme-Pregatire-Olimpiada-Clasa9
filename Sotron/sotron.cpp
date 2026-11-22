#include <fstream>

using namespace std;

ifstream fin("sotron.in");
ofstream fout("sotron.out");

int interzis[1000001];

int main()
{
    int n, q;
    fin >> n >> q;
    int blocaj = n + 1, x;
    int RASP = q + 1;

    for (int i = 1; i <= q; i++)
    {
        fin >> x;
        if (interzis[x] == 1 || x >= blocaj)
        {
            RASP = i;
            break;
        }

        interzis[x] = 1;
        for (int j = x - 2; j <= x; j++)
        {
            if (j >= 1 && j + 2 <= n)
            {
                if (interzis[j] == 1 && interzis[j + 1] == 1 && interzis[j + 2] == 1 && j < blocaj)
                {
                    blocaj = j;
                }
            }
        }
    }

    fout << RASP;
    return 0;
}