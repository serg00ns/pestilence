#include "pestilence.h"

int main()
{

	t_folder *folder = open_folder(".");

	for (size_t i = 0; i < folder->f_size; i++)
	{
		printf("%s\n", folder->f_names[i]);
	}
	return 0;
}
