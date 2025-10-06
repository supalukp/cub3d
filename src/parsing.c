#include <unistd.h> //write et FILENO

int parser(int argc, char **argv)
{
	if (argc <= 1)
	{
		write(STDERR_FILENO, "Error: missing .cub file\n", 25);
		return (1);
	}
	(void) argv;
	return (0);
}
