#include <bits/stdc++.h>
using namespace std;

#define MAXN (int)(2e5 + 10)
int t, n;
int a[MAXN];
int dp[MAXN];

int main ()
{
	scanf("%d", &t);

	while (t--) {
		scanf("%d", &n);
		for (int i=1; i<=n; ++i) scanf("%d", &a[i]);

		int ret = 0;
		dp[0] = 0;
		for (int i=1; i<=n; ++i) {
			dp[i] = a[i] + max(dp[i - 1], 0);
			if (i % 2 == 0) {
				int tmp = -a[i] + max(
						max(-a[i - 1], -a[i - 1] + dp[i - 2]),
						0);
				dp[i] = max(dp[i], tmp); 
			}
			ret = max(ret, dp[i]);
		}

		printf("%d\n", ret);
	}
}
