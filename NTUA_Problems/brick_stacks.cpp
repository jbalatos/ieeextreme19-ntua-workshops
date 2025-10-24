#include <bits/stdc++.h>
using namespace std;

#define MAXN (int)(1e6 + 10)

int n, x;
int a[MAXN];

int main ()
{
	scanf("%d%d", &n, &x);
	for (int i=1; i<=n; ++i) scanf("%d", &a[i]);

	sort(a + 1, a + n + 1); // ταξινομεί το [f, l)
	multimap<int, int> peaks;
	vector<vector<int>> stacks;

	for (int i=1; i<=n; ++i) {
		auto it = peaks.upper_bound(a[i] - x); /* next to req. position */
		if (it == peaks.begin()) { /* new stack */
			peaks.insert(make_pair( a[i], peaks.size() ));
			stacks.push_back({ a[i] });
		} else { /* change stack */
			it--;
			peaks.insert(make_pair( a[i], it->second ));
			stacks[it->second].push_back(a[i]);
			peaks.erase(it);
		}
	}


	printf("%lu\n", stacks.size());
	for (auto& s : stacks) {
		reverse(s.begin(), s.end());
		printf("%lu: ", s.size());
		for (auto it : s) printf("%d ", it);
		printf("\n");
	}
}
