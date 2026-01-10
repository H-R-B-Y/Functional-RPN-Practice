# include <iostream>
# include <iomanip>
# include "CallableBase.hpp"
# include "Result.hpp"
# include "RPN.hpp"

void	usage(void)
{
	std::cout <<	"Usage: "
					"\t./RPN \"{whitespace seperated array of numbers and operators}\""
			<< std::endl;
}

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Invalid params" << std::endl;
		usage();
		return (1);
	}
	std::string	input;
	input = argv[1];
	Result<int> res = calculate<int>(input);
	if (res == ERROR)
	{
		if (res.has_str)
			std::cerr << "Error: " << res.error_str << std::endl;
		else
			std::cerr << "Error: " << "No information provided" << std::endl;
		return res.error_code;
	}
	std::cout << "Result: " << res.value << std::endl;
	return (0);
}


// template <typename T>
// T	add_five(T x)
// 	{ return x + 5
// 	;
// 	}

// template <typename T>
// T	mult_five(T x)
// 	{ return x * 5
// 	;
// 	}

// template <typename T, typename U>
// struct r_mult : CallableBase<r_mult<T, U>, T, T>
// 	{ U	val
// 	; r_mult(U val) : val(val) {}
// 	; Result<T>	apply(const T x) const
// 		{ return (Result<T>(x * this->val, _ROK))
// 		;
// 		}
// 	}
// 	;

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

// typedef float res_type;

// template <typename T>
// r_div<res_type, T> division(T val)
// {
// 	return r_div<res_type, T>(val);
// }


// int main(void)
// 	{ Result<res_type>	res(0.5, _ROK)
// 	; res = res.bind(add_five<res_type>)
// 			.bind(mult_five<res_type>)
// 			.bind(r_mult<res_type, float>(0.5f))
// 			.bind(division(0.1))
// 	; if (res == Result<res_type>::OK)
// 		std::cout << std::fixed << std::setprecision(2) << "Result: " << res.value << std::endl
// 	; else
// 		{ if (res.has_str)
// 			std::cout << "Failed: " << res.error_str << std::endl
// 		; else
// 			std::cout << "Failed with error code: " << res.error_code << std::endl
// 		; return (res.error_code)
// 		;
// 		}
// 	; return (0)
// 	;
// 	}

// struct a;
// struct b;

// struct a
// {
// 	int v;
// 	a(void) : v(0) {};
// 	a(int v) : v(v) {};
// 	a(const b &br);
// };

// struct b
// {
// 	int v;
// 	b(void) : v(1) {};
// 	b(int v) : v(v + 1) {};
// 	b(const a &ar) : v (ar.v + 1) {};
// };

// a::a(const b &br) : v(br.v - 1) {};

// int main ()
// {
// 	a test = b(1);

// 	std::cout << test.v << std::endl;
// }

