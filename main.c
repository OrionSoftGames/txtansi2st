#include <stdio.h>
#include <stdlib.h>

char	Corres[] = "ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥ßƒáíóúñÑ00¿—¬½¼¡«»ãõØøœŒÀÃÕ¨´†¶©®™";

void	*SystemGetFile(char *filename, int *sizeptr)
{
	FILE	*f;
	int		size;
	void	*buffer = NULL;

	if (f = fopen(filename, "rb"))
	{
		fseek(f, 0, SEEK_END);
		size = ftell(f);
		fseek(f, 0, SEEK_SET);
		if (sizeptr)
			*sizeptr = size;
		if (buffer = malloc(size))
			fread(buffer, 1, size, f);
		else
			printf("'%s' Memory Allocation Error: %d\n", filename, size);
		fclose(f);
	}
	else
		printf("'%s' not found !\n", filename);

	return (buffer);
}

void	SystemSaveFile(char *filename, void *buffer, int size)
{
	FILE	*f;

	if (f = fopen(filename, "wb"))
	{
		fwrite(buffer, 1, size, f);
		fclose(f);
	}
	else
		printf("Can't create '%s' !\n", filename);

	return;
}

int		main(int argc, char *argv[])
{
	int				i, size;
	unsigned char	*ptr;

	if (argc > 1)
	{
		ptr = SystemGetFile(argv[1], &size);
		if (ptr)
		{
			for (i = 0; i < size; i++)
			{
				if (ptr[i] >= 0x80)
				{
					int	j;
					for (j = 0; j < sizeof(Corres); j++)
						if (ptr[i] == (unsigned char)Corres[j])
							ptr[i] = 0x80 + j;
				}
			}
			SystemSaveFile(argv[1], ptr, size);
			free(ptr);
		}
	}
	else
		printf("Usage: TxtAnsi2ST ansi_encoded_text.txt\n\n");

	return (0);
}
