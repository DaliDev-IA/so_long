/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 19:06:18 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/19 14:20:58 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fonction_principal/lib_solong.h"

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

static void	if_c(t_game *game, int new_y, int new_x)
{
	game->collectibles--;
	game->map[new_y][new_x] = '0';
	if (game->collectibles == 0
		&& game->exits.prev_x != -1 && game->exits.prev_y != -1)
		game->map[game->exits.prev_y][game->exits.prev_x] = 'E';
}

void	game_mouv(t_game *game, int new_y, int new_x)
{
	if (!game || !game->map || (new_y == game->player_y
			&& new_x == game->player_x))
		return ;
	if (game->map[new_y][new_x] != '1')
	{
		game->exits.old_x = game->player_x;
		game->exits.old_y = game->player_y;
		if (game->map[new_y][new_x] == 'C')
			if_c(game, new_y, new_x);
		if (game->map[new_y][new_x] == 'E' && game->collectibles == 0)
			victory_game(game);
		if (game->map[new_y][new_x] != 'E')
			game->map[game->player_y][game->player_x] = '0';
		game->player_x = new_x;
		game->player_y = new_y;
		if (game->map[new_y][new_x] != 'E')
			game->map[game->player_y][game->player_x] = 'P';
		game->moves++;
		ft_printf("Moves: %d\n", game->moves);
		draw_map(game);
		game->exits.prev_x = game->exits.old_x;
		game->exits.prev_y = game->exits.old_y;
	}
}

int	handle_close(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	cleanup_game(game);
	exit(0);
	return (0);
}
