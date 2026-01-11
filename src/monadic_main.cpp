
#include <Stack.hpp>
#include <Result.hpp>
#include <CallableBase.hpp>
#include <cctype>
#include <iostream>
#include <sstream>

# define USAGE	std::cerr << "Usage:\n\t./RPN {whitespace seperated reverse polish notation}"<<std::endl

template <typename T>
struct RPNFrame
{
	size_t					idx;
	size_t					idx_next;
	std::string				str;

	std::string				op;

	Stack<T>				stack;
	T						result;
};

template <typename T>
Result<RPNFrame<T> >	create_frame(
	const	size_t idx,
	const	size_t idx_next,
	const	std::string &str,
	const	std::string &tok,
	const	Stack<T> &stack,
	const	T &result
)
{
	RPNFrame<T>	res;

	res.idx = idx;
	res.idx_next = idx_next;
	res.str = str;
	res.op = tok;
	res.stack = stack;
	res.result = result;
	return Result<RPNFrame<T> >::ok(res);
}

template <typename T>
Result<RPNFrame<T> >	move_iter_next(const RPNFrame<T> &frame)
{
	// we are going to have to do this imperitive because I dont want to blow up the stack
	size_t idx = frame.idx_next;
	while (idx < frame.str.length() && !isspace(frame.str[idx]))
		idx++;
	while (idx < frame.str.length() && isspace(frame.str[idx]))
		idx++;
	return create_frame(frame.idx, idx, frame.str, frame.op, frame.stack, frame.result);
}

template <typename T>
Result<RPNFrame<T> >	collect_substring(const RPNFrame<T> &frame)
{
	std::string	s = frame.str.substr(frame.idx, frame.idx_next - frame.idx);
	return create_frame(frame.idx, frame.idx_next, frame.str, s, frame.stack, frame.result);
}

template <typename T>
Result<RPNFrame<T> >	catchup_iter(const RPNFrame<T> &frame)
{
	return create_frame(frame.idx_next, frame.idx_next, frame.str, frame.op, frame.stack, frame.result);
}

template <typename T>
Result<RPNFrame<T> >	next_token(const RPNFrame<T> &frame)
{
	// we want to avoid mutation in a given function, I am assuming that iterators can be copied
	// so we want to break this down into smaller boiler plate functions to construct a new
	// struct frame and then return it with the new values
	return Result<RPNFrame<T> >::ok(frame)
		.bind(move_iter_next<T>)
		.bind(collect_substring<T>)
		.bind(catchup_iter<T>);
}

template <typename T>
Result<RPNFrame<T> >	clear_token(const RPNFrame<T> &frame)
{
	return create_frame(frame.idx, frame.idx_next, frame.str, std::string(), frame.stack, frame.result);
}

template <typename T>
struct	RPNOperatorProto
{
	RPNFrame<T>	frame;
	T			a;
	T			b;
};

template <typename T>
Result<RPNOperatorProto<T> >	pop_a(const RPNFrame<T> &frame)
{
	Result<typename Stack<T>::StackResultPair>	res = frame.stack.pop();
	if (res == ERROR)
		return Result<RPNOperatorProto<T> >(res);
	RPNOperatorProto<T>	a;
	a.frame = frame;
	a.frame.stack = res.value.stack;
	a.a = res.value.val;
	return Result<RPNOperatorProto<T> >::ok(a);
}

template <typename T>
Result<RPNOperatorProto<T> >	pop_a(const RPNOperatorProto<T> &frame)
{
	Result<typename Stack<T>::StackResultPair> res = frame.frame.stack.pop();
	if (res == ERROR)
		return Result<RPNOperatorProto<T> >(res);
	RPNOperatorProto<T> a;
	a.a = res.value.val;
	a.b = frame.b;
	a.frame = frame.frame;
	a.frame.stack = res.value.stack;
	return Result<RPNOperatorProto<T> >::ok(a);
}

template <typename T>
Result<RPNOperatorProto<T> >	pop_b(const RPNFrame<T> &frame)
{
	Result<typename Stack<T>::StackResultPair>	res = frame.stack.pop();
	if (res == ERROR)
		return Result<RPNOperatorProto<T> >(res);
	RPNOperatorProto<T>	a;
	a.frame = frame;
	a.frame.stack = res.value.stack;
	a.b = res.value.val;
	return Result<RPNOperatorProto<T> >::ok(a);
}

template <typename T>
Result<RPNOperatorProto<T> >	pop_b(const RPNOperatorProto<T> &frame)
{
	Result<typename Stack<T>::StackResultPair> res = frame.frame.stack.pop();
	if (res == ERROR)
		return Result<RPNOperatorProto<T> >(res);
	RPNOperatorProto<T> a;
	a.b = res.value.val;
	a.a = frame.a;
	a.frame = frame.frame;
	a.frame.stack = res.value.stack;
	return Result<RPNOperatorProto<T> >::ok(a);
}

Result<bool>	is_symbol(const std::string &str)
{
	if (str.length() != 1)
		return Result<bool>::ok(false);
	switch (str[0])
	{
		case	'-':
		case	'*':
		case	'/':
		case	'+':
			return Result<bool>::ok(true);
		default	:
			return Result<bool>::ok(false);
	}
}

Result<std::string>	trimstr(const std::string &str)
{
	std::string				s(str);
	std::string::iterator	i;
	//going to do a bit of imperative here
	for (i = s.begin(); i < s.end(); i++)
		if (isspace(*i))
			break;
	return Result<std::string>::ok(std::string(s.begin(), i));
}

template <typename T>
Result<RPNFrame<T> >	apply_operation(const RPNOperatorProto<T> &frame)
{
	RPNFrame<T>		res;

	res = frame.frame;
	switch (res.op[0])
	{
		case	'-':
			res.result = frame.a - frame.b; break;
		case	'*':
			res.result = frame.a * frame.b; break;
		case	'/':
			if (frame.b == 0)
				return Result<RPNFrame<T> >::fail(-1, "Division by zero");
			res.result = frame.a / frame.b; break;
		case	'+':
			res.result = frame.a + frame.b; break;
		default:
			return Result<RPNFrame<T> >::fail(-1, "Operator not recongnised");
	}
	return Result<RPNFrame<T> >::ok(res);
}

template <typename T>
Result<RPNFrame<T> >	push_result(const RPNFrame<T> &frame)
{
	RPNFrame<T>		res;

	res = frame;
	Result<Stack<T> > r = res.stack.push(res.result);
	if (r == ERROR)
		return r;
	res.stack = r.value;
	return Result<RPNFrame<T> >::ok(res);
}

// template <typename T, typename U>
// struct r_div : CallableBase<r_div<T, U>, T, T>
// 	{ U val
// 	; r_div(U val) : val(val) {}
// 	; Result<T>	apply(const T x) const
// 		{ if (this->val == 0)
// 			return Result<T>(-1, "Division by zero", _RERROR)
// 		; return Result<T>(x / this->val, _ROK)
// 		;
// 		}
// 	}
// 	;

template <typename T>
struct PushValue : CallableBase<PushValue<T> , RPNFrame<T>, RPNFrame<T> >
{
	T	value;
	PushValue(T value) : value(value) {};
	Result<RPNFrame<T> > apply(const RPNFrame<T> &frame) const
	{
		RPNFrame<T>		res;
		res = frame;
		Result<Stack<T> > r = res.stack.push(value);
		if (r == ERROR)
			return Result<RPNFrame<T> >(r);
		res.stack = r.value;
		return Result<RPNFrame<T> >::ok(res);
	}
};

template <typename T>
Result<RPNFrame<T> >	apply_token(const RPNFrame<T> &frame)
{
	Result<bool>	is_op = trimstr(frame.op).bind(is_symbol);
	if (is_op == ERROR)
		return Result<RPNFrame<T> >(is_op);
	if (is_op.value == true)
	{
		return pop_b(frame)
			.bind(pop_a<T>)
			.bind(apply_operation<T>)
			.bind(push_result<T>);
	}
	else
	{
		std::istringstream	_iss(frame.op);
		T					val;
		if (!(_iss >> val))
			return (Result<RPNFrame<T> >::fail(-1, "Failed to parse values"));
		return Result<RPNFrame<T> >::ok(frame).bind(PushValue<T>(val));
	}
}

template <typename T>
Result<RPNFrame<T> >	validate_one(const RPNFrame<T> &frame)
{
	if (frame.stack.size() != 1)
		return (Result<RPNFrame<T> >::fail(-1, "Stack contains more than one value"));
	return (Result<RPNFrame<T> >::ok(frame));
}

template <typename T>
Result<Stack<T> >	get_stack(const RPNFrame<T> &frame)
{
	return Result<Stack<T> >::ok(frame.stack);
}

template <typename T>
Result<typename Stack<T>::StackResultPair> pop_from_stack(Stack<T> stack)
{
	return stack.pop();
}

template <typename T>
Result<T>	get_value_from_pair(const typename Stack<T>::StackResultPair &pair)
{
	return Result<T>::ok(pair.val);
}

template <typename T>
Result<T>	calculate(const RPNFrame<T> &frame)
{
	if (frame.idx >= frame.str.length())
	{
		return (Result<RPNFrame<T> >::ok(frame)
			.bind(validate_one<T>)
			.bind(get_stack<T>)
			.bind(pop_from_stack<T>)
			.bind(get_value_from_pair<T>));
	}
	return Result<RPNFrame<T> >::ok(frame)
		.bind(next_token<T>)
		.bind(apply_token<T>)
		.bind(clear_token<T>)
		.bind(calculate<T>);
}

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		USAGE;
		return (1);
	}
	std::string s;
	s = argv[1];
	RPNFrame<float>	f;
	f.idx = 0;
	f.idx_next = 0;
	f.stack = Stack<float>();
	f.str = s;
	Result<float>	r = calculate<float>(f);
	if (r == ERROR)
	{
		if (r.has_str)
			std::cerr << "Error: " << r.error_str << std::endl;
		else
			std::cerr << "Error with code: " << r.error_code << std::endl;
	}
	else
	{
		std::cout << "res :D : " << r.value;
	}
	return (0);
}
