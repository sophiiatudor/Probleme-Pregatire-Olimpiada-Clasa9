#include <fstream>

using namespace std;

ifstream fin("banda.in");
ofstream fout("banda.out");

int fold(int L, int k, int s)
{
    int h = 1, g = 1;
    while (L > 1)
    {
        int m = L / 2;
        if (k <= m)
        {
            if (s > m)
            {
                s = L + 1 - s;
                h = 2 * g + 1 - h;
            }
        }
        else
        {
            k = k - m;
            if (s <= m)
            {
                s = m + 1 - s;
                h = 2 * g + 1 - h;
            }
            else s = s - m;
        }
        L = m;
        g = g * 2;
    }

    return h;
}

int unfold(int L, int k, int f)
{
    int v[31], n = 0;
    int m = L;
    while (m > 1)
    {
        m = m / 2;

        if (k <= m)  v[++n] = 0;
        else
        {
            v[++n] = 1;
            k = k - m;
        }
    }

    int s = 1;
    int g = L;
 
    for (int i = n; i >= 1; i--)
    {
        g = g / 2;

        if (f <= g)
        {
            if (v[i] == 1) s = s + m;
        }
        else
        {
            f = 2 * g + 1 - f;
            if (v[i] == 0)  s = 2 * m + 1 - s;
            else s = m + 1 - s;
        }

        m = m * 2;
    }

    return s;
}

int main()
{
    int n, k, c, x;
    fin >> n >> k >> c >> x;

    int L = 1;
    for (int i = 1; i <= n; i++)
        L = L * 2;

    if (c == 1) fout << fold(L, k, x);
    else fout << unfold(L, k, x);

    return 0;
}