int	main(void)
{
	FILE *fp;

	fp = open("example.txt", "r") // r to readn
	if (fp == NULL)
		write (1, "Error opening file.\n", 20);
		return 1;

	get_next_line(fp);
	close(fp)
	return 0;
}