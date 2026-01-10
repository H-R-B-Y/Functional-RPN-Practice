#include <Stack.hpp>
#include <Result.hpp>
#include <sstream>
#include <iostream>
#include <iomanip>

bool	is_symbol(const std::string &str)
{
	if (str.length() != 1)
		return false;
	switch (str[0])
	{
		case	'-':
		case	'*':
		case	'/':
		case	'+':
			return true;
		default	:
			return false;
	}
}

template <typename T>
Result<T>	apply_operation(const std::string &op, const T &a, const T &b)
{
	switch (op[0])
	{
		case '+': return Result<T>::ok(a + b);
		case '-': return Result<T>::ok(a - b);
		case '*': return Result<T>::ok(a * b);
		case '/':
			if (b == 0)
				return Result<T>::fail(-1, "Division by zero");
			return Result<T>::ok(a / b);
		default:
			return Result<T>::fail(-1, "Invalid operation");
	}
}

template <typename T>
Result<T>	parse_value(const std::string &ref)
{
	T					val;
	std::stringstream	_ss(ref);

	if (!(_ss >> val))
		return Result<T>::fail(-1, "Failed to parse value");
	return Result<T>::ok(val);
}

template <typename T>
Result<Stack<T> >	process_token(const Stack<T> &_stack, const std::string &_iss, const int idx)
{
	std::istringstream	iss(_iss);
	std::string			token;
	Stack<T>	stack = _stack;

	if (!(iss >> token))
			return Result<Stack<T> >::ok(stack);
	for (int i = 0; i < idx; i++)
	{
		if (!(iss >> token))
			return Result<Stack<T> >::ok(stack);
	}
	if (is_symbol(token))
	{
		Result<typename Stack<T>::StackResultPair>	pair1 = stack.pop();
		if (pair1 == ERROR)
			return Result<Stack<T> >(pair1);
		stack = pair1.value.stack;
		Result<typename Stack<T>::StackResultPair>	pair2 = stack.pop();
		if (pair2 == ERROR)
			return Result<Stack<T> >(pair2);
		stack = pair2.value.stack;
		Result<T>	res = apply_operation(token, pair2.value.val, pair1.value.val);
		if (res == ERROR)
			return Result<Stack<T> >(res);
		Result<Stack<T> > next_stack = stack.push(res.value);
		if (next_stack == ERROR)
			return Result<Stack<T> >(next_stack);
		return process_token<T>(next_stack.value, _iss, idx + 1);
	}
	else
	{
		Result<T>	parsed_value = parse_value<T>(token);
		if (parsed_value == ERROR)
			return Result<Stack<T> >(parsed_value);
		Result<Stack<T> > next_stack = stack.push(parsed_value.value);
		if (next_stack == ERROR)
			return Result<Stack<T> >(next_stack);
		return process_token<T>(next_stack.value, _iss, idx + 1);
	}
}

template <typename T>
Result<Stack<T> >	process_tokens(
	const Stack<T> &stack,
	const std::string &iss,
	const int idx)
{
	Result<Stack<T> >	p = process_token<T>(stack, iss, idx);
	if (p == ERROR)
	{
		if (p.error_code == 0)
			return Result<Stack<T> >::ok(Stack<T>(stack));
		else
			return Result<Stack<T> >(p);
	}
	else
		return p;
}

template <typename T>
Result<T>	calculate(const std::string &eq)
{
	Stack<T>			stack;
	
	if (eq.empty())
		return Result<T>::fail(-1, "Empty input string");
	// Somehow need to fold here so:
	Result<Stack<T> >	res = process_tokens<T>(stack, eq, 0);
	if (res == ERROR)
		return Result<T>(res);
	if (res.value.size() != 1)
		return Result<T>::fail(-1, "Too many items left in the stack afer calculation");
	Result<typename Stack<T>::StackResultPair>	pop_check = res.value.pop();
	if (pop_check == ERROR)
		return Result<T>(pop_check);
	return Result<T>::ok(pop_check.value.val);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr <<	"Invalid usage\n"
						"Usage:"
						"\t" << argv[0] << " {whitespace seperated reverse polish notation equation}" << std::endl;
		return (1);
	}
	std::string	str;
	str = argv[1];
	Result<int>	res = calculate<int>(str);
	if (res == ERROR)
	{
		std::cerr << "Error: " << (res.has_str ? res.error_str : "Undefined")
				  << "\nWith error code: " << res.error_code << std::endl;
		return res.error_code;
	}
	std::cout << "Result lol: " << res.value << std::endl;
	return (0);
}
