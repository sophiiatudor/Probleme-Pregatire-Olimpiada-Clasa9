#include <fstream>
#include <deque>

using namespace std;

ifstream fin("secventa.in");
ofstream fout("secventa.out");

int v[500001];

int main()
{
    int n, k;
    fin >> n >> k;

    for (int i = 1; i <= n; i++)
    {
        fin >> v[i];
    }

    deque <int> stk;

    for (int i = 1; i <= k; i++)
    {
        while (!stk.empty() && v[i] < v[stk.back()])
        {
            stk.pop_back();
        }

        stk.push_back(i);
    }

    int max_min = v[stk.front()];
    int st = 1, dr = k;

    for (int i = k + 1; i <= n; i++)
    {
        while (!stk.empty() && v[i] < v[stk.back()])
        {
            stk.pop_back();
        }

        stk.push_back(i);

        if (stk.front() == i - k)
        {
            stk.pop_front();
        }

        if (v[stk.front()] > max_min)
        {
            max_min = v[stk.front()];
            st = i - k + 1;
            dr = i;
        }
    }

    fout << st << ' ' << dr << ' ' << max_min << '\n';
    return 0;
}