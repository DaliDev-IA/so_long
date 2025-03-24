/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouv_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:29:50 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/24 10:10:38 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static void	if_c(t_game *game, int new_y, int new_x)
{
	game->collectibles--;
	game->map[new_y][new_x] = '0';
	if (game->collectibles == 0 && game->exit_x != -1 && game->exit_y != -1)
		game->map[game->exit_y][game->exit_x] = 'E';
}

int	handle_key(int keycode, void *param)
{
	t_game	*game;
	int		new_x;
	int		new_y;

	game = (t_game *)param;
	new_y = game->player_y;
	new_x = game->player_x;
	if (keycode == KEY_ESC)
	{
		cleanup_game(game);
		exit(0);
	}
	if (keycode == KEY_W)
		new_y--;
	else if (keycode == KEY_S)
		new_y++;
	else if (keycode == KEY_A)
		new_x--;
	else if (keycode == KEY_D)
		new_x++;
	game_mouv(game, new_y, new_x);
	return (0);
}

void	game_mouv(t_game *game, int new_y, int new_x)
{
	if (!game || !game->map || (new_y == game->player_y
			&& new_x == game->player_x))
		return ;
	if (game->map[new_y][new_x] != '1' && (game->map[new_y][new_x] != 'E'
			|| game->collectibles == 0))
	{
		if (game->map[new_y][new_x] == 'C')
			if_c(game, new_y, new_x);
		if (game->map[new_y][new_x] == 'E' && game->collectibles == 0)
		{
			ft_printf("Victory! Moves: %d\n", game->moves);
			cleanup_game(game);
			exit(0);
		}
		if (game->map[game->player_y][game->player_x] != 'E')
			game->map[game->player_y][game->player_x] = '0';
		game->map[game->player_y][game->player_x] = '0';
		game->player_x = new_x;
		game->player_y = new_y;
		game->map[game->player_y][game->player_x] = 'P';
		game->moves++;
		ft_printf("Moves: %d\n", game->moves);
		draw_map(game);
	}
}

int	find_player_position(t_game *game)
{
	int	y;
	int	x;
	int	p_count;

	if (check_map_validity(game) == 0)
		return (0);
	p_count = 0;
	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'P')
			{
				game->player_x = x;
				game->player_y = y;
				p_count++;
			}
			x++;
		}
		y++;
	}
	return (check_player_count(p_count));
}
