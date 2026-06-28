#ifndef MAP_HPP
#define MAP_HPP

#include <cstddef>
#include <utility>
#include <iterator>
#include <stdexcept>


using std::pair;

template < typename Key, typename T, typename Compare=std::less<Key> >
class Map {

  public:
    typedef Key                                 key_type;
    typedef T                                   mapped_type;
    typedef std::pair<Key, T>                   value_type;
    typedef size_t                              size_type;
    typedef ptrdiff_t                           difference_type;
    typedef Compare                             key_compare;
    typedef value_type&                         reference;
    typedef const value_type&                   const_reference;
    typedef value_type*                         pointer;
    typedef const value_type*                   const_pointer;
    typedef std::random_access_iterator_tag     iterator_category;

    struct value_compare {
      Compare comp;
      value_compare(Compare c) : comp(c) {}
      bool operator()(const value_type& x, const value_type& y) const {
        return comp(x.first, y.first);
      }
    };

    friend class MapIterator;

  private:
    value_type* _data;
    size_type   _size;
    size_type   _capacity;
    Compare     _comp;

    void resize(size_type new_capacity) {
      value_type* new_data = new value_type[new_capacity];
      if ( !new_data ) throw std::bad_alloc();
      for (size_type i=0; i < _size; ++i) { new_data[i] = _data[i]; }
      delete[] _data;
      _data     = new_data;
      _capacity = new_capacity;
    }

    size_type private_find(const key_type& key) const {
      for (size_type i=0; i < _size; ++i)
        if (!_comp(_data[i].first, key) && !_comp(key, _data[i].first)) { return i; }
      return _size;
    }

    void insert_sorted(const value_type& val) {
      if (private_find(val.first) != _size) return;
      size_type pos = _size;
      for (size_type i=0; i < _size; ++i)
        if (_comp(val.first, _data[i].first)) { pos=i; break; }

      if (_size == _capacity)
        resize(_capacity == 0 ? 1 : _capacity * 2);

      for (size_type i=_size; i > pos; --i)
        _data[i] = _data[i-1];

      _data[pos] = val;
      ++_size;
    }

  public:

    // Класс итератора
    class MapIterator {
      public:
        typedef std::random_access_iterator_tag iterator_category;
        typedef typename Map::value_type        value_type;
        typedef typename Map::difference_type   difference_type;
        typedef typename Map::pointer           pointer;
        typedef typename Map::reference         reference;

      private:
        template <typename Iter>
        friend class Map<Key, T, Compare>;
        mutable pointer _curr;

      public:
        MapIterator(pointer o)       : _curr(o) {}

        MapIterator operator++()    const  { _curr++; return *this; }
        MapIterator operator++(int) const  {
          MapIterator temp = *this;
          ++_curr;
          return temp;
        }

        MapIterator operator--()    const { _curr--; return *this; }
        MapIterator operator--(int) const {
          MapIterator temp = *this;
          --(*this);
          return temp;
        }

        reference   operator*()  const { return *_curr; }
        pointer     operator->() const { return  _curr; }


        MapIterator operator+(difference_type n) const { return MapIterator(_curr + n); }
        MapIterator operator+=(difference_type n) const { _curr+=n; return MapIterator(_curr); }

        MapIterator operator-(difference_type n) const { return MapIterator(_curr - n); }
        MapIterator operator-=(difference_type n) const { _curr-=n; return MapIterator(_curr); }

        difference_type operator+(const MapIterator& o) const {
          return _curr + o._curr; }
        difference_type operator-(const MapIterator& o) const {
          return _curr - o._curr;
        }

        bool        operator==(const MapIterator& o) const {
          return _curr == o._curr; }
        bool        operator!=(const MapIterator& o) const {
          return !(_curr == o._curr); }
        bool operator>( const MapIterator& o) const { return _curr > o._curr; }
        bool operator>=(const MapIterator& o) const { return  (*this > o || *this == o); }
        bool operator< (const MapIterator& o) const { return !(*this > o || *this == o); }
        bool operator<=(const MapIterator& o) const { return  (*this < o || *this == o); }
    };

   typedef       MapIterator       iterator;
   typedef const MapIterator const_iterator;

   typedef std::reverse_iterator<iterator>              reverse_iterator;
   typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    Map() : _data(0), _size(0), _capacity(0) {}
    explicit Map(const Compare& comp) : _data(0), _size(0), _capacity(0), _comp(comp) {}
    Map(const Map& o)
      : _data(new value_type[o._capacity]), _size(o._size),
        _capacity(o._capacity), _comp(o._comp)
    {
      for (size_type i=0; i < _size; ++i) {
        _data[i].first  = o._data[i].first;
        _data[i].second = o._data[i].second;
      }
    }

    template <typename InputIt>
    Map(InputIt beg, InputIt end) : _data(0), _size(0), _capacity(0) {
      InputIt temp = beg;
      for (; temp != end; ++temp) { insert(*temp); }
    }

    template <typename InputIt>
    Map(InputIt beg, InputIt end, const Compare& op)
      : _data(0), _size(0), _capacity(0), _comp(op) {
      InputIt temp = beg;
      for (; temp != end; ++temp) { insert(*temp); }
    }

    ~Map() { clear(); }

    Map& operator=(const Map& o) {
      if (this != &o) { Map tmp(o); swap(tmp); }
      return *this;
    }

    iterator       begin()       { return iterator(_data); }
    const_iterator begin() const { return const_iterator(_data); }
    iterator         end()       { return iterator(_data+_size); }
    const_iterator   end() const { return const_iterator(_data+_size); }

    reverse_iterator rbegin()             { return reverse_iterator(end()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    reverse_iterator rend()               { return reverse_iterator(begin()); }
    const_reverse_iterator rend()   const { return const_reverse_iterator(begin()); }


    // Element access
    mapped_type& at(const key_type& key) {
      size_type pos = private_find(key);
      if (pos == _size) { throw std::out_of_range("No elem with such key"); }
      return _data[pos].second;
    }

    const mapped_type& at(const key_type& key) const {
      size_type pos = private_find(key);
      if (pos == _size) { throw std::out_of_range("No elem with such key"); }
      return _data[pos].second;
    }

    mapped_type& operator[]( const key_type& key ) {
      size_type pos = private_find(key);
      if (pos == _size) {
        insert_sorted( value_type(key, mapped_type()) );
        pos = private_find(key);
      }
      return _data[pos].second;
    }


    // Capacity
    bool      empty()    const { return _size == 0; }
    size_type size()     const { return _size; }
    size_type max_size() const { return size_type(-1) / sizeof(value_type); }

    // Modifiers
    void clear() { delete[] _data; _data=0; _size=_capacity=0; }

    std::pair<iterator, bool> insert( const value_type& value ) {
      size_type pos = private_find(value.first);
      if (pos != _size) { return std::make_pair(iterator(_data+pos), false); }
      insert_sorted(value);
      pos = private_find(value.first);
      return std::make_pair(iterator(_data+pos), true);
    }

    iterator insert(iterator pos, const value_type& value) { return insert(value).first; }

    template <typename InputIt>
    void insert(InputIt first, InputIt last) {
      iterator temp = first;
      for (; temp != last; ++temp) { insert(*temp); }
    }

    iterator erase( iterator pos ) {
      if (pos == end() || _size == 0) { return end(); }
      size_type index = pos - begin();
      for (size_type i=index; i < _size-1; ++i) {
        _data[i].first  = _data[i+1].first;
        _data[i].second = _data[i+1].second;
      }
      --_size;
      return iterator(_data+index);
    }

    iterator erase( iterator first, iterator last ) {
      if (first == last) { return first; }

      size_type first_index = first - begin();
      size_type last_index  = last  - begin();
      size_type count       = last_index - first_index;

      for (size_type i=first_index; i < _size-count; ++i)
        _data[i] = _data[i+count];

      _size -= count;
      return iterator(_data+first_index);
    }

    size_type erase( const key_type& key ) {
      iterator it = find(key);
      if ( it != end() ) { erase(it); return 1; }
      return 0;
    }

    void swap(Map& o) {
      std::swap(_data, o._data);
      std::swap(_size, o._size);
      std::swap(_capacity, o._capacity);
      std::swap(_comp, o._comp);
    }

    // Lookup
    size_type count( const key_type& key ) const {
      if ( private_find(key) != _size ) { return 1; }
      return 0;
    }

    iterator find( const key_type& key ) {
      size_type pos = private_find(key);
      return pos == _size ? end() : iterator(_data+pos);
    }

    const_iterator find( const key_type& key ) const {
      size_type pos = private_find(key);
      return pos == _size ? end() : const_iterator(_data+pos);
    }

    pair<iterator, iterator> equal_range( const key_type& key ) {
      iterator lower = lower_bound(key);
      iterator upper = upper_bound(key);
      return std::make_pair(lower, upper);
    }

    pair<const_iterator, const_iterator> equal_range( const key_type& key ) const {
      iterator lower = lower_bound(key);
      iterator upper = upper_bound(key);
      return std::make_pair(lower, upper);
    }

    iterator lower_bound( const key_type& key ) {
      size_type left  = 0;
      size_type right = _size;

      while ( left < right ) {
        size_type mid = left + (right - left) / 2;
        if ( _comp(_data[mid].first, key)) { left  = mid+1; }
        else                               { right = mid;   }
      }

      return iterator(_data + left);
    }

    const_iterator lower_bound( const key_type& key ) const {
      size_type left  = 0;
      size_type right = _size;

      while ( left < right ) {
        size_type mid = left + (right - left) / 2;
        if ( _comp(_data[mid].first, key)) { left  = mid+1; }
        else                               { right = mid;   }
      }

      return const_iterator(_data + left);
    }

    iterator upper_bound( const key_type& key ) {
      size_type left  = 0;
      size_type right = _size;

      while ( left < right ) {
        size_type mid = left + (right - left) / 2;
        if ( _comp(key, _data[mid].first)) { right = mid;   }
        else                               { left  = mid+1; }
      }

      return iterator(_data + left);
    }

    const_iterator upper_bound( const key_type& key ) const {
      size_type left  = 0;
      size_type right = _size;

      while ( left < right ) {
        size_type mid = left + (right - left) / 2;
        if ( _comp(key, _data[mid].first)) { right = mid;   }
        else                               { left  = mid+1; }
      }

      return const_iterator(_data + left);
    }

    // Observes
    key_compare key_comp() const { return _comp; }

    value_compare value_comp() const { return value_compare(_comp); }

    friend bool operator==(const Map& lhs, const Map& rhs) {
      if ( lhs.size() != rhs.size() ) return false;
      for (size_t i=0; i < lhs.size(); ++i) {
        if (lhs._data[i].first  != rhs._data[i].first ||
            lhs._data[i].second != rhs._data[i].second)
            return false;
      }
      return true;
    }

    friend bool operator!=(const Map& lhs, const Map& rhs) { return !(lhs == rhs);}

    friend bool operator<(const Map& lhs, const Map& rhs) {
      if (lhs.size() < rhs.size()) return true;
      if (rhs.size() < lhs.size()) return false;

      typename Map::const_iterator it1 = lhs.begin();
      typename Map::const_iterator it2 = rhs.begin();

      for (; it1 != lhs.end() && it2 != rhs.end(); ++it1, ++it2) {
        if (lhs._comp(it1->first, it2->first)) return true;
        if (lhs._comp(it2->first, it1->first)) return false;

        if (it1->second < it2->second) return true;
        if (it2->second < it1->second) return false;
      }

      return false;
    }

    friend bool operator<=(const Map& lhs, const Map& rhs) { return (lhs < rhs || lhs == rhs); }
    friend bool operator>( const Map& lhs, const Map& rhs) { return !(lhs <= rhs); }
    friend bool operator>=(const Map& lhs, const Map& rhs) { return !(lhs < rhs);  }
};

#endif
