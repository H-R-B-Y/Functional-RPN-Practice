#pragma once

/*
This is pure magic to me and I am in love with it
*/

template <typename T>
class SmartPointer
{
public:
	int	*refcount;
	T	*val;

	SmartPointer(void) : val(nullptr)
	{
		refcount = new int(1);
	}

	SmartPointer(T *val) : val(val)
	{
		refcount = new int(1);
	};

	SmartPointer(const SmartPointer &ref) : refcount(ref.refcount), val(ref.val)
	{
		++(*refcount)
	};

	SmartPointer<T> &operator=(const SmartPointer<T> &ref)
	{
		if (this == &ref) return *this;

		if (--(*refcount) == 0)
		{
			delete refcount;
			delete val;
		}
		this->refcount = ref.refcount;
		this->val = ref.val;
		++(*refcount);
		return (*this);
	};

	~SmartPointer()
	{
		if (--(*refcount) == 0)
		{
			delete refcount;
			delete val;
		}
	};

	T	&operator*(void)
	{
		return *val;
	};

	T	*operator->(void)
	{
		return val;
	}

};
