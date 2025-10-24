#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct RollingHash {
	ll P, M;
	ll hash = 0, ppow = 1;

	void clear () { hash = 0, ppow = 1; }

	void add (char c)
	{
		if (hash != 0)
			ppow = (ppow * P) % M;
		hash = (((hash * P) % M) + c) % M;
	}

	void roll (char popped, char pushed)
	{
		hash = (hash - (popped * ppow) % M + M) % M;
		hash = (hash * P) % M;
		hash = (hash + pushed) % M;
	}
};

RollingHash rol = {911382323, 972663749};

#define MAXN 5010
int n;
char s[MAXN];
int ans[MAXN];

unordered_map<ll, pair<int, int>> occ; /* hash -> TODO */
int main ()
{
	scanf("%d", s + 1);
	n = strlen(s + 1);

	for (int len=1; len <= n; ++len) {
		occ.clear();
		rol.clear();

		for (int i=1; i<=len; ++i) rol.add(s[i]);
		for (int i=1; i<=n - len + 1; ++i) {
			auto& [comps, last] = occ[rol.hash];
			if (comps == 0)
				comps = n, last = -1;
			comps = max(comps - (len - 1) + max(last - i, 0), 1);
			last = i + len - 1;
			rol.roll(s[i], s[i + len]);
		}

		for (const auto& [_, p] : occ)
			if (not ans[p.first]) ans[p.first] = len;
	}
}
