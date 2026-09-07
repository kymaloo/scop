#include "vulkan_app.h"
#include <stdio.h>
#include <stdlib.h>

void	ft_exit_error(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	exit(1);
}

char	*read_file(const char *filename, size_t *out_size)
{
	FILE	*file;
	long	size;
	char	*buffer;
	size_t	read_size;

	file = fopen(filename, "rb");
	if (!file)
		ft_exit_error("Impossible d'ouvrir le fichier shader");
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);
	buffer = malloc((size_t)size);
	read_size = fread(buffer, 1, (size_t)size, file);
	fclose(file);
	if (read_size != (size_t)size)
		ft_exit_error("Lecture incomplete du fichier shader");
	*out_size = (size_t)size;
	return (buffer);
}
