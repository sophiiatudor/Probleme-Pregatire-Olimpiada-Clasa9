#include <iostream>
#include <algorithm>

using namespace std;

int a[301][301], s[301];

int main()
{
    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) cin >> a[i][j];
    int maxim = a[1][1];

    for (int sus = 1; sus <= n; sus++)
    {
        for (int col = 1; col <= n; col++) s[col] = 0;

        for (int jos = sus; jos <= n; jos++)
        {
            int curent = 0;
            for (int col = 1; col <= n; col++)
            {
                s[col] += a[jos][col];
                curent = max(s[col], curent + s[col]);
                maxim = max(maxim, curent);
            }
        }
    }

    cout << maxim;
    return 0;
}