#include "pestilence.h"

static void append(char ***fnames, size_t *size, char *str)
{
	size_t	i;
	char	**nw;

	nw  = malloc((*size + 1) * sizeof(char *));
	ps_error(nw == NULL, NOALLOC);
	i = 0;
	while(i < *size)
	{
		nw[i] = (*fnames)[i];
		i++;
	}
	nw[i] = str;
	(*size)++;
	free(*fnames);
	*fnames = nw;
}


void get_names(char *path, char ***fnames, size_t *size)
{
	DIR				*folder;
	struct dirent	*one;

	folder = opendir(path);
	ps_error(folder == NULL, NOFOLDER);

	one = NULL;
	while ((one = readdir(folder)) != NULL)
	{
		if (strncmp(one->d_name, ".", 1) == 0)
			continue;
		append(fnames, size, strdup(one->d_name));
	}
	
}

t_folder *open_folder(char *path)
{
	t_folder *folder;

	folder = calloc(sizeof(t_folder), 1);
	folder->path = strdup(path);
	folder->f_index = 0;
    get_names(path, &folder->f_names, &folder->f_size);
	return folder;

}

FILE *next_file_in_folder(t_folder *f)
{
	FILE	*f;
	char	fpath[256];

	sprintf(fpath, "%s/%s", f->path, f->f_names[f->f_index]);
	f = fopen(fpath, "r+");
	f->f_index++;
	return f;
}

FILE *get_file_in_folder(t_folder *f, int index)
{
	FILE	*f;
	char	fpath[256];

	sprintf(fpath, "%s/%s", f->path, f->f_names[index]);
	f = fopen(fpath, "r+");
	f->f_index++;
	return f;
}
