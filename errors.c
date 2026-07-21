#include "pestilence.h"

void ps_error(int condition, int code)
{
	if (condition)
	{
		exit(code);
	}
}
