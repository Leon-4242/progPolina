#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include <cstddef> 
#include <utility>

template <typename T> 
class my_vector
{
public:
  my_vector ()
    : data (nullptr),
      curr_size (0),
      curr_capacity (0)
  {
  }
  ~my_vector ()
  {
    if(data)
    {
      delete[] data;
    }
  }
  my_vector (const my_vector &val) = delete;
  my_vector<T> &operator= (const my_vector &val) = delete;

  my_vector (my_vector<T> &&val)
    : data (val.data),
      curr_size (val.curr_size),
      curr_capacity (val.curr_capacity)
  {
    val.data = nullptr;
    val.curr_size = 0;
    val.curr_capacity = 0;
  }

  my_vector<T> &operator= (my_vector<T> &&val)
  {
    if (this != &val)
      {
        delete[] data;

        data = val.data;
        curr_size = val.curr_size;
        curr_capacity = val.curr_capacity;

        val.data = nullptr;
        val.curr_size = 0;
        val.curr_capacity = 0;
      }
    return *this;
  }

  std::size_t size () const
  {
    return curr_size;
  }

  bool empty () const
  {
    return curr_size == 0;
  }

  const T &operator[] (std::size_t it) const
  {
    return data[it];
  }

  T &operator[] (std::size_t it)
  {
    return data[it];
  }

  void push_back (T &&val)
  {
    if (curr_size == curr_capacity)
      {
        std::size_t new_capacity = curr_capacity + 1;
        T *new_data = new T[new_capacity]; 

        for (std::size_t i = 0; i < curr_size; ++i) 
          {
            new_data[i] = std::move (data[i]); 
          }

        delete[] data; 
        data = new_data; 
        curr_capacity = new_capacity;
      }

    data[curr_size] = std::move (val);
    ++curr_size;
  }

  void insert_at (my_vector<T> &&rhs, std::size_t pos)
  {
    if (this == &rhs || rhs.empty ()) 
      {
        return;
      }
    if (pos > curr_size) 
      {
        pos = curr_size;
      }

    std::size_t new_size = curr_size + rhs.curr_size; 
    if (new_size > curr_capacity) 
      {
        T *new_data = new T[new_size]; 
        for (std::size_t i = 0; i < curr_size; ++i) 
          {
            new_data[i] = std::move (data[i]);
          }
        delete[] data; 
        data = new_data; 
        curr_capacity = new_size; 
      }

    for (std::size_t i = curr_size; i > pos; --i)
      {
        data[i - 1 + rhs.curr_size] = std::move (data[i - 1]);
      }

    for (std::size_t i = 0; i < rhs.curr_size; ++i)
      {
        data[pos + i] = std::move (rhs.data[i]);
      }

    delete[] rhs.data;
    rhs.data = nullptr;
    rhs.curr_size = 0;
    rhs.curr_capacity = 0;
    
    curr_size = new_size;

  }

  void insert_front (my_vector<T> &&rhs)
  {
    insert_at (std::move (rhs), 0);
  }

  void insert_back (my_vector<T> &&rhs)
  {
    insert_at (std::move (rhs), curr_size);
  }

  void erase (std::size_t start, std::size_t end)
  {
    if (start >= end || start >= curr_size)
      {
        return;
      }
    if (end > curr_size)
      {
        end = curr_size;
      }

    std::size_t number_to_erase = end - start; 

    for (std::size_t i = end; i < curr_size; ++i)
      {
        data[i - number_to_erase] = std::move (data[i]);
      }

    curr_size -= number_to_erase;

    T *new_data = new T[curr_size];

    for (std::size_t i = 0; i < curr_size; ++i)
    {
      new_data[i] = std::move (data[i]);
    }

    delete[] data;

    data = new_data;
    curr_capacity = curr_size;
  } 

  std::size_t find (const T &val) const
  {
    for (std::size_t i = 0; i < curr_size; ++i)
      {
        if (data[i] == val) 
          {
            return i; 
          }
      }
    return curr_size; // что-то другое 
  }

  std::size_t rfind (const T &val) const
  {
    for (std::size_t i = curr_size; i > 0; --i)
      {
        if (data[i - 1] == val) 
          {
            return i - 1;
          }
      }
    return curr_size; // что-то другое
  }

  my_vector<T> cut_subvector (std::size_t start, std::size_t end)
  {
    my_vector<T> result;

    if (start >= end || start >= curr_size)
    {
        return result;
    }

    if (end > curr_size)
    {
        end = curr_size;
    }

    for (std::size_t i = start; i < end; ++i)
    {
        result.push_back (std::move (data[i]));
    }

    erase (start, end);

    return result;
  }

private:
  T *data; 
  std::size_t curr_size;
  std::size_t curr_capacity;
};

#endif // MY_VECTOR_H
