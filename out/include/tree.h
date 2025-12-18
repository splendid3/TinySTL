#include <utility>
#include <cassert>
#include <iostream>
#include "alloc.h"

using namespace std;

template <class K, class V>
struct AVLTREE_node
{
	pair<K, V> _kv;
	AVLTREE_node<K, V> *parent;
	AVLTREE_node<K, V> *rchild;
	AVLTREE_node<K, V> *lchild;
	int bf;

	AVLTREE_node(const pair<K, V> &kv) : _kv(kv), parent(nullptr), rchild(nullptr), lchild(nullptr), bf(0) {}

	bool operator==(const AVLTREE_node &tmp)
	{
		return _kv.first == tmp._kv.first;
	}
};

template <class K, class V>
class AVLTREE
{
	typedef AVLTREE_node<K, V> node;

public:
	AVLTREE() = default;
	AVLTREE(const AVLTREE<K, V> &tree);
	~AVLTREE();
	void inorder() { inorder(header); }
	bool insert(const pair<K, V> &kv);
	inline node find(const K &key);
	int size() { return m_size; }

private:
	node *header;
	size_t m_size;
	void right_revolve(node *value);
	void left_revolve(node *value);
	void LR_revolve(node *value);
	void RL_revolve(node *value);
	void inorder(const node *);
	node *Copy(node *root);
	void _Destory(node *root);
};

template <class K, class V>
bool AVLTREE<K, V>::insert(const pair<K, V> &kv)
{
	if (header == nullptr)
	{
		header = new node(kv);
		m_size++;
		return true;
	}
	node *parent, *cur;
	cur = header;
	while (cur)
	{
		parent = cur;
		if (kv.first > cur->_kv.first)
		{
			cur = parent->rchild;
		}
		else if (kv.second < cur->_kv.first)
		{
			cur = parent->lchild;
		}
		else
		{
			return false;
		}
	}
	cur = new node(kv);
	if (kv.first > parent->_kv.first)
	{
		parent->rchild = cur;
	}
	else
	{
		parent->lchild = cur;
	}
	cur->parent = parent;
	while (parent)
	{
		if (parent->rchild == cur)
		{
			parent->bf++;
		}
		else
		{
			parent->bf--;
		}
		if (parent->bf == 0)
		{
			break;
		}
		else if (parent->bf == 1 || parent->bf == -1)
		{
			cur = parent;
			parent = parent->parent;
		}
		else if (parent->bf == 2 || parent->bf == -2)
		{
			if (parent->bf == 2)
			{
				if (cur->bf == 1)
				{
					left_revolve(parent);
				}
				else
				{
					RL_revolve(parent);
				}
			}
			else if (parent->bf == -2)
			{
				if (parent->bf == -1)
				{
					right_revolve(parent);
				}
				else
				{
					LR_revolve(parent);
				}
			}
		}
		else
		{
			assert(false);
		}
	}
	m_size++;
	return true;
}

template <class K, class V>
void AVLTREE<K, V>::right_revolve(node *parent)
{
	node *subL = parent->lchild;
	node *subLR = subL->right;
	node *grandpaernt = parent->parent;

	parent->lchild = subLR;
	if (subLR)
		subLR->parent = parent;

	subL->rchild = parent;
	parent->parent = subL;

	// 处理
	if (grandpaernt == nullptr)
	{
		header = subL;
		subL->parent = nullptr;
	}
	else
	{
		if (grandpaernt->rchild == parent)
			grandpaernt->rchild = subL;
		else
			grandpaernt->lchild = subL;
		subL->parent = grandpaernt;
	}

	parent->bf = 0;
	subL->bf = 0;
}

template <class K, class V>
void AVLTREE<K, V>::left_revolve(node *parent)
{
	node *grandparent = parent->parent;
	node *subR = parent->rchild;
	node *subRL = subR->lchild;

	parent->rchild = subRL;
	if (subRL)
	{
		subRL->parent = parent;
	}

	subR->lchild = parent;
	parent->parent = subR;

	if (grandparent == nullptr)
	{
		header = subR;
		subR->parent = nullptr;
	}
	else
	{
		if (grandparent->rchild = parent)
			grandparent->rchild = subR;
		else
			grandparent->lchild = subR;
		subR = grandparent;
	}

	parent->bf = 0;
	subR->bf = 0;
}

template <class K, class V>
void AVLTREE<K, V>::LR_revolve(node *parent)
{
	node *subL = parent->lchild;
	node *subLR = subL->rchild;

	int bf = subLR->bf;

	left_revolve(subL);
	right_revolve(parent);

	if (bf == 0)
	{
		subL->bf = 0;
		subLR->bf = 0;
		parent->bf = 0;
	}
	else if (bf == -1)
	{
		subL->bf = 0;
		subLR->bf = 0;
		parent->bf = 1;
	}
	else if (bf == 1)
	{
		subL->bf = -1;
		subLR->bf = 0;
		parent->bf = 0;
	}
	else
	{
		assert(false);
	}
}

template <class K, class V>
void AVLTREE<K, V>::RL_revolve(node *parent)
{
	node *subR = parent->rchild;
	node *subRL = subR->lchild;

	int bf = subRL->bf;

	left_revolve(subR);
	right_revolve(parent);

	if (bf == 0)
	{
		subR->bf = 0;
		subRL->bf = 0;
		parent->bf = 0;
	}
	else if (bf == -1)
	{
		subR->bf = 1;
		subRL->bf = 0;
		parent->bf = 0;
	}
	else if (bf == 1)
	{
		subR->bf = 0;
		subRL->bf = 0;
		parent->bf = -1;
	}
	else
	{
		assert(false);
	}
}

template <class K, class V>
typename AVLTREE<K, V>::node AVLTREE<K, V>::find(const K &key)
{
	node *cur = header;
	while (cur)
	{
		pair<K, V> kv = cur->_kv;
		if (kv.first > key)
		{
			cur = cur->lchild;
		}
		else if (kv.first < key)
		{
			cur = cur->rchild;
		}
		else
		{
			return cur;
		}
	}
	return nullptr;
}

template <class K, class V>
void AVLTREE<K, V>::inorder(const node *value)
{
	if (!value)
	{
		return;
	}
	inorder(value->lchild);
	pair<K, V> kv = value->_kv;
	cout << kv.first << "  " << kv.second << endl;
	inorder(value->rchild);
}

template <class K, class V>
AVLTREE<K, V>::AVLTREE(const AVLTREE<K, V> &tree)
{
	header = Copy(tree.header);
	m_size = tree.size();
}

template <class K, class V>
typename AVLTREE<K, V>::node *AVLTREE<K, V>::Copy(node *root)
{
	node *cur = header;
	if (!cur)
	{
		return nullptr;
	}
	pair<K, V> kv = cur->_kv;
	node *new_node = new node(kv);
	new_node->lchild = Copy(cur->lchild);
	new_node->rchild = Copy(cur->rchild);
	return new_node;
}

template <class K, class V>
AVLTREE<K, V>::~AVLTREE()
{
	_Destory(header);
}

template <class K, class V>
void AVLTREE<K, V>::_Destory(node *root)
{
	if (!root)
	{
		return;
	}
	_Destory(root->lchild);
	_Destory(root->rchild);
	delete root;
}

// RB_tree
// RB_tree节点定义
typedef bool _rb_tree_color_type;

const _rb_tree_color_type _rb_tree_red = false;
const _rb_tree_color_type _rb_tree_black = true;

struct _rb_tree_node_base
{
	typedef _rb_tree_color_type color_type;
	typedef _rb_tree_node_base *base_ptr;

	color_type color;
	base_ptr parent;
	base_ptr left;
	base_ptr right;

	static base_ptr minimum(base_ptr x)
	{
		while (x->left != 0)
			x = x->left;
		return x;
	}

	static base_ptr maximum(base_ptr x)
	{
		while (x->right != 0)
			x = x->right;
		return x;
	}
};

template <class Value>
struct _rb_tree_node : _rb_tree_node_base
{
	typedef _rb_tree_node<Value> *link_type;
	Value value_field;
};

// RB_tree迭代器定义
struct _rb_tree_base_iterator
{
	typedef _rb_tree_node_base *base_ptr;
	// 这里还有一个迭代的种类
	typedef ptrdiff_t difference_type;

	base_ptr node;

	void increment()
	{
		if (node->right)
		{
			node = node->right;
			while (node->left)
				node = node->left;
		}
		else
		{
			base_ptr y = node->parent;
			while (node == y->right)
			{
				node = y;
				y = y->parent;
			}
			if (node->right != y)
			{ // 这个代码对普通节点都成立，但对end节点不成立（有这样一种情况，root节点就是最大节点）
				node = y;
			}
		}
	}
	void decrement()
	{
		if (node->color == _rb_tree_red && node->parent->parent == node)
		{
			node = node->right;
		}
		else if (node->left)
		{
			base_ptr y = node->left;
			while (y->right)
			{
				y = y->right;
			}
			node = y;
		}
		else
		{
			base_ptr y = node->parent;
			while (node == y->left)
			{
				node = y;
				y = y->parent;
			}
			node = y;
		}
	}
};

template <class Value, class Ref, class Ptr>
struct _rb_tree_iterator : public _rb_tree_base_iterator
{
	typedef Value value_type;
	typedef Ref reference;
	typedef Ptr pointer;

	typedef _rb_tree_iterator<Value, Value &, Value *> iterator;
	typedef _rb_tree_iterator<Value, const Value &, const Value> const_iterator;
	typedef _rb_tree_iterator<Value, Ref, Ptr> self;
	typedef _rb_tree_node<Value> *link_type;

	_rb_tree_iterator() = default;
	_rb_tree_iterator(link_type &x)
	{
		node = x;
	}

	_rb_tree_iterator(const link_type &x)
	{
		node = x;
	}

	_rb_tree_iterator(const iterator &it)
	{
		node = it.node;
	}

	bool operator==(const iterator &tmp)
	{
		return node == tmp.node;
	}

	bool operator!=(const iterator &tmp)
	{
		return node != tmp.node;
	}

	reference operator*() const
	{
		return link_type(node)->value_field;
	}

	pointer operator->() const
	{
		return &(operator*());
	}

	self &operator++()
	{
		increment();
		return *this;
	}

	self operator++(int)
	{
		self tmp = *this;
		increment();
		return tmp;
	}
	self &operator--()
	{
		decrement();
		return *this;
	}

	self operator--(int)
	{
		self tmp = *this;
		decrement();
		return tmp;
	}
};

template <class Key, class Value, class KeyofValue, class Compare,class alloc=simple_alloc<0>>
class rb_tree
{
protected:
	typedef void *void_pointer;
	typedef _rb_tree_node_base *base_ptr;
	typedef _rb_tree_node<Value> rb_tree_node;
	typedef _rb_tree_color_type color_type;

public:
	typedef Key key_type;
	typedef Value value_type;
	typedef value_type *pointer;
	typedef value_type &reference;
	typedef _rb_tree_node<Value> *link_type;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;

protected:
	link_type get_node()
	{
		link_type ret=(link_type)alloc::allocate(sizeof(rb_tree_node));
		//link_type ret = new _rb_tree_node<Value>();
		return ret;
	}
	void put_node(link_type p)
	{
		alloc::deallocate((void*)p, sizeof(rb_tree_node));
		//delete p;	
	}
	link_type create_node(const value_type &x)
	{
		link_type tmp = get_node();
		tmp->value_field = x;
		tmp->color = _rb_tree_red;
		tmp->left = 0;
		tmp->right = 0;
		tmp->parent = 0;
		return tmp;
	}

	link_type clone_type(link_type x)
	{
		link_type tmp = create_node(x->value_field);
		tmp->color = x->color;
		tmp->left = 0;
		tmp->right = 0;
		return tmp;
	}

	void destroy_node(link_type p)
	{
		put_node(p);
	}

protected:
	size_type node_count;
	link_type header;
	Compare key_compare;

	link_type &root() const { return (link_type &)header->parent; };
	link_type &leftmost() const { return (link_type &)header->left; }
	link_type &rightmost() const { return (link_type &)header->right; }

	static link_type &left(link_type x) { return (link_type &)x->left; }
	static link_type &right(link_type x) { return (link_type &)x->right; }
	static link_type &parent(link_type x) { return (link_type &)x->parent; }
	static reference value(link_type x) { return x->value_field; }
	static color_type &color(base_ptr x) { return (color_type &)(link_type(x)->color); }
	static const Key &key(link_type x) { return KeyofValue()(value(x)); } // 啥意思啊

	// 为什么不调用header
	static link_type minmum(link_type x) { return (link_type)_rb_tree_node_base::minimum(x); }
	static link_type maxmum(link_type x) { return (link_type)_rb_tree_node_base::maximum(x); }

public:
	typedef _rb_tree_iterator<value_type, reference, pointer> iterator;

private:
	iterator _insert(base_ptr x, base_ptr y, const value_type &v); // 这里怎么传两个指针啊
	link_type _copy(link_type x, link_type p);
	void _erase(link_type x);
	void clear(link_type root);
	void init()
	{
		header = get_node();
		color(header) = _rb_tree_red;
		root() = 0;
		leftmost() = header;
		rightmost() = header;
	}

public:
	rb_tree(const Compare &comp = Compare()) : node_count(0), key_compare(comp)
	{
		init();
	}

	~rb_tree()
	{
		clear((link_type)header->parent);
		put_node(header);
	}

	rb_tree<Key, Value, KeyofValue, Compare> operator=(const rb_tree<Key, Value, KeyofValue, Compare> &x);

public:
	Compare key_comp() const { return key_compare; }
	iterator begin() { return iterator(leftmost()); }
	iterator end() { return iterator(header); }
	bool empty() const { return node_count == 0; }
	size_type size() const { return node_count; }
	size_type max_size() const { return size_type(-1); }

public:
	pair<iterator, bool> insert_unique(const value_type &x);
	iterator insert_equal(const value_type &x);
	iterator find(const Key &k);
};

template <class Key, class value_type, class KeyofValue, class Compare, class alloc>
void rb_tree<Key, value_type, KeyofValue, Compare,alloc>::clear(link_type root)
{
	if (!root)
	{
		return;
	}
	clear((link_type)root->left);
	clear((link_type)root->right);
	destroy_node(root);
	return;
}

template <class Key, class value_type, class KeyofValue, class Compare, class alloc>
typename rb_tree<Key, value_type, KeyofValue, Compare,alloc>::iterator rb_tree<Key, value_type, KeyofValue, Compare,alloc>::insert_equal(const value_type &v)
{
	link_type y = header;
	link_type x = root();
	while (x)
	{
		y = x;
		x = key_compare(KeyofValue()(v), key(x)) ? left(x) : right(x);
	}
	return _insert(x, y, v);
}

template <class Key, class value_type, class KeyofValue, class Compare, class alloc>
pair<typename rb_tree<Key, value_type, KeyofValue, Compare,alloc>::iterator, bool> rb_tree<Key, value_type, KeyofValue, Compare,alloc>::insert_unique(const value_type &v)
{
	link_type y = header;
	link_type x = root();
	bool comp = true;
	while (x)
	{
		y = x;
		comp = key_compare(KeyofValue()(v), key(x));
		x = comp ? left(x) : right(x);
	}
	if (y == header)
	{
		return pair<iterator, bool>(_insert(x, y, v), true);
	}
	iterator j = iterator(y);
	if (comp)
	{
		if (j == begin())
		{
			return pair<iterator, bool>(_insert(x, y, v), true);
		}
		else
		{
			--j;
		}
	}
	if (key_compare(key(static_cast<link_type>(j.node)), KeyofValue()(v)))
	{
		return pair<iterator, bool>(_insert(x, y, v), true);
	}
	return pair<iterator, bool>(j, false);
}

template <class Key, class value_type, class KeyofValue, class Compare,class alloc>
typename rb_tree<Key, value_type, KeyofValue, Compare,alloc>::iterator rb_tree<Key, value_type, KeyofValue, Compare,alloc>::_insert(base_ptr x_, base_ptr y_, const value_type &v)
{
	link_type x = static_cast<link_type>(x_);
	link_type y = static_cast<link_type>(y_);
	link_type z = create_node(v);
	if (y == header)
	{
		root() = z;
		leftmost() = z;
		rightmost() = z;
		parent(z) = header;
	}
	else if (key_compare(KeyofValue()(v), key(y)))
	{
		left(y) = z;
		parent(z) = y;
		if (y == leftmost())
		{
			leftmost() = z;
		}
	}
	else
	{
		right(y) = z;
		parent(z) = y;
		if (y == rightmost())
		{
			rightmost() = z;
		}
	}

	_rb_tree_rebalance(z, header->parent);
	++node_count;
	return iterator(z);
}

inline void _rb_tree_rotate_left(_rb_tree_node_base *x, _rb_tree_node_base *&root)
{
	_rb_tree_node_base *y = x->right;
	_rb_tree_node_base *parent = x->parent;
	x->right = y->left;
	if (y->left)
	{
		y->left->parent = x;
	}
	y->parent = parent;
	if (x == root)
	{
		root = y;
	}
	else if (parent->left == x)
	{
		parent->left = y;
	}
	else
	{
		parent->right = y;
	}
	y->left = x;
	x->parent = y;
}

inline void _rb_tree_rotate_right(_rb_tree_node_base *x, _rb_tree_node_base *&root)
{
	_rb_tree_node_base *y = x->left;
	_rb_tree_node_base *parent = x->parent;
	x->left = y->right;
	if (y->right)
	{
		y->right->parent = x;
	}
	y->parent = parent;
	if (x == root)
	{
		root = y;
	}
	else if (parent->right == x)
	{
		parent->right = y;
	}
	else
	{
		parent->left = y;
	}
	y->right = x;
	x->parent = y;
}

inline void _rb_tree_rebalance(_rb_tree_node_base *x, _rb_tree_node_base *&root)
{
	x->color = _rb_tree_red;
	while (x != root && x->parent->color == _rb_tree_red)
	{
		if (x->parent == x->parent->parent->left)
		{
			_rb_tree_node_base *y = x->parent->parent->right;
			if (y && y->color == _rb_tree_red)
			{
				x->parent->color = _rb_tree_black;
				y->color = _rb_tree_black;
				x->parent->parent->color = _rb_tree_red;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->right)
				{
					x = x->parent;
					_rb_tree_rotate_left(x, root);
				}
				x->parent->color = _rb_tree_black;
				x->parent->parent->color = _rb_tree_red;
				_rb_tree_rotate_right(x->parent->parent, root);
			}
		}
		else if (x->parent == x->parent->parent->right)
		{
			_rb_tree_node_base *y = x->parent->parent->left;
			if (y && y->color == _rb_tree_red)
			{
				x->parent->color = _rb_tree_black;
				y->color = _rb_tree_black;
				x->parent->parent->color = _rb_tree_red;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->left)
				{
					x = x->parent;
					_rb_tree_rotate_right(x, root);
				}
				x->parent->color = _rb_tree_black;
				x->parent->parent->color = _rb_tree_red;
				_rb_tree_rotate_left(x->parent->parent, root);
			}
		}
	}
	root->color = _rb_tree_black;
}

template <class Key, class value_type, class KeyofValue, class Compare, class alloc>
typename rb_tree<Key, value_type, KeyofValue, Compare,alloc>::iterator
rb_tree<Key, value_type, KeyofValue, Compare,alloc>::find(const Key &k)
{
	link_type y = header;
	link_type x = root();
	while (x)
	{
		if (!key_compare(key(x), k))
		{
			y = x;
			x = left(x);
		}
		else
		{
			x = right(x);
		}
	}
	iterator j = iterator(y);
	return (j == end() || key_compare(k, key(static_cast<link_type>(j.node)))) ? end() : j;
}