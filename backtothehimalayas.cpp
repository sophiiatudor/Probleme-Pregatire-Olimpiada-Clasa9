#include <iostream>
#include <string>

using namespace std;

long long h[500005], v;
int st[500005], ans[500005];
int n, vf = 0;
string m;

int main()
{
    cin >> n >> m >> v;
    for (int i = 1; i <= n; i++)
    {
        cin >> h[i];
        h[i] *= 20;
    }

    for (int i = n; i >= 1; i--)
    {
        int l = 1, r = vf;
        int poz = n + 1;

        while (l <= r)
        {
            int mid = (l + r) / 2;

            if (h[st[mid]] > h[i] + v * v)
            {
                poz = st[mid];
                l = mid + 1;
            }
            else
                r = mid - 1;
        }

        ans[i] = poz - 1;

        while (vf > 0 && h[st[vf]] <= h[i])
            vf--;

        st[++vf] = i;
    }

    for (int i = 1; i <= n; i++) cout << ans[i] << " ";

    return 0;
}