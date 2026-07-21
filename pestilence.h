
#ifndef _PESTILENCE_H
# define _PESTILENCE_H

# define NOALLOC  1
# define NOFOLDER 2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

typedef struct	s_folder
{
	char	*f_path;
	char	**f_names;
	size_t	f_size;
	size_t	f_index;

}				t_folder;


void ps_error(int condition, int code);

void get_names(char *path, char ***fnames, size_t *size);

t_folder *open_folder(char *path);

FILE *next_file_in_folder(t_folder *f);
FILE *get_file_in_folder(t_folder *f, int index);


#endif
