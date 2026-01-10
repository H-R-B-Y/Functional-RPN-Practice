#pragma once
# include <stack>
# include <iostream>
# include <Result.hpp>

template <typename T>
class Stack
{
private:
	std::stack<T>	stack;

public:

	struct StackResultPair
	{
		T			val;
		Stack<T>	stack;
	};

	Stack(void) : stack() {};
	Stack(const Stack<T> &other) : stack(other.stack) {};

	Stack	&operator=(const Stack<T> &other)
	{
		if (this == &other)
			return *this;
		this->stack = other.stack;
		return *this;
	}

	// if this is supposed to be used functionally should the return value be const?
	// also this should probably reutrn a Result instead of the raw stack?
	Result<Stack<T> >	push(T val) const
	{
		Stack<T>	output(*this);
		std::cout << "Pushing value: " << val << std::endl;
		output.stack.push(val);
		return (Result<Stack<T> >::ok(output));
	}

	Result<typename Stack<T>::StackResultPair>	pop(void) const
	{
		Stack<T>::StackResultPair	output;

		if (this->stack.empty())
			return Result<typename Stack<T>::StackResultPair>::fail(-1, "Stack is empty");
		output.stack = *this;
		output.val = output.stack.stack.top();
		output.stack.stack.pop();
		std::cout << "Popping value: " << output.val << std::endl;
		return Result<typename Stack<T>::StackResultPair>::ok(output);
	}

	const bool	empty(void) const
	{
		return (this->stack.empty());
	}

	const typename std::stack<T>::size_type	size(void) const
	{
		return (this->stack.size());
	}

};