#include <fstream>
#include <algorithm>

using namespace std;

ifstream fin("patrate.in");
ofstream fout("patrate.out");

struct punct
{
    int x, y;
};

punct v[4][50001];
int n;

bool verif(int n, int l, int k)
{
    if (n == 0) return true;

    int xmin = 50000, ymin = 50000;
    int xmax = 0, ymax = 0;

    for (int i = 1; i <= n; i++)
    {
        xmin = min(xmin, v[k][i].x);
        xmax = max(xmax, v[k][i].x);
        ymin = min(ymin, v[k][i].y);
        ymax = max(ymax, v[k][i].y);
    }

    if (xmax - xmin <= l && ymax - ymin <= l)  return true;
    if (k == 1) return false;

    int X[4] = {xmin, xmin, xmax - l, xmax - l};
    int Y[4] = {ymin, ymax - l, ymin, ymax - l};

    for (int j = 0; j < 4; j++)
    {
        int cnt = 0;

        for (int i = 1; i <= n; i++)
        {
            int x = v[k][i].x;
            int y = v[k][i].y;

            if (x < X[j] || x > X[j] + l || y < Y[j] || y > Y[j] + l)
            {
                cnt++;
                v[k - 1][cnt] = v[k][i];
            }
        }

        if (verif(cnt, l, k - 1)) return true;
    }

    return false;
}

int main()
{
    fin >> n;

    for (int i = 1; i <= n; i++) fin >> v[3][i].x >> v[3][i].y;

    int st = 0, dr = 50000;
    int sol = 50000;

    while (st <= dr)
    {
        int mij = (st + dr) / 2;

        if (verif(n, mij, 3))
        {
            sol = mij;
            dr = mij - 1;
        }
        else st = mij + 1;
    }

    fout << sol;

    return 0;
}