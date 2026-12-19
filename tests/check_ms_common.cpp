#include "../src/common.h"
#include <iostream>

using namespace std;

void sort_MS(vector<int> &a, unsigned seed);

int main()
{
    Result kq = run(sort_MS, {2, 1}, 0);

    cout << boolalpha;
    cout << "ok = " << kq.ok << endl;
    cout << "cmp = " << kq.cmp << endl;
    cout << "assign = " << kq.assign << endl;
    cout << "calls = " << kq.calls << endl;
    cout << "max_depth = " << kq.max_depth << endl;

    return 0;
}