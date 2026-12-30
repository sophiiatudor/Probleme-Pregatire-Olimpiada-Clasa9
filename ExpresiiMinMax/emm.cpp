#include <fstream>
#include <stack>
#include <algorithm>

using namespace std;

ifstream fin("emm.in");
ofstream fout("emm.out");

stack<int> nr;
stack<char> op;

int main()
{
    int nr1 = 0, nr2;
    bool ok, cifra = 0;
    char c;

    op.push('(');

    while(!op.empty())
    {
        if(!(fin >> c)) c = ')';

        if(c >= '0' && c <= '9')
        {
            nr1 = nr1 * 10 + c - 48;
            cifra = 1;
        }
        else
        {
            if(cifra == 1)
            {
                nr.push(nr1);
                nr1 = 0;
                cifra = 0;
            }

            if(c == '(')
                op.push(c);
            else
            {
                while(op.top() != '(')
                {
                    nr2 = nr.top();
                    nr.pop();

                    int a = nr.top();
                    nr.pop();

                    ok = (op.top() == 'M');
                    op.pop();

                    if(ok == 0)
                        nr.push(min(a, nr2));
                    else
                        nr.push(max(a, nr2));
                }

                if(c == ')')
                    op.pop();
                else
                    op.push(c);
            }
        }
    }

    fout << nr.top();

    return 0;
}