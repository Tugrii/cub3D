/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: <tgeler@stundent.42.istanbul.com.tr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 09:55:20 by tgeler            #+#    #+#             */
/*   Updated: 2026/11/30 03:23:39 by tgeler           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "srcs/cub3d.h"
#include "Library/Libft/libft.h"

int main (int argc, char **argv)
{
	int				fd;
	t_map_all_infos	*map_info;

	if (!check_map(argc, argv, &fd, &map_info))
		return (1);
	return (0);
}

/*
TODO

Tugra:
1. Configuration okumasinda bos satir ve dosya sonunu ele almak +
2. RGB hatasini ust akis tarafina iletmek. +
3. Haritayi double array'e donusturmeyi tamamlayip akisa baglamak.+
4. Oyuncunun baslangic konumunu ve bakis yonunu kaydetmek. +
5. Basarili ve hatali cikislarda hata mesajlarini, close(fd) ve
   temizleme cagrilarini duzenlemek.+
6. Gecerli harita okunduktan sonra MLX'i baslatip pencereyi acmak.
7. Pencere boyutunda bir MLX image olusturup tavan ve yer renklerini
   cizen yardimciyi cagirmak ve goruntuyu pencereye basmak.
8. ESC ve pencerenin kapatma tusunu ayni cikis fonksiyonuna baglamak;
   cikista image, pencere, MLX ve map kaynaklarini serbest birakmak.

Alper:
1. Dort texture yolu ve C/F renklerinin atanmis oldugunu kontrol
   eden configuration tamamlik yardimcisini hazirlamak. +
2. free_map_info() fonksiyonunu map_cont_arr olusmamis veya yarim
   olusturulmusken de guvenli temizleme yapacak sekilde duzenlemek. +
3. Bos dosya, eksik ayar, yalnizca ayar iceren dosya ve gecersiz
   harita karakteri icin test dosyalari eklemek. +
4. Image sinirlarini kontrol edip verilen x, y konumuna piksel yazan
   yardimciyi hazirlamak; satir uzunlugunu ve piksel boyutunu kullanmak.
5. C ve F renklerini RGB'den 0x00RRGGBB'ye cevirip image'in ust
   yarisini tavan, alt yarisini yer rengiyle doldurmak.
6. Oyuncunun yonu ve gorus acisindan kamera duzlemini hesaplamak;
   verilen ekran sutunu icin isinin yonunu bulan yardimciyi yazmak.

Yardimci fonksiyonlarin program akisina baglanmasi Tugra'da.
*/
