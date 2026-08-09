#include "pestilence.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int	is_dot_entry(const char *name)
{
	return (strcmp(name, ".") == 0 || strcmp(name, "..") == 0);
}

static int	entry_disappeared(void)
{
	return (errno == ENOENT || errno == ELOOP);
}

static int	visit_entry(int directory_fd, const char *name,
		t_file_visitor visitor, void *context)
{
	struct stat	before_open;
	struct stat	after_open;
	int			file_fd;
	int			status;

	do
	{
		status = fstatat(directory_fd, name, &before_open,
				AT_SYMLINK_NOFOLLOW);
	} while (status == -1 && errno == EINTR);
	if (status == -1)
	{
		if (entry_disappeared())
			return (0);
		return (-1);
	}
	if (!S_ISREG(before_open.st_mode))
		return (0);
	do
	{
		file_fd = openat(directory_fd, name, O_RDONLY | O_NONBLOCK
				| O_CLOEXEC | O_NOFOLLOW);
	} while (file_fd == -1 && errno == EINTR);
	if (file_fd == -1)
	{
		if (entry_disappeared())
			return (0);
		return (-1);
	}
	do
	{
		status = fstat(file_fd, &after_open);
	} while (status == -1 && errno == EINTR);
	if (status == 0 && S_ISREG(after_open.st_mode))
		status = visitor(file_fd, name, context);
	if (close(file_fd) == -1)
		status = -1;
	return (status);
}

int	scan_regular_files(const char *path, t_file_visitor visitor,
		void *context)
{
	struct dirent	*entry;
	DIR				*directory;
	int				directory_fd;
	int				status;

	if (path == NULL || visitor == NULL)
		return (-1);
	do
	{
		directory_fd = open(path, O_RDONLY | O_DIRECTORY
				| O_CLOEXEC | O_NOFOLLOW);
	} while (directory_fd == -1 && errno == EINTR);
	if (directory_fd == -1)
		return (-1);
	directory = fdopendir(directory_fd);
	if (directory == NULL)
	{
		(void)close(directory_fd);
		return (-1);
	}
	status = 0;
	while (1)
	{
		errno = 0;
		entry = readdir(directory);
		if (entry == NULL)
		{
			if (errno != 0)
				status = -1;
			break ;
		}
		if (!is_dot_entry(entry->d_name)
			&& visit_entry(directory_fd, entry->d_name, visitor, context) != 0)
			status = -1;
	}
	if (closedir(directory) == -1)
		status = -1;
	return (status);
}
