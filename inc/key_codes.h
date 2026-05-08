/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_codes.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 18:56:36 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/04 19:36:04 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// macOS MiniLibX がX11 KeySym を使っていないため、<X11/keysym.h> ではmacに合わない。

#ifndef KEY_CODES_H
# define KEY_CODES_H

# define ON_DESTROY 17
# define ON_EXPOSE 12

# ifdef __APPLE__
#  define K_ESC 53
#  define K_W 13
# else
#  define K_ESC 65307
#  define K_W 119
# endif

#endif
