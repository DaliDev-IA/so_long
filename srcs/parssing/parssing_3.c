/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:33:50 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/24 09:42:13 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

int	verif_condition_part1(t_found *found, t_game *game)
{
	if (!game || !found || !game->map || !game->map[0])
		return (error("Carte vide"), 0);
	if (!check_elements_and_size(game, found))
		return (0);
	return (1);
}

int	verif_condition_part2(t_found *found, t_game *game)
{
	if (!game || !found)
		return (0);
	if (found->c_count < 1)
		return (error("Il doit y avoir au moins 1 collectible"), 0);
	if (!check_walls(game, found->width, found->height))
		return (0);
	return (1);
}
