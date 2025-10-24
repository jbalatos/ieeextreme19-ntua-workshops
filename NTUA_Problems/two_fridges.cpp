#include <bits/stdc++.h>
using namespace std;

#define MAXN 110

int n;
pair<int, int> elem[MAXN];

bool in_range (int t, pair<int, int> rng)
{
	return rng.first <= t and t <= rng.second;
}

int main ()
{
	scanf("%d", &n);
	for (int i=1; i<=n; ++i)
		scanf("%d%d", &elem[i].first, &elem[i].second);

	for (int t1 = -100; t1 <= 100; ++t1)
		for (int t2 = -100; t2 <= 100; ++t2) {
			bool valid = true;
			for (int i=1; i<=n; ++i) {
				if (not in_range(t1, elem[i]) and not in_range(t2, elem[i]))
					valid = false;
			}
			if (valid) {
				printf("%d %d\n", t1, t2);
				return 0;
			}
		}

	printf("-1\n");
}
