#include <iostream>
#include <string>
#include <stack>

using namespace std;

struct Functie
{
    char op;
    bool paranteze;
};

int prioritate(char op)
{
    if (op == '+' || op == '-') return 1;
    return 2;
}

int main()
{
    string s, rezultat;
    cin >> s;

    stack<Functie> st;
    int i = 0;

    while (i < (int)s.size())
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
        {
            rezultat += s[i];
            i++;
        }
        else if (s[i] == ',')
        {
            rezultat += st.top().op;
            i++;
        }
        else if (s[i] == ')')
        {
            if (st.top().paranteze) rezultat += ')';
            st.pop();
            i++;
        }
        else
        {
            char op;
            if (s.compare(i, 3, "sum") == 0) op = '+';
            else if (s.compare(i, 3, "sub") == 0) op = '-';
            else if (s.compare(i, 3, "mul") == 0) op = '*';
            else op = '/';

            bool paranteze = false;

            if (!st.empty())
            {
                char parinte = st.top().op;
                bool dupaVirgula = (s[i - 1] == ',');

                if (prioritate(op) < prioritate(parinte)) paranteze = true;
                else if (prioritate(op) == prioritate(parinte) && dupaVirgula && (parinte == '-' || parinte == '/')) paranteze = true;
            }

            if (paranteze) rezultat += '(';

            st.push({op, paranteze});
            i += 4;
        }
    }
    cout << rezultat << '\n';
    return 0;
}