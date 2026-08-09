#ifndef PESTILENCE_H
# define PESTILENCE_H

typedef int (*t_file_visitor)(int file_fd, const char *file_name,
		void *context);

/* file_fd and file_name are borrowed and valid only during the callback. */
int	scan_regular_files(const char *path, t_file_visitor visitor,
		void *context);

#endif
