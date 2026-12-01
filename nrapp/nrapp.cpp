#include <fstream>
#include <stack>

using namespace std;

ifstream fin("nrapp.in");
ofstream fout("nrapp.out");

int v[100001], st[100001], dr[100001];

int main()
{
    int n, q;
    fin >> n;
    for (int i = 1; i <= n; i++) fin >> v[i];

    stack <int> stk;

    for (int i = 1; i<=n; i++)
    {
        while (!stk.empty() && v[i] <= v[stk.top()])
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
        while (!stk.empty() && v[i] <= v[stk.top()])
        {
            stk.pop();
        }

        if (stk.empty()) dr[i] = n + 1;
        else dr[i] = stk.top();
        stk.push(i);

    }

    fin >> q;

    for (int i = 1; i<=q; i++)
    {
        char directie;
        int y;
        fin >> directie >> y;

        if (directie == 'S') fout << st[y] << "\n";
        else fout << dr[y] << "\n";
    }

    return 0;

}