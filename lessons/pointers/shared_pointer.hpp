#ifndef SHARED_POINTER_H
#define SHARED_POINTER_H

#include <cstddef>
// T * a;
// a = new T (1);

// T * a;
// a = new T;
// *a = 1;
template <typename T>
class shared_pointer
{
public:
  shared_pointer (T *ptr):
    data (ptr),
    count (ptr ? new std::size_t (1): nullptr)
  {
  }

/*
  shared_pointer (T *ptr):
    data (ptr),
    count (ptr ? new std::size_t : nullptr)
  {
    if (ptr)
    {
      *count = 1;
    }
  }
*/
  shared_pointer (const shared_pointer &other):
  	data (other.data),
    count (other.count)
  {
    if (count)
      {
        ++(*count);
      }
  }

  shared_pointer (shared_pointer &&other):
    data (other.data),
    count (other.count)
  {
    other.data = nullptr;
    other.count = nullptr;
  }

  ~shared_pointer ()
  {
    if (count && --(*count) == 0)
      {
        delete data;
        delete count;
      }
  }

  shared_pointer<T> &operator= (const shared_pointer &other)
  {
    if (this != &other)
      {
        if (count && --(*count) == 0)
          {
            delete data;
            delete count;
          }
        data = other.data;
        count = other.count;
        if (count)
          {
            ++(*count);
          }
      }
    return *this;
  }

  shared_pointer<T> &operator= (shared_pointer &&other)
  {
    if (this != &other)
      {
        if (count && --(*count) == 0)
          {
            delete data;
            delete count;
          }
        data = other.data;
        count = other.count;
        other.data = nullptr;
        other.count = nullptr;
      }
    return *this;
  }

  T &operator* ()
  {
    return *data;
  }

  const T &operator* () const
  {
    return *data;
  }

  T *operator-> ()
  {
    return data;
  }

  const T *operator-> () const
  {
    return data;
  }

private:
  T *data;
  std::size_t *count;
};

#endif // SHARED_POINTER_H
