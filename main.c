#include "pestilence.h"

#include <stddef.h>
#include <stdlib.h>

static int	visit_file(int file_fd, const char *file_name, void *context)
{
	(void)file_fd;
	(void)file_name;
	(void)context;
	return (0);
}

int	main(void)
{
	static const char *const	target_paths[] = {
		"/tmp/test",
		"/tmp/test2"
	};
	size_t				index;
	int					status;

	status = EXIT_SUCCESS;
	index = 0;
	while (index < sizeof(target_paths) / sizeof(target_paths[0]))
	{
		if (scan_regular_files(target_paths[index], visit_file, NULL) != 0)
			status = EXIT_FAILURE;
		index++;
	}
	return (status);
}
