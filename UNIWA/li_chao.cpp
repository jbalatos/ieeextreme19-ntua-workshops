#include <bits/stdc++.h>
using namespace std;

struct line {
	int a, b;
	line (int a = 0, int b = INT_MIN) : a(a), b(b) {}
	long long operator () (int x) { return 1ll * a * x + b; }
};

struct li_chao_tree {
	struct node {
		int l, r;
		line ln;
		node *left = 0, *right = 0;

		node (int l = 1, int r = 1) : l(l), r(r) {}
		node (node *left, node *right)
			: l(left->l), r(right->r), left(left), right(right)
		{}
	};

	node *root;

	li_chao_tree (int from, int to) : root(build(from, to)) {}
	~li_chao_tree () { destroy(root); }

	node* build (int from, int to)
	{
		int m = (from + to) / 2;
		if (from == to - 1) return new node(from, to);
		else return new node(build(from, m), build(m, to));
	}

	void destroy (node *u)
	{
		if (u->left) destroy(u->left);
		if (u->right) destroy(u->right);
		delete u;
	}

	void insert (line ln) { insert(root, ln); }
	void insert (node *u, line ln)
	{
		int m = (u->l + u->r) / 2;
		bool intersects_l = ln(u->l) > u->ln(u->l);
		bool intersects_m = ln(m) > u->ln(m);

		if (intersects_m) swap(ln, u->ln);
		if (u->l == u->r - 1) return;
		else if (intersects_l != intersects_m)
			insert(u->left, ln);
		else
			insert(u->right, ln);
	}

	long long get_max (int x) { return get_max(root, x); }
	long long get_max (node *u /* initially root */, int x)
	{
		int m = (u->l + u->r) / 2;
		if (u->l == u->r - 1) return u->ln(x);
		else if (x < m)
			return max(u->ln(x), get_max(u->left, x));
		else
			return max(u->ln(x), get_max(u->right, x));
	}
};

int main ()
{
	li_chao_tree lc(1, 100);
	lc.insert(line(3, 5));
	printf("%lld\n", lc.get_max(42));
}
