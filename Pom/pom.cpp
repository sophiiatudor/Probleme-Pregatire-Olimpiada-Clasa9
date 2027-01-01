#include <fstream>
#include <stack>
#include <string>

using namespace std;

ifstream fin("pom.in");
ofstream fout("pom.out");

struct Ramura
{
    char tip;
    int copiiRamasi;
};

int main()
{
    int n;
    fin >> n;

    int copii[26];
    for (int &x : copii)
        x = -1;

    for (int i = 0; i < n; i++)
    {
        char tip;
        int nr;
        fin >> tip >> nr;
        copii[tip - 'a'] = nr;
    }

    stack<Ramura> st;
    string rezultat;
    bool asteptRamura = true;
    bool valid = true;
    char c;

    while (fin >> c)
    {
        if (asteptRamura)
        {
            if (c < 'a' || c > 'z' || copii[c - 'a'] == -1)
            {
                valid = false;
                break;
            }

            if (!st.empty())
                st.top().copiiRamasi--;

            int nr = copii[c - 'a'];

            if (nr == 0)
            {
                rezultat += c;
                asteptRamura = false;
            }
            else
            {
                char paranteza;
                if (!(fin >> paranteza) || paranteza != '(')
                {
                    valid = false;
                    break;
                }

                st.push({c, nr});
            }
        }
        else
        {
            if (st.empty())
            {
                valid = false;
                break;
            }

            if (c == ',' && st.top().copiiRamasi > 0)
                asteptRamura = true;
            else if (c == ')' && st.top().copiiRamasi == 0)
            {
                rezultat += st.top().tip;
                st.pop();
            }
            else
            {
                valid = false;
                break;
            }
        }
    }

    if (valid && st.empty() && !asteptRamura)
        fout << rezultat << '\n';
    else
        fout << -1 << '\n';

    return 0;
}