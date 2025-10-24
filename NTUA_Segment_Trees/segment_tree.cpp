#include <bits/stdc++.h>
using namespace std;

template <typename D, D def_value, typename R, R def_return>
struct SegTree {
	struct node {
		D value;
		int l, r;
		node *left, *right;
	};

	/* user-defined functions */
	using to_data_fn = function<D(int, int)>;
	using to_result_fn = function<R(const node& self)>;
	using pull_fn = function<void(node& self)>;
	using merge_fn = function<R(const node& self, R& lval, R& rval)>;
	to_data_fn to_data;
	to_result_fn to_result;
	pull_fn pull;
	merge_fn merge;

	/* data */
	node nil { def_value, INT_MAX, INT_MIN, &nil, &nil };
	node *root;

	/* helper methods */
	node * leaf (int pos, int val)
	{ return new node{ to_data(pos, val), pos, pos, &nil, &nil }; }

	node * inner (node *left, node *right)
	{
		node *ret = new node{
			D(),
			min(left->l, right->l), max(left->r, right->r),
			left, right
		};
		pull(*ret);
		return ret;
	}

	/* implementation methods */
	node * build (int l, int r, const vector<int>& a)
	{
		if (l == r) return leaf(l, a[l]);
		else if (l > r) return &nil;
		int m = (l + r) / 2;
		return inner(build(l, m, a), build(m + 1, r, a));
	}

	void update (node *u, int pos, int val)
	{
		int m = (u->l + u->r) / 2;
		if (u->l == u->r)
			return void(u->value = to_data(pos, val));
		if (u->l <= m) update(u->left, pos, val);
		else update(u->right, pos, val);
		pull(u);
	}

	R query (node *u, int l, int r)
	{
		if (u == &nil or r < u->l or u->r < l)
			return def_return;
		if (l <= u->l and u->r <= r)
			return to_result(u);
		return merge(query(u->left, l, r), query(u->right, l, r));
	}

	/* API methods */
	SegTree (to_data_fn to_data, to_result_fn to_result,
			pull_fn pull, merge_fn merge,
			int sz, const vector<int>& a)
		: to_data(to_data), to_result(to_result), pull(pull), merge(merge),
		root(build(1, sz, a)) {}

	void update (int pos, int val) { update(root, pos, val); }

	R query (int l, int r) { return query(root, l, r); }
};

int main ()
{
	vector<int> vec = {0, 1, 2, 3, 4, 5};
	SegTree<int, 0, int, 0> st(
			[](int pos, int val) { return val; },
			[](const auto& self) { return self.value; },
			[](auto& self) {
				self.value = self.left->value + self.right->value;
			},
			[](const auto& self, auto& lval, auto& rval) {
				return lval + rval;
			},
			5, vec);
}
