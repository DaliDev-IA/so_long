/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonct_utils_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:28:28 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/21 18:42:40 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

void	victory_game(t_game *game)
{
	ft_printf("Victory! Moves: %d\n", game->moves);
	cleanup_game(game);
	exit(0);
}

void	print_map(char **map)
{
	int	y;

	y = 0;
	while (map[y])
	{
		printf("%s\n", map[y]);
		y++;
	}
}

// void	clean_game(t_game *game)
// {
// 	cleanup_game(game);
// 	exit(1);
// }
