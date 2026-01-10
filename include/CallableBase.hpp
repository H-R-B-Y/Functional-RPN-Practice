/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CallableBase.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbreeze <hbreeze@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 13:13:04 by hbreeze           #+#    #+#             */
/*   Updated: 2026/01/09 13:23:49 by hbreeze          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
# include "Result.hpp"

template <typename derived_t, typename input_t, typename output_t>
struct CallableBase
{
	typedef output_t	result_type;

	Result<output_t>	apply(const input_t &x) const
	{
		return static_cast<const derived_t	*>(this)->apply(x);
	}
};
