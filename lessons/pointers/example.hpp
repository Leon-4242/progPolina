class A
{
    ~A()
    {
        clear();
    }

    A (const A& other)
    {
        copy(other);
    }

    A& operator= (const A &other)
    {
        if (this != &other)
        {
            clear();
            copy(other);
        }
        return *this;
    }

    void push_back(T && val)
    {
        if (capacity < size+1)
        {
            capacity *= 2;
            T * new_data = new T[capacity];
            for (std::size_t i{}; i < size; ++i)
            {
                new_data[i] = std::move(data[i]);
            }
            ++size;
        }
        new_data[size] = std::move(val);
    }
};

[start, end)
[1, 2)
[1, 2, 3]

[2]

[1, 3]


