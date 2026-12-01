#include <fstream>
#include <stack>

using namespace std;

ifstream fin("skyline.in");
ofstream fout("skyline.out");

int h[40001], st[40001], dr[40001];
long long sp[40001];

int main()
{
    int n;
    fin >> n;

    for (int i = 1; i <= n; i++)
    {
        int latime;
        fin >> h[i] >> latime;
        sp[i] = sp[i-1] + latime;
    }

    stack <int> stk;
    for (int i = 1; i <= n; i++)
    {
        while (!stk.empty() && h[i] <= h[stk.top()])
        {
            stk.pop();
        }

        if (stk.empty()) st[i] = 0;
        else st[i] = stk.top();

        stk.push(i);
    }

    while (!stk.empty()) stk.pop();

    for (int i = n; i >= 1; i--)
    {
         while (!stk.empty() && h[i] <= h[stk.top()])
        {
            stk.pop();
        }

        if (stk.empty()) dr[i] = n + 1;
        else dr[i] = stk.top();

        stk.push(i);
    }

    long long maxim = 0;

    for (int i = 1; i <= n; i++)
    {
        long long latime = sp[dr[i] - 1] - sp[st[i]], aria = h[i] * latime;

        if (aria > maxim) maxim = aria;
    }

    fout << maxim << "\n";
    return 0;
}