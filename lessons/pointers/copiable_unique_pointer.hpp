#ifndef COPIABLE_UNIQUE_POINTER_H
#define COPIABLE_UNIQUE_POINTER_H

#include <cstddef>

template <typename T>
class copiable_unique_pointer
{
	T * data;

	public:
	copiable_unique_pointer (T * ptr): 
    data (ptr)
	{
	}

	~copiable_unique_pointer ()
	{
		delete data;
	}

	copiable_unique_pointer (const copiable_unique_pointer<T> & other)
	{
		if (other.data != nullptr)
		{
			data = new T (*other.data);
		}
		else
		{
			data = nullptr;
		}

		//data = other.data ? new T (*other.data) : nullptr;
	}
/*copiable_unique_pointer (const copiable_unique_pointer<T> & other)
	: data ((other.data != nullptr) ? new T (*other.data) : nullptr)
{
}*/

	copiable_unique_pointer<T> & operator= (const copiable_unique_pointer<T> & other)
	{
		if (this != &other)
		{
			if (data)
			{
				delete data;
			}
			
			if (other.data != nullptr)
			{
				data = new T (*other.data);
			}
			else
			{
				data = nullptr;
			}
		}
		return *this;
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

#endif //COPIABLE_UNIQUE_POINTER_H
