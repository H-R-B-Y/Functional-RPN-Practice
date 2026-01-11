/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Result.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbreeze <hbreeze@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 12:44:05 by hbreeze           #+#    #+#             */
/*   Updated: 2026/01/11 14:23:48 by hbreeze          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

# define _ROK ResultOkTag()
# define _RERROR ResultErrorTag()

struct ResultOkTag {};
struct ResultErrorTag {};

enum e_result_state
{
	OK,
	ERROR
};

template <typename T>
struct Result
{

	enum e_result_state	state;
	T					value;
	int					error_code;
	bool				has_str;
	std::string			error_str;
	
	Result(T val, ResultOkTag) : value(val), state(OK) {};
	Result(int error_code, ResultErrorTag) : state(ERROR), error_code(error_code), has_str(false) {};
	Result(int error_code, std::string error_str, ResultErrorTag) : state(ERROR), error_code(error_code), error_str(error_str), has_str(true) {};

	template <typename other>
	Result(const Result<other> &ref)
	{
		if (ref == ERROR)
		{
			this->error_code = ref.error_code;
			this->error_str = ref.error_str;
			this->has_str = ref.has_str;
			this->state = ERROR;
		}
		else
		{
			this->error_code = -1;
			this->error_str = "Failed to copy result that was not an error";
			this->has_str = true;
			this->state = ERROR;
		}
	}

	static Result	fail(int error_code){return Result(error_code, ResultErrorTag());}
	static Result	fail(int error_code, const std::string &error_str){return Result(error_code, error_str, ResultErrorTag());}
	static Result	ok(T value){return Result(value, ResultOkTag());}

	template <typename callable>
	Result<typename callable::result_type>	bind(const callable &c) const
	{
		if (this->state == ERROR)
			return (this->has_str
				? fail(this->error_code, this->error_str)
				: fail(this->error_code));
		return c.apply(this->value);
	}

	template <typename result_type>
	Result<result_type>	bind(Result<result_type> (*func)(T)) const
	{
		if (this->state == ERROR)
			return (this->has_str
				? Result<result_type>::fail(this->error_code, this->error_str)
				: Result<result_type>::fail(this->error_code));
		return func(value);
	}

	template <typename result_type>
	Result<result_type>	bind(result_type (*func)(T)) const
	{
		if (this->state == ERROR)
			return (this->has_str
				? Result<result_type>::fail(this->error_code, this->error_str)
				: Result<result_type>::fail(this->error_code));
		return Result<result_type>::ok(func(this->value));
	}

	template<typename result_type>
	Result<result_type> bind(Result<result_type> (*func)(const T&)) const
	{
		if (this->state == ERROR)
			return (this->has_str
					? Result<result_type>::fail(this->error_code, this->error_str)
					: Result<result_type>::fail(this->error_code));
		return func(this->value);
	}

	bool	operator==(const enum e_result_state st) const
	{
		return (this->state == st);
	}

	bool	operator!=(const enum e_result_state st) const
	{
		return (this->state != st);
	}
};
