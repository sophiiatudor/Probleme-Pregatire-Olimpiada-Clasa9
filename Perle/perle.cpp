#include <fstream>
#include <string>

using namespace std;

ifstream fin("perle.in");
ofstream fout("perle.out");

bool b(string& s, int& p);
bool c(string& s, int& p);

bool a(string& s, int& p) 
{
  p++;
  return true;
}

bool c(string& s, int& p) {
  if (s[p] == '1') {
    if (s[p + 1] == '2') 
    {
      p += 2;
      return a(s, p);
    } 
    else 
    {
      return false;
    }
  } else if (s[p] == '2') 
  {
    p++;
    return true;
  } 
  else 
  {
    p++;
    if (b(s, p)) 
    {
      return c(s, p);
    } 
    else 
    {
      return false;
    }
  }
}

bool b(string& s, int& p) 
{
  if (s[p] == '1') 
  {
    p++;
    bool result = a(s, p);
    result &= (s[p] == '3');
    p++;
    result &= a(s, p);
    result &= c(s, p);
    return result;
  } 
  else if (s[p] == '2') 
  {
    p++;
    return b(s, p);
  } 
  else 
  {
    return false;
  }
}

int main() 
{
  int n, l, p;
  char x;
  fin >> n;

  while (n--) 
  {
    fin >> l;
    string sir = "";

    for (int i = 1; i <= l; i++) 
    {
      fin >> x;
      sir += x;
    }
    p = 0;
    bool ok = a(sir, p) && p == l;

    if (!ok) 
    {
      p = 0;
      ok = b(sir, p) && p == l;
    }

    if (!ok) 
    {
      p = 0;
      ok = c(sir, p) && p == l;
    }
    fout << ok << '\n';
  }

  return 0;
}