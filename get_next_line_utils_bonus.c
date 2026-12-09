/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:15:06 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/08 16:24:48 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *str, int c)
{
	if (!str)
		return (NULL);
	while (*str)
	{
		if (*str == (char)c)
			return ((char *)str);
		str++;
	}
	if ((char)c == '\0')
		return ((char *)str);
	return (NULL);
}

char	*ft_strdup(const char *str)
{
	char	*ptr;
	size_t	len_str;
	size_t	i;

	if (!str)
		return (NULL);
	len_str = ft_strlen(str);
	ptr = malloc(len_str + 1);
	if (!ptr)
		return (NULL);
	i = 0;
	while (str[i])
	{
		ptr[i] = str[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

char	*ft_substr(const char *str, unsigned int start, size_t len)
{
	char	*ptr;
	size_t	s_len;
	size_t	i;

	if (!str)
		return (NULL);
	s_len = ft_strlen(str);
	if ((size_t)start >= s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	ptr = malloc(len + 1);
	if (!ptr)
		return (NULL);
	i = 0;
	while (i < len)
	{
		ptr[i] = str[start + i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*p_join;
	size_t	i;

	if (!s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (ft_strlen(s1) > (size_t)-1 - ft_strlen(s2) - 1)
		return (NULL);
	p_join = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!p_join)
		return (NULL);
	i = 0;
	while (i < ft_strlen(s1))
	{
		p_join[i] = s1[i];
		i++;
	}
	while (i < ft_strlen(s1) + ft_strlen(s2))
		p_join[i++] = *s2++;
	p_join[i] = '\0';
	return (p_join);
}
