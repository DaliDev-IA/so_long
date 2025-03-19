/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonction_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 10:42:36 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/19 15:00:21 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fonction_principal/lib_solong.h"

void	victory_game(t_game *game)
{
	ft_printf("Victory! Moves: %d\n", game->moves);
	cleanup_game(game);
	exit(0);
}

int	no_valid_map(t_game *game)
{
	if (game->map)
		free_map_simple(game->map);
	return (1);
}
