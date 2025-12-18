//list节点

template<class T>
struct _list_node {
    typedef _list_node<T>* pointer;
    pointer prve;
    pointer next;
    T data;
};

//list iterator

template<class T, class Ref, class Ptr>
class _list_iterator {
    typedef _list_iterator<T, T&, T*> iterator;
    typedef _list_iterator<T, Ref, Ptr> self;

    typedef bidirectional_iterator_tag iterator_category;
    typedef T value_type;
    typedef Ptr pointer;
    typedef Ref reference;
    typedef _list_node<T>* link_type;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    link_type node;

    _list_iterator(link_type x) :node(x) {};
    _list_iterator() {};
    _list_iterator(const iterator& x) :node(x.node) {};

    bool operator==(const self& x)const {
        return node == x.node;
    }

    bool operator!=(const self& x)const {
        return node != x.node;
    }
    reference operator*()const {
        return node->data;
    }

    pointer operator->()const {
        return &(node->data);
    }

    self& operator++() {
        node = node->next;
        return *this;
    }

    self operator++(int) {
        self tmp = *this;
        ++*this;
        return tmp;
    }

    self& operator--() {
        node = node->prve;
        return *this;
    }
    self operator--(int) {
        self tmp = *this;
        --*this;
        return tmp;
    }

};

//list节点
template<class T, class Alloc>
class list {
protected:
    typedef _list_node<T> list_node;
public:
    typedef T value_type;
    typedef T* pointer;
    typedef T& reference;
    typedef _list_iterator<T, T&, T*> iterator;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef _list_node<T>* link_type;


    typedef _list_node* link_type;

    //构造函数
protected:
    typedef allocator<list_node> list_node_allocator;

    link_type get_node() { return list_node_allocator::allocate(); }
    void put_node(link_type p) { list_node_allocator::deallocate(p); }
    link_type create_node(const T& x) {
        link_type p = get_node();
        construct(&p->data, x);
        return p;
    }
    void destroy_node(link_type p) {
        destroy(&p->data);
        put_node(p);
    }
public:
    iterator insert(iterator position, const T& x) {
        link_type tmp = create_node(x);
        tmp->prve = position.node->prve;
        tmp->next = position.node;
        position.node->prve->next = tmp;
        position.node->prve = tmp;
        return iterator(tmp);
    }

    void push_back(const T& x) {
        insert(end(), x);
    }

    void push_front(const T& x) {
        insert(begin(), x);
    }

    void erase(iterator position) {
        link_type tmp = position.node;
        tmp->prve->next = tmp_.next;
        tmp->next->prve = tmp_.prve;
        destroy_node(tmp);
    }

    void pop_front() {
        erase(begin());
    }

    void pop_back() {
        erase(--end());
    }

    template<class T>
    void list<T>::clear() {
        link_type cur = node->next;
        while (cur != node) {
            link_type tmp = cur;
            cur = cur->next;
            destroy_node(tmp);
        }
    }


    template<class T>
    void list<T>::remove() {
        iterator first = begin();
        iterator last = end();
        while (first != last) {
            iterator next = first;
            ++next;
            if (*first == value) erase(first);
            first = next;
        }
    }


protected:
    link_type node;

    iterator begin() {
        return (link_type)(node->next);
    }

    iterator end() {
        return node;
    }

    bool empty()const { return node->next == node; }
    size_type size()const {}

    reference front() { return *begin(); }
    reference back() { return *(--end); }

};