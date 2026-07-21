#include "pestilence.h"

int main()
{

	t_folder *folder = open_folder(".");
	FILE *fp;
	for (;fp = next_file_in_folder(folder);)
	{
			printf("%d\n", fp->_fileno);
	}
	return 0;
}
