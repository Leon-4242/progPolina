#ifndef UNIQUE_POINTER_H
#define UNIQUE_POINTER_H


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

	unique_pointer (const unique_pointer & other) = delete;
    unique_pointer<T> & operator=  (const unique_pointer & other) = delete;

	unique_pointer (unique_pointer && other):
		data(other.data)
	{
		other.data = nullptr;
	}

	unique_pointer<T> &operator= (unique_pointer &&other)
  	{
    	if (this != &other)
     	 {
			 if (data)
          	{
            	delete data;
          	}
        	data = other.data;
        	other.data = nullptr;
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

#endif //UNIQUE_POINTER_H
