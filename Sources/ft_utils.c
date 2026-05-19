#include "fdf.h"

size_t	ft_strlen(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

int		ft_strcmp(char *str1, char *str2)
{
	int	i;

	if (!str1 || !str2)
		return (0);
	while (str1[i] && str2[i])
		i++;
	return (str1[i] - str2[i]);
}

char	*ft_strchr(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (&str[i]);
		i++;
	}
	return (NULL);
}

char	*ft_strdup(char *src)
{
	char	*dest;
	int		i;

	if (!src)
		return (NULL);
	i = 0;
	dest = malloc(ft_strlen(src) + 1);
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char *str1, char *str2)
{
	char	*join;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!str2)
		return (NULL);
	if (!str1)
	{
		str1 = ft_strdup("");
		if (!str1)
			return (NULL);
	}
	join = malloc(ft_strlen(str1) + ft_strlen(str2) + 2);
	while (str1[j] && str1[j] != '\n')
		join[i++] = str1[j++];
	j = 0;
	while (str2[j] && str2[j] != '\n')
		join[i++] = str2[j++];
	join[i] = '\0';
	free(str1);
	return (join);
}

int		count_words(char *str, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] == c)
			i++;
		if (!str[i])
			break ;
		count++;
		while (str[i] && str[i] != c)
			i++;
	}
	return (count);
}

char	*assign_line(char *str, int start, int end)
{
	char	*dest;
	int		i;

	dest = malloc((end - start) + 1);
	if (!dest)
		return (NULL);
	i = 0;
	while (start < end)
	{
		dest[i] = str[start];
		i++;
		start++;
	}
	dest[i] = '\0';
	return (dest);
}

int	fill_tab(char **tab, char *str, char c, int *line)
{
    int	i;
    int	start;

    i = 0;
    *line = 0;
    while (str[i])
    {
        while (str[i] == c)
            i++;
        if (!str[i])
            break;
        start = i;
        while (str[i] && str[i] != c)
            i++;
        tab[*line] = assign_line(str, start, i);
        if (!tab[*line])
            return (1);
		(*line)++;
    }
    tab[*line] = NULL;
    return (0);
}

char	**ft_split(char *str, char c)
{
    char	**tab;
    int		words;
	int		failure;

    if (!str)
        return (NULL);
    words = count_words(str, c);
    tab = malloc(sizeof(char *) * (words + 1));
    if (!tab)
	{
    	return (NULL);
	}
	if (fill_tab(tab, str, c, &failure) == 1)
    {
		failure--;
		while (failure >= 0)
		{
			free(tab[failure]);
			failure--;
		}
		free(tab);
        return (NULL);
    }
    return (tab);
}