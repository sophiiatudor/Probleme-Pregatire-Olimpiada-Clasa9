#include <fstream>
#include <iomanip>

using namespace std;

ifstream fin("secv3.in");
ofstream fout("secv3.out");

int n, L, U;
int cost[30001], timp[30001];
int q[30001];
long long sp[30001];

bool posibil(int x)
{
    int st = 0, dr = 0;
    sp[0] = 0;

    for (int i = 1; i <= n; i++)
    {
        sp[i] = sp[i - 1] + 100 * cost[i] - x * timp[i];

        if (i < L) continue;

        int j = i - L;

        while (st < dr && q[st] < i - U) st++;
        while (st < dr && sp[q[dr - 1]] >= sp[j]) dr--;

        q[dr] = j;
        dr++;

        if (sp[i] >= sp[q[st]]) return true;
    }

    return false;
}

int main()
{
    fin >> n >> L >> U;
    for (int i = 1; i <= n; i++) fin >> cost[i];
    for (int i = 1; i <= n; i++) fin >> timp[i];

    int st = 0, dr = 100000;

    while (st < dr)
    {
        int mij = st + (dr - st + 1) / 2;

        if (posibil(mij)) st = mij;
        else dr = mij - 1;
    }

    fout << st / 100 << '.' << setfill('0') << setw(2) << st % 100 << '\n';

    return 0;
}