#include "cub3d.h"
#include "get_next_line.h"

int	report_error(char *message)
{
	ft_putstr_fd("Error\n", 2);
	if (message)
		ft_putendl_fd(message, 2);
	return (1);
}
/* YENİ: Hata anında GNL'i temizleyip çıkış değerini döndüren fonksiyon */
int	free_gnl_rest(int fd, int ret_val)
{
	char	*line;

	while ((line = get_next_line(fd)))
		free(line);
	return (ret_val);
}