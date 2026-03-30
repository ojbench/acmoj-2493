#ifndef SIMPLE_STRING_SIMPLESTRING_HPP
#define SIMPLE_STRING_SIMPLESTRING_HPP

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <stdexcept> // you can use std::out_of_range
// other headers are not allowed

class MyString {
private:
  /**
   * @brief To implement Small String Optimization (SSO), two storage methods
   * are needed.
   *
   * This code demonstrates a possible approach:
   * - A union is used to switch between a small buffer and a heap pointer.
   * - `heap_ptr` is used for larger strings that exceed the buffer capacity.
   * - `small_buffer` is an inline buffer for small strings, enhancing
   * performance by avoiding heap allocation.
   */
  union {
    char *heap_ptr;        // Pointer to heap-allocated memory
    char small_buffer[16]; // Buffer for small string optimization (SSO)
  };
  size_t capacity_;
  size_t size_;
  // TODO: Add other data members here (for length, capacity, etc)
public:
  MyString() {
    // TODO: Implement the default constructor
    small_buffer[0] = '\0';
    capacity_ = 15;
    size_ = 0;
  }

  /**
   * @brief Constructor from a C-string.
   * @param s Null-terminated character array.
   * @todo Initialize `MyString` with the contents of `s`. Implement SSO if
   * length is below 16.
   */
  MyString(const char *s) {
    // TODO
    size_ = strlen(s);
    if (size_ < 16) {
      capacity_ = 15;
      std::memcpy(small_buffer, s, size_);
      small_buffer[size_] = '\0';
    } else {
      capacity_ = size_ * 2;
      heap_ptr = new char [capacity_ + 1];
      std::memcpy(heap_ptr, s, size_);
      heap_ptr[size_] = '\0';
    }
  }

  MyString(const MyString &other):size_(other.size_), capacity_(other.capacity_) {
    // TODO: Implement the copy constructor
    if (capacity_ < 16) {
      capacity_ = 15;
      std::memcpy(small_buffer, other.small_buffer, size_);
      small_buffer[size_] = '\0';
    } else {
      heap_ptr = new char [capacity_ + 1];
      std::memcpy(heap_ptr, other.heap_ptr, size_);
      heap_ptr[size_] = '\0';
    }
  }

  MyString(MyString &&other) noexcept :size_(other.size_), capacity_(other.capacity_){
    // TODO: Implement the move constructor
    other.size_ = 0;
    other.capacity_ = 15;
    if(capacity_ < 16) {
      capacity_ = 15;
      std::memcpy(small_buffer, other.small_buffer, size_);
      small_buffer[size_] = '\0';
      other.small_buffer[0] = '\0';
    } else {
      heap_ptr = other.heap_ptr;
      other.heap_ptr = nullptr;
    }
  }

  MyString &operator=(MyString &&other) noexcept {
    // TODO: Implement the move assignment operator
    if(&other == this) {
      return *this;
    }
    if(capacity_ >= 16) {
      delete [] heap_ptr;
    }
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.size_ = 0;
    other.capacity_ = 15;
    if(capacity_ < 16) {
      capacity_ = 15;
      std::memcpy(small_buffer, other.small_buffer, size_);
      small_buffer[size_] = '\0';
      other.small_buffer[0] = '\0';
    } else {
      heap_ptr = other.heap_ptr;
      other.heap_ptr = nullptr;
    }
    return *this;
  }

  MyString &operator=(const MyString &other) {
    // TODO: Implement the copy assignment operator
    if(this == &other) {
      return *this;
    }
    if(capacity_ >= 16) {
      delete [] heap_ptr;
    }
    size_ = other.size_;
    capacity_ = other.capacity_;
    if(capacity_ < 16) {
      capacity_ = 15;
      std::memmove(small_buffer, other.small_buffer, size_);
      small_buffer[size_] = '\0';
    } else {
      heap_ptr = new char [capacity_ + 1];
      std::memmove(heap_ptr, other.heap_ptr, size_);
      heap_ptr[size_] = '\0';
    }
    return *this;
  }

  ~MyString() {
    // TODO
    if(capacity_ >= 16) {
      delete [] heap_ptr;
    }
  }

  const char *c_str() const {
    // TODO: Returns a C-string equivalent of the `MyString`.
    if(capacity_ < 16) {
      return small_buffer;
    } else {
      return heap_ptr;
    }
  }

  size_t size() const {
    // TODO: Returns the number of characters in the string.
    return size_;
  }

  size_t capacity() const {
    // TODO: Returns the storage capacity of the string.
    // ATTENTION: Capacity excluding null terminator.
    return capacity_;
  }

  void reserve(size_t new_capacity) {
    // TODO: Reserve storage for the string.
    // ATTENTION: Capacity excluding null terminator.
    if(new_capacity <= capacity_) {
      return ;
    }
    char *new_heap_prt = new char [new_capacity + 1];
    if(capacity_ < 16) {
      std::memcpy(new_heap_prt, small_buffer, size_);
    } else {
      std::memcpy(new_heap_prt, heap_ptr, size_);
    }
    new_heap_prt[size_] = '\0';
    if(capacity_ >= 16) {
      delete [] heap_ptr;
    }
    capacity_ = new_capacity;
    heap_ptr = new_heap_prt;
  }

  void resize(size_t new_size) {
    // TODO: Resize the storage for the string.
    // after this operation, the value of size() should be new_size
    if(new_size < size_) {
      if(capacity_ < 16) {
        small_buffer[new_size] = '\0';
      } else {
        if(new_size * 4 < capacity_) {
          char *new_heap_str = new char [2 * new_size + 1];
          std::memcpy(new_heap_str, heap_ptr, new_size);
          new_heap_str[new_size] = '\0';
          delete [] heap_ptr;
          heap_ptr = new_heap_str;
          capacity_ = 2 * new_size;
        }
        heap_ptr[new_size] = '\0';
      }
    } else {
      if(new_size >= capacity_) {
        char *new_heap_str = new char [2 * new_size + 1];
        if(capacity_ < 16) {
          std::memcpy(new_heap_str, small_buffer, size_);
        } else {
          std::memcpy(new_heap_str, heap_ptr, size_);
          delete [] heap_ptr;
        }
        for(size_t i = size_; i < new_size; i++) {
          new_heap_str[i] = '\0';
        }
        heap_ptr = new_heap_str;
        capacity_ = 2 * new_size;
      } else {
        if(capacity_ < 16) {
          for(size_t i = size_; i < new_size; i++) {
            small_buffer[i] = '\0';
          }
        } else {
          for(size_t i = size_; i < new_size; i++) {
            heap_ptr[i] = '\0';
          }
        }
      }
    }
    size_ = new_size;
  }

  /**
   * @brief Accesses a character by index.
   * @param index The position of the character.
   * @return Reference to the character at `index`.
   * @throw std::out_of_range if `index` is out of bounds.
   */
  char &operator[](size_t index) {
    // TODO
    if(index >= size_ + 1) {
      throw std::out_of_range("[] : err");
    }
    if(capacity_ < 16) {
      return small_buffer[index];
    } else {
      return heap_ptr[index];
    }
  }

  /**
   * @brief Concatenates two `MyString` instances.
   * @param rhs The `MyString` to concatenate.
   * @return A new `MyString` containing the concatenated result.
   */
  MyString operator+(const MyString &rhs) const {
    // TODO
    MyString new_string ;
    if(size_ + rhs.size_ < 16) {
      std::memmove(new_string.small_buffer, capacity_ < 16 ? small_buffer : heap_ptr, size_);
      std::memmove(new_string.small_buffer + size_, rhs.capacity_ < 16 ? rhs.small_buffer : rhs.heap_ptr, rhs.size_);
      new_string.size_ = size_ + rhs.size_;
      new_string.capacity_ = 15;
      new_string.small_buffer[new_string.size_] = '\0';
    } else {
      new_string.size_ = size_ + rhs.size_;
      new_string.capacity_ = new_string.size_ * 2;
      new_string.heap_ptr = new char [new_string.capacity_ + 1];
      if(capacity_ < 16) {
        std::memmove(new_string.heap_ptr, small_buffer, size_);
      } else {
        std::memmove(new_string.heap_ptr, heap_ptr, size_);
      }
      if(rhs.capacity_ < 16) {
        std::memmove(new_string.heap_ptr + size_, rhs.small_buffer, rhs.size_);
      } else {
        std::memmove(new_string.heap_ptr + size_, rhs.heap_ptr, rhs.size_);
      }
      new_string.heap_ptr[new_string.size_] = '\0';
    }
    return new_string;
  }

  /**
   * @brief Appends a C-string to the current `MyString`.
   * @param str Null-terminated character array.
   */
  void append(const char *str) {
    // TODO
    size_t len = strlen(str);
    if(size_ + len < 16) {
      if(capacity_ < 16) {
        std::memmove(small_buffer + size_, str, len);
        size_ += len;
        small_buffer[size_] = '\0';
      } else {
        std::memmove(heap_ptr + size_, str, len);
        size_ += len;
        heap_ptr[size_] = '\0';
      }
    } else {
      if(capacity_ < 16) {
        char *new_heap_ptr = new char [2 * (size_ + len) + 1];
        std::memmove(new_heap_ptr, small_buffer, size_);
        std::memmove(new_heap_ptr + size_, str, len);
        size_ += len;
        capacity_ = 2 * size_;
        new_heap_ptr[size_] = '\0';
        heap_ptr = new_heap_ptr;
      } else {
        if(size_ + len < capacity_) {
          std::memmove(heap_ptr + size_, str, len);
          size_ += len;
          heap_ptr[size_] = '\0';
        } else {
          char *new_heap_ptr = new char [2 * (size_ + len) + 1];
          std::memmove(new_heap_ptr, heap_ptr, size_);
          std::memmove(new_heap_ptr + size_, str, len);
          size_ += len;
          capacity_ = 2 * size_;
          new_heap_ptr[size_] = '\0';
          delete [] heap_ptr;
          heap_ptr = new_heap_ptr;
        }
      }
    }
  }

  /**
   * @brief Accesses a character by index safely.
   * @param pos The position of the character.
   * @throw std::out_of_range if `pos` is out of bounds.
   */
  const char &at(size_t pos) const {
    // TODO
    if(pos >= size_) {
      throw std::out_of_range("at : err");
    }
    if(capacity_ < 16) {
      return small_buffer[pos];
    } else {
      return heap_ptr[pos];
    }
  }

  class const_iterator;

  class iterator {
  private:
    // TODO: add data members, just add whatever you want.
    char *iter;
    friend const_iterator;
  public:
    iterator(char *p):iter(p) {}
    /**
     * @brief Pre-increment iterator.
     * @return Reference to the incremented iterator.
     */
    iterator &operator++() {
      // TODO: Implement pre-increment
      iter ++;
      return *this;
    }

    /**
     * @brief Post-increment iterator.
     * @return Copy of iterator before increment.
     */
    iterator operator++(int) {
      // TODO: Implement post-increment
      iterator post_interator = *this;
      iter++;
      return post_interator;
    }

    /**
     * @brief Pre-decrement iterator.
     * @return Reference to the decremented iterator.
     */
    iterator &operator--() {
      // TODO: Implement pre-decrement (move iterator one step back)
      iter--;
      return *this;
    }

    /**
     * @brief Post-decrement iterator.
     * @return Copy of iterator before decrement.
     */
    iterator operator--(int) {
      // TODO: Implement post-decrement
      iterator post_interator = *this;
      iter--;
      return post_interator;
    }

    char &operator*() const {
      // TODO: Dereference operator. (return character at the iterator position)
      return *iter;
    }

    bool operator==(const iterator &other) const {
      // TODO: Equality comparison operator.
      return iter == other.iter;
    }

    bool operator!=(const iterator &other) const {
      // TODO: Inequality comparison operator.
      return iter != other.iter;
    }

    bool operator==(const const_iterator &other) const {
      // TODO: Equality comparison operator.
      return iter == other.iter;
    }

    bool operator!=(const const_iterator &other) const {
      // TODO: Inequality comparison operator.
      return iter != other.iter;
    }
  };

  class const_iterator {
    // TODO: similar to iterator, but for const access, implement the same
    // methods as in iterator
  private:
    const char *iter;
    friend iterator;
  public:
    const_iterator(const char *p):iter(p) {}
    const_iterator &operator++() {
      // TODO: Implement pre-increment
      iter ++;
      return *this;
    }

    /**
     * @brief Post-increment iterator.
     * @return Copy of iterator before increment.
     */
    const_iterator operator++(int) {
      // TODO: Implement post-increment
      const_iterator post_interator = *this;
      iter++;
      return post_interator;
    }

    /**
     * @brief Pre-decrement iterator.
     * @return Reference to the decremented iterator.
     */
    const_iterator &operator--() {
      // TODO: Implement pre-decrement (move iterator one step back)
      iter--;
      return *this;
    }

    /**
     * @brief Post-decrement iterator.
     * @return Copy of iterator before decrement.
     */
    const_iterator operator--(int) {
      // TODO: Implement post-decrement
      const_iterator post_interator = *this;
      iter--;
      return post_interator;
    }
    const char &operator*() const {
      // TODO: Dereference operator. (return character at the iterator position)
      return *iter;
    }

    bool operator==(const iterator &other) const {
      // TODO: Equality comparison operator.
      return iter == other.iter;
    }

    bool operator!=(const iterator &other) const {
      // TODO: Inequality comparison operator.
      return iter != other.iter;
    }

    bool operator==(const const_iterator &other) const {
      // TODO: Equality comparison operator.
      return iter == other.iter;
    }

    bool operator!=(const const_iterator &other) const {
      // TODO: Inequality comparison operator.
      return iter != other.iter;
    }
  };

public:
  iterator begin() {
    // TODO: Returns an iterator to the beginning.
    if(capacity_ < 16) {
      iterator it(small_buffer);
      return it;
    } else {
      iterator it(heap_ptr);
      return it;
    }
  }

  iterator end() {
    // TODO: Returns an iterator to the end.(one past the last character.)
    if(capacity_ < 16) {
      iterator it(small_buffer + size_);
      return it;
    } else {
      iterator it(heap_ptr + size_);
      return it;
    }
  }

  const_iterator cbegin() const {
    // TODO
    if(capacity_ < 16) {
      const_iterator it(small_buffer);
      return it;
    } else {
      const_iterator it(heap_ptr);
      return it;
    }
  }

  const_iterator cend() const {
    // TODO
    if(capacity_ < 16) {
      const_iterator it(small_buffer + size_);
      return it;
    } else {
      const_iterator it(heap_ptr + size_);
      return it;
    }
  }
};

#endif