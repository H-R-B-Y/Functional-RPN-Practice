/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbreeze <hbreeze@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 13:26:12 by hbreeze           #+#    #+#             */
/*   Updated: 2026/01/10 20:34:44 by hbreeze          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <stack>
#include <Result.hpp>
#include <iostream>
#include <sstream>

/*
You must create a program with these constraints:
• The program name is RPN.
• Your program must take an inverted Polish mathematical expression as an argu-
ment.
• The numbers used in this operation and passed as arguments will always be less
than 10. The calculation itself but also the result do not take into account this rule.
• Your program must process this expression and output the correct result on the
standard output.
• If an error occurs during the execution of the program an error message should be
displayed on the standard error.
• Your program must be able to handle operations with these tokens: "+ - / *".
You must use at least one container in your code to validate this
exercise.
11
C++ - Module 09 STL
You don’t need to handle brackets or decimal numbers.
Here is an example of standard usage:
$> ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
42
$> ./RPN "7 7 * 7 -"
42
$> ./RPN "1 2 * 2 / 2 * 2 4 - +"
0
$> ./RPN "(1 + 1)"
Error
$>
W
*/


template <typename T>
Result<T>	parse_number(const std::string &number)
{
	std::stringstream	stream(number);
	std::stringstream	errstream("Failed to convert number: ");
	T					value;

	if (!(stream >> value))
	{
		errstream << number;
		return (Result<T>(-1, errstream.str(), _RERROR));
	}
	return (Result<T>(value, _ROK));
}

bool		is_symbol(const std::string &str)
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
Result<T>	apply_operation(const char op, T a, T b)
{
	switch (op)
	{
		case '+': return Result<T>(a + b, _ROK);
		case '-': return Result<T>(a - b, _ROK);
		case '*': return Result<T>(a * b, _ROK);
		case '/':
			if (b == 0)
				return Result<T>(-1, "Division by zero", _RERROR);
			return Result<T>(a / b, _ROK);
		default:
			return Result<T>(-1, "Invalid operation", _RERROR);
	}
}

template <typename T>
Result<bool>	process_token(std::stack<T> &stack, const std::string &token)
{
	if (is_symbol(token))
	{
		T			values[2];
		

		if (stack.empty() || stack.size() < 2)
			return Result<bool>(-1, "Not enough parameters to perform operation", _RERROR);
		values[0] = stack.top(); stack.pop(); // todo: move this to a monad
		values[1] = stack.top(); stack.pop(); // todo: move this to a monad
		Result<T>	res = apply_operation(token[0], values[1], values[0]);
		if (res == ERROR)
			return Result<bool>(res);
		stack.push(res.value);
		return Result<bool>(true, _ROK);
	}
	else
	{
		Result<T> num = parse_number<T>(token);
		if (num == ERROR)
			return Result<bool>(num);
		stack.push(num.value);
		return Result<bool>(true, _ROK);
	}
}

template <typename T>
Result< T >	calculate(const std::string &input)
{
	std::stack<T>			numbers;
	std::istringstream		iss(input);
	std::string				token;

	if (input.empty())
		return Result<T>(-1, "Empty input string", _RERROR);
	while (iss >> token)
	{
		Result<bool> result = process_token(numbers, token);
		if (result == ERROR)
			return Result<T>(result);
	}
	if (numbers.size() != 1)
		return (Result<T>(-1, "Stack contians more than one number", _RERROR));
	return Result<T>(numbers.top(), _ROK);
}
