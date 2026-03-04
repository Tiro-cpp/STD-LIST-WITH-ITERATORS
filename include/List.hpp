#pragma once
#include <cstddef>
#include <utility>
#include "Forward.hpp"
#include <type_traits>
template <typename T>
class List {
    private:
        struct Node {
            T data;
            Node* next = nullptr;
            Node* prev = nullptr;
            Node() = default;

            template<typename ...Args>
            Node(Args&&... values)
            : data(forward<Args>(values)...) {} 
        };

        Node* sentinel;
        size_t Size = 0;
        public:

        template<bool isconst >
        struct my_iterator {            
                Node* curr;
            public:
                using pointer = std::conditional_t < isconst, const T*, T* >;
                using reference = std::conditional_t < isconst, const T&, T& >;
                using difference_type = std::ptrdiff_t;
                using iterator_category = std::bidirectional_iterator_tag;
                using value_type = T;

                my_iterator(Node* n): curr{n} {}
                
                template<bool B = isconst, typename =  std::enable_if_t<B> >
                my_iterator(const my_iterator<false>& other ): curr{other.curr} {}

                my_iterator& operator++(){
                    curr = curr->next;
                    return *this; 
                }
                my_iterator& operator--(){
                    curr = curr->prev;
                    return *this;
                }
                my_iterator operator++(int){
                    auto tmp = *this;
                    curr = curr->next;
                    return tmp;         
                }   
                my_iterator operator--(int){
                    auto tmp = *this;
                    curr = curr->prev;
                    return tmp;
                }
                bool operator!=( const my_iterator& other ) const {
                    return curr != other.curr;
                }
                bool operator==(const my_iterator& other) const {
                    return curr == other.curr;
                }
                reference operator*() const { return curr->data; }
                pointer operator->() const { return &curr->data; }

                
        };

        using iterator = my_iterator<false>;
        using const_iterator = my_iterator<true>;

        template<bool isconst>
        struct my_reverse_iterator {
            public:
                using base_iterator = std::conditional_t<isconst, const_iterator, iterator>;
                base_iterator it;

                my_reverse_iterator(base_iterator iter ): it(iter) {}

                my_reverse_iterator& operator++(){
                    --it;
                    return *this;
                }
                my_reverse_iterator& operator--(){
                    ++it;
                    return this;
                }
                my_reverse_iterator& operator++(int){
                    auto tmp = it;
                    --it;
                    return tmp;
                }   
                my_reverse_iterator& operator--(int){
                    auto tmp = it;
                    ++it;
                    return tmp;
                }
                bool operator!=( const my_reverse_iterator& other ) const {
                    return it != other.it; 
                }
                bool operator==( const my_reverse_iterator& other) const {
                    return it == other.it;
                }
                T& operator*() const { 
                    auto tmp = it;
                    --tmp;
                    return tmp.curr->data;
                }
                T* operator->() const { 
                    auto tmp = it;
                    --tmp;
                    return &tmp;
                }
        };
        using reverse_iterator = my_reverse_iterator<false>;
        using const_reverse_iterator = my_reverse_iterator<true>;

        iterator begin() { return iterator(sentinel->next); }
        iterator end() { return iterator(sentinel); }
        const_iterator begin() const { return const_iterator(sentinel->next); }
        const_iterator end() const { return const_iterator(sentinel); }
        const_iterator cbegin() const noexcept { return const_iterator(sentinel->next); }
        const_iterator cend() const noexcept { return const_iterator(sentinel); }

        reverse_iterator rbegin() { return reverse_iterator(end()); }
        reverse_iterator rend() { return reverse_iterator(begin()); }
        const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
        const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
        const_reverse_iterator crbegin() const noexcept { return const_reverse_iterator(end()); }
        const_reverse_iterator crend() const noexcept{ return const_reverse_iterator(begin()); }


    public: 
        List();
        List(size_t size, const T& value = T());
        List(const List& other );
        List( List&& other );
        List(std::initializer_list<T> list);
        List& operator=(const List& other);
    	List& operator=(List&& other);
        List& operator=( std::initializer_list<T> ilist );
        ~List();

        void assign(size_t count, const T& value);
        void assign(std::initializer_list<T> ilist );
        template<typename U,typename = std::enable_if_t<!std::is_integral_v<U>>>
        void assign(U firs, U last);
        T& front() ;
        const T& front() const;
        T& back() ;
        const T& back() const;

        bool empty() const;
        size_t size() const;
        size_t max_size() const ;
        void push_back( const T& value );
        void push_back( T&& value );
        void push_back();
        void push_front( const T& value );
        void push_front( T&& value );
        void pop_back();
        void pop_front();
        iterator insert( iterator it, const T& value );
        iterator insert( iterator it, T&& value );
        iterator insert( iterator it, size_t count, const T& value );
        iterator insert( iterator it, std::initializer_list<T> ilist );


        template<typename... Args>
        iterator emplace(iterator it, Args&&... values);   
        template<typename... Args>
        iterator emplace_back(Args&&... values);
        template<typename... Args>
        iterator emplace_front(Args&&... values);
        iterator erase( iterator it );
        iterator erase( iterator begin, iterator end);
        void resize( size_t count );
        void resize( size_t count, const T& value);
        void swap( List& other );
        void unique();
        void merge( List& other ); 
        void clear();
        
           
};

template<typename T>
List<T>::List(): sentinel{new Node()} {

    sentinel -> next = sentinel;
    sentinel -> prev = sentinel;
    Size = 0;
}
template<typename T>
List<T>::List( size_t size, const T& value ): List() {
    --size;
    for(size_t i{}; i < size; ++i) {
        push_back(value);
    }
}

template<typename T>
List<T>::List(const List& other): List() {
    for(auto it = other.begin(); it != other.end(); ++it) {
        push_back(*it); 
    }
    Size = other.Size;
}

template<typename T>
List<T>::List( List&& other ): List() {
    clear();
    sentinel->next = other.sentinel->next;
    sentinel->prev = other.sentinel->prev;
    sentinel->next->prev = sentinel;
    sentinel->prev->next = sentinel;
    Size = other.Size;

    other.sentinel->next = other.sentinel;
    other.sentinel->prev = other.sentinel;

    other.Size = 0;
}

template<typename T>
List<T>::List(std::initializer_list<T> list): List() {
	for( T val : list) { 
		push_back(val);
	}
}

template<typename T>
List<T>& List<T>::operator=(const List<T>& other) {
	if(this == &other) return *this;
    clear();

    for(auto it = other.begin(); it != other.end(); ++it){
        push_back(*it);
    }
    Size = other.Size;
	return *this;	
}

template<typename T>
List<T>& List<T>::operator=(List<T>&& other) {
	if(this == &other) return *this;
    clear();

    sentinel->next = other.sentinel->next;
    sentinel->prev = other.sentinel->prev;
    sentinel->next->prev = sentinel;
    sentinel->prev->next = sentinel;
    Size = other.Size;
    
    other.sentinel->next = other.sentinel;
    other.sentinel->prev = other.sentinel;
    return *this;

}

template<typename T>
List<T>& List<T>::operator=( std::initializer_list<T> ilist ){
    assign(ilist);
    return *this;
}

template<typename T>
List<T>::~List() { 
    clear();  
    delete sentinel;
}

template<typename T>
void List<T>::clear() {
    erase(begin(), end());
}


template<typename T>
void List<T>::assign(size_t count, const T& value) {
    clear();
    for(size_t i {}; i < count; ++i){
        push_back(value);
    }

}

template<typename T>
void List<T>::assign(std::initializer_list<T> ilist) {
    clear();
	for( T val : ilist) {
		push_back(val);
	}
}
template<typename T>
template<typename U, typename>
void List<T>::assign(U first, U last) {
    for( auto val = *first; first != last; ++first ) {
		push_back(val);
	}
}


template<typename T>
T& List<T>::front() { return sentinel->next->data; }

template<typename T>
const T& List<T>::front() const { return sentinel->next->data; }

template<typename T>
T& List<T>::back() {return sentinel->prev->data; }

template<typename T>
const T& List<T>::back() const{ return sentinel->prev->data; }

template<typename T>
bool List<T>::empty() const { return sentinel->next == sentinel; }

template<typename T>
size_t List<T>::size() const { return Size; } 
template<typename T>
size_t List<T>::max_size() const {  return 768614336404564650; }

template<typename T>
void List<T>::push_back(){
    Node* node = new Node();

    node->prev = sentinel->prev;
    node->next = sentinel;

    sentinel->prev->next = node;
    sentinel->prev = node;

    ++Size;
}

template<typename T>
void List<T>::push_back(const T& value) {
    Node* node = new Node(value);

    node->prev = sentinel->prev;
    node->next = sentinel;

    sentinel->prev->next = node;
    sentinel->prev = node;

    ++Size;
    
}

template<typename T>
void List<T>::push_back( T&& value ) {
    Node* node = new Node(std::move(value));

    node->prev = sentinel->prev;
    node->next = sentinel;

    sentinel->prev->next = node;
    sentinel->prev = node;

    ++Size;
}


template<typename T>
typename List<T>::iterator  List<T>::insert(const iterator it, T&& value ) {
  
    Node* node = new Node(std::move(value));
    auto n = it.curr;
    
    node->prev = n->prev;
    node->next = n;  
    n->prev->next = node;
    n->prev = node;
    ++Size;

    return iterator(node);

}

template <typename T>
typename List<T>::iterator List<T>::insert( iterator it, const T& value) {
    
    Node* node = new Node(value);
    auto n = it.curr;
    
    node->prev = n->prev;
    node->next = n;  
    n->prev->next = node;
    n->prev = node;
    ++Size;

    return iterator(node);

}

template<typename T>
typename List<T>::iterator  
List<T>::insert(iterator it, size_t count, const T& value) {

    iterator first_inserted = it;

    for(size_t i = 0; i < count; ++i) {
        it = insert(it, value); 
        if(i == 0)
            first_inserted = it;
        ++it; 
    }

    return first_inserted;
}
template<typename T>
typename List<T>::iterator  
List<T>::insert(iterator it, std::initializer_list<T> ilist) {

    iterator first_inserted = it;
    bool first = true;

    for(const T& val : ilist) {
        it = insert(it, val);
        if(first) {
            first_inserted = it;
            first = false;
        }
        ++it; 
    }

    return first_inserted;
}

template<typename T>
typename List<T>::iterator List<T>::erase( iterator it ) {
    
    Node* node = it.curr;
    Node* next = node->next;

    node->prev->next = next;
    next->prev = node->prev;

    delete node;
    --Size;

    return iterator(next);
}
template<typename T>
typename List<T>::iterator List<T>::erase(iterator b, iterator end) {
    while ( b != end ) {
        b = erase(b);
    }

    return b;
}
template<typename T>
void List<T>::push_front( const T& value ) {
    Node* node = new Node(value);
    node->next = sentinel->next;
    sentinel->next->prev = node;
    node->prev = sentinel;
    sentinel->next = node;
    ++Size;
}

template<typename T>
void List<T>::push_front( T&& value ) {
    Node* node = new Node(std::move(value));
    node->next = sentinel->next;
    sentinel->next->prev = node;
    node->prev = sentinel;
    sentinel->next = node;
    ++Size; 
}

template<typename T>
void List<T>::pop_back() {
    iterator it(sentinel->prev);
    erase(it);
}    

template<typename T>
void List<T>::pop_front() {
    auto it = begin();
    it = erase(it);
}

template<typename T>
void List<T>::resize(size_t count) {
    if(count == Size ){ return;
    } 
    else if(count < Size){
        for(size_t i{Size}; i > count; --i) {
            pop_back();
        }
    }else if(count > Size){
        for(size_t i{count}; i < Size; ++i){
            push_back();
        }
    }    
}
template<typename T>
void List<T>::resize(size_t count, const T& value){
    if (count == Size )  return;
    else if (count < Size) {
        for(size_t i{Size}; i > count; --i) {
            pop_back();
        }
    }else if(count > Size){
        for(size_t i{Size}; i < count; ++i){
            push_back(value);
        }
    }    
}

template<typename T>
void List<T>::swap(List<T>& other) {
    std::swap(sentinel->next, other.sentinel->next);
    std::swap(sentinel->prev, other.sentinel->prev);
    std::swap(sentinel->next->prev, other.sentinel->next->prev);
    std::swap(sentinel->prev->next, other.sentinel->prev->next);
    std::swap(Size, other.Size);
}


template<typename T>
void List<T>::unique() {
    if (sentinel == sentinel->next) return; 
    Node* current = sentinel->next;
    while (current != sentinel) {
        if (current->data == current->next->data) {    
        Node* duplicate = current->next;
            current->next = duplicate->next;

            if (duplicate->next)
                duplicate->next->prev = current;
            else
                sentinel->prev = current;   
            delete duplicate;
            --Size;
            
        }
        else {
            current = current->next;
        }
    }

}

template<typename T>
void List<T>::merge(List& other) {

    if (this == &other) return;

    Node* r = sentinel->next;
    Node* l = other.sentinel->next;

    List result;

    while (r != sentinel && l != other.sentinel) {
        if (r->data <= l->data) {
            result.push_back(r->data);
            r = r->next;
        } else {
            result.push_back(l->data);
            l = l->next;
        }
    }

    while (r != sentinel) {
        result.push_back(r->data);
        r = r->next;
    }

    while (l != other.sentinel) {
        result.push_back(l->data);
        l = l->next;
    }

    clear();
    other.clear();
    *this = std::move(result);
}


template<typename T>
template<typename... Args>  
typename List<T>::iterator List<T>::emplace(iterator it, Args&&... values){
      
    
    if (it == begin()) {
        return emplace_front(forward<Args>(values)...);
    } else if ( it == end()) {
        return emplace_back(forward<Args>(values)...);
    } else {
        Node* node = new Node(forward<Args>(values)...);
        node->next = it.curr;
        node->prev = it.curr->prev;
        it.curr->prev->next = node;
        it.curr->prev = node;
        ++Size;
        return iterator(node);
    }
}


template<typename T>
template<typename... Args>
typename List<T>::iterator List<T>::emplace_back(Args&&... values){
    Node* node = new Node(forward<Args>(values)...);
    if (sentinel->next == sentinel) {
        node->next = node->prev = sentinel;
        sentinel->next = sentinel->prev = node;
    } else {
        sentinel->prev->next = node;
        node->prev = sentinel->prev;
        sentinel->prev = node;
        node->next = sentinel;
    }
    
    ++Size;
    return iterator(node);
}


template<typename T>
template<typename... Args>
typename List<T>::iterator List<T>::emplace_front(Args&&... values){
    Node* node = new Node(forward<Args>(values)...);
    node->next = sentinel->next;
    sentinel->next = node;
    ++Size;

    return iterator(node);
}

