#ifndef UNIQUE_POINTER_H
#define UNIQUE_POINTER_H

#include <cstddef>

template <typename T>
class unique_pointer
{
	T * data;

	public:
	unique_pointer (T * ptr): 
    data (ptr)
	{
	}

	~unique_pointer ()
	{
		if (data)
		{
			delete data;
		}
	}

	unique_pointer (const unique_pointer<T> & other) = delete;
    unique_pointer<T> & operator=  (const unique_pointer<T> & other) = delete;

	unique_pointer (unique_pointer && other):
		data(other.data)
	{
		other.data = nullptr;
	}

	T & operator* ()
	{
		return *data;
	}

	const T & operator* () const
	{
		return *data;
	}

	T * operator-> ()
	{
		return data;
	}

	const T * operator-> () const
	{
		return data;
	}
};

#endif //UNIQUE_POINTER_H
