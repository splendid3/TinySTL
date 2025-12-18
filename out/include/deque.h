#pragma once

#define BUFFER_SIZE 512
#define MAP_SIZE 16

template <class T, class Ref, class Ptr>
class Deque_iterator
{
	typedef Deque_iterator<T, T &, T *> iterator;
	typedef Ref reference;
	typedef Ptr pointer;
	typedef T value_type;
	typedef ptrdiff_t difference_type;
	typedef Deque_iterator _Self;

	typedef T **_Map_pointer;
	T *_M_cur;
	T *_M_first;
	T *_M_last;
	_Map_pointer _M_node;

	Deque_iterator(T *x, _Map_pointer y) : _M_cur(x), _M_first(*y), _M_last(*y + MAP_SIZE), _M_node(y) {}
	Deque_iterator() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) {}
	Deque_iterator(const iterator &x) : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}

	reference operator*() { return *_M_cur; }
	reference operator->() { return _M_cur; }

	difference_type operator-(const _Self &x) const
	{
		return BUFFER_SIZE * (_M_node - x._M_node - 1) + (_M_cur - _M_first) + (x._M_last - x._M_cur); // 默认是两个相同的deque迭代器相减，并没有做验证
	}

	_Self &operator++()
	{
		++_M_cur;
		if (_M_cur == _M_last)
		{
			_M_set_node(_M_node + 1);
			_M_cur = _M_first;
		}
		return *this;
	}

	_Self operator++(int)
	{
		_Self __tmp = *this;
		++*this;
		return __tmp;
	}

	_Self &operator--()
	{
		if (_M_cur == _M_first)
		{
			_M_set_node(_M_node - 1);
			_M_cur = _M_last;
		}
		--_M_cur;
		return *this;
	}

	_Self operator--(int)
	{
		_Self __tmp = *this;
		--*this;
		return __tmp;
	}

	_Self &operator+=(difference_type n)
	{ // 这个执行适合于向前走，不能用于向后走
		difference_type offset = n + (_M_cur - _M_first);
		if (offset >= 0 && offset < BUFFER_SIZE)
		{
			_M_cur += n;
		}
		else
		{

			difference_type node_offset = offset / BUFFER_SIZE;
			offset %= BUFFER_SIZE;
			_M_set_node(_M_node + node_offset);
			_M_cur = offset >= 0 ? _M_first + offset : _M_last + offset;
		}
		return *this;
	}

	_Self operator+(difference_type n) const
	{
		_self tmp = *this;
		return tmp += n;
	}

	_Self &operator-=(difference_type n)
	{
		return *this += -n;
	}

	_Self operator-(difference_type n) const
	{
		_Self tmp = *this;
		return tmp -= n;
	}

	reference operator[](difference_type n)
	{
		return *(*this + n);
	}

	bool operator==(const _Self &x) const { return _M_cur == x._M_cur; }
	bool operator!=(const _Self &x) const { return !(*this == x); }
	bool operator<(const _Self &x) const
	{
		return (_M_node == x._M_node) ? _M_cur < x._M_cur : _M_node < x._M_node;
	}

	void _M_set_node(_M_map_pointer new_node)
	{
		_M_node = new_node;
		_M_first = *new_node;
		_M_last = _M_first + BUFFER_SIZE;
	}
};

template <class T, class _alloc>
class deque_base
{
	typedef Deque_iterator<T, T &, T *> iterator;
	typedef _alloc allocator_type;
	allocator_type get_allocator() const { return allocator_type(); }

	deque_base();

protected:
	void _M_initialize_map(size_t);
	void _M_create_nodes(T **, T **);
	void _M_destroy_nodes(T **, T **);

	T **_M_map;
	size_t _M_size;
	iterator _M_start;
	iterator _M_finish;
};

template <class T, class Alloc = alloc, size_t BufSize = BUFFER_SIZE>
class deque
{
public:
	typedef T value_type;
	typedef value_type *pointer;
	typedef value_type &reference;

	typedef size_t size_type;

	typedef Deque_iterator<T, T &, T *> iterator;

	// 应该还有一个alloc的

protected:
	typedef pointer *map_pointer;

protected:
	iterator start;
	iterator finish;
	map_pointer map;
	size_type map_size;

public:
	iterator begin() { return start; }
	iterator end() { return finish; }
	reference operator[](const size_type n)
	{
		return start[n];
	}

	reference front() { return *start; }
	reference back() { return *(finish - 1); }
	size_type size() const { return finish - start; }

	void create_map_nodes(size_type n);
};

template <class T, class Alloc, size_t BufSize>
void deque<T, Alloc, BufSize>::create_map_nodes(size_type n)
{
	size_type map_count = n / BufSize + 1;
	map_size = max(map_count, MAP_SIZE);
	map = allocator_type().allocate(map_size);
	map_pointer nstart = map + (map_size - map_count) / 2; // 指向map的中间区域
	map_pointer nfinish = nstart + map_count - 1;

	map_pointer cur;
	for (cur = nstart; cur <= nfinish; ++cur)
	{
		*cur = allocator_type().allocate(BufSize);
	}
	// 迭代器赋值
	start.set_node(nstart);
	finish.set_node(nfinish);
	start.cur = start.first;
	finish.cur = finish.first + n % BufSize;
}
