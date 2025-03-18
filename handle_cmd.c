/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 19:06:18 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/15 18:04:19 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

#define ESC_KEY 53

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
	if (keycode == KEY_Z)
		new_y--;
	else if (keycode == KEY_S)
		new_y++;
	else if (keycode == KEY_Q)
		new_x--;
	else if (keycode == KEY_D)
		new_x++;
	game_mouv(game, new_y, new_x);
	return (0);
}

// void	game_mouv(t_game *game, int new_y, int new_x)
// {
// 	if (!game || !game->map || (new_y == game->player_y
// 			&& new_x == game->player_x))
// 		return ;
// 	if (game->map[new_y][new_x] != '1' && (game->map[new_y][new_x] != 'E'
// 			|| game->collectibles == 0))
// 	{
// 		if (game->map[new_y][new_x] == 'C')
// 		{
// 			game->collectibles--;
// 			game->map[new_y][new_x] = '0';
// 		}
// 		if (game->map[new_y][new_x] == 'E' && game->collectibles == 0)
// 		{
// 			ft_printf("Victory! Moves: %d\n", game->moves);
// 			cleanup_game(game);
// 			exit(0);
// 		}
// 		game->map[game->player_y][game->player_x] = '0';
// 		game->player_x = new_x;
// 		game->player_y = new_y;
// 		game->map[game->player_y][game->player_x] = 'P';
// 		game->moves++;
// 		ft_printf("Moves: %d\n", game->moves);
// 		draw_map(game);
// 	}
// }
void game_mouv(t_game *game, int new_y, int new_x)
{
    static int prev_x = -1; // Avant-dernière position X
    static int prev_y = -1; // Avant-dernière position Y
    int old_x, old_y;       // Dernière position avant déplacement

    if (!game || !game->map || (new_y == game->player_y && new_x == game->player_x))
        return ;
    if (game->map[new_y][new_x] != '1')
    {
        old_x = game->player_x;
        old_y = game->player_y;
        if (game->map[new_y][new_x] == 'C')
        {
            game->collectibles--;
            game->map[new_y][new_x] = '0';
            if (game->collectibles == 0 && prev_x != -1 && prev_y != -1)
            {
                game->map[prev_y][prev_x] = 'E'; // Place E à l'avant-dernière position
                ft_printf("Sortie (E) placée à (%d, %d)\n", prev_x, prev_y);
            }
        }
        if (game->map[new_y][new_x] == 'E' && game->collectibles == 0)
        {
            ft_printf("Victory! Moves: %d\n", game->moves);
            cleanup_game(game);
            exit(0);
        }
        if (game->map[new_y][new_x] != 'E')
            game->map[game->player_y][game->player_x] = '0';
        game->player_x = new_x;
        game->player_y = new_y;
        if (game->map[new_y][new_x] != 'E')
            game->map[game->player_y][game->player_x] = 'P';
        game->moves++;
        ft_printf("Moves: %d\n", game->moves);
        draw_map(game);
        prev_x = old_x; // Met à jour l'avant-dernière position
        prev_y = old_y;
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
