# cub3D — Tekrar uygulanabilir parser testleri

Hazırlanma: 15 Ekim 2026. Kapsam: mandatory parser, oyuncu başlangıcı ve temel pencere akışı. Bonus yok.

## 1. Nerede ve nasıl çalıştıracağım?

Bütün `bash` komutlarını **projenin ana klasöründeki terminalde** çalıştır. Burası `Makefile`, `main.c` ve derlemeden sonra `cub3D` dosyasının bulunduğu klasör. VS Code terminali de kullanılabilir.

```bash
pwd
ls Makefile main.c
```

Kod bloklarını C dosyasına yapıştırma. `for ... done` ve `cat ... EOF` bloklarını başından sonuna kadar birlikte yapıştır.

- `echo $?`, **hemen önceki komutun** çıkış kodunu gösterir. Araya başka komut koyma.
- Başarılı normal kapanış: `0`.
- Bu projenin parser hatası: `1`, stderr üzerinde `Error` ve açıklama.
- Başarılı harita şu an pencere açar. Pencereyi ESC veya kırmızı çarpıyla kapatmadan terminal komutu tamamlanmaz.
- Hatalı haritada pencere açılmamalı.
- Siyah pencere şu aşamada normaldir; raycasting henüz bu testlerin kapsamında değildir.

Bu rehber yalnız `tests/parser/` altında test dosyaları oluşturur veya aynı adlı test dosyalarını yeniler. O klasörde el yazması önemli dosyaların varsa önce başka yere taşı. Test hazırlama işlemi kaynak kodu değiştirmez.

## 2. Mevcut doğrulama durumu

14–15 Ekim oturumunda Mac üzerinde gönderilen çıktılara göre:

| Kontrol | Durum |
|---|---|
| `make`, ikinci `make`, `make re` | Başarılı |
| İkinci make'te gereksiz compile/link olmaması | Doğrulandı; libft alt make çağrısı normal |
| Argümansız çağrıda Error mesajı | Doğrulandı; o çağrının exit kodu ayrıca paylaşılmadı |
| Olmayan `.cub` dosyasında Error mesajı | Doğrulandı; o çağrının exit kodu ayrıca paylaşılmadı |
| Geçerli haritada pencere açılması | Doğrulandı |
| Verilen ESC/çarpı testi sırasındaki iki çalıştırmanın exit kodu | İkisi de 0; bellek sızıntısı sonucu değildir |
| N/S/E/W konum, bakış, kamera düzlemi | Dördü de doğrulandı |
| S/E/W çalıştırmalarının exit kodu | Üçü de 0 |
| Aşağıdaki genişletilmiş negatif testlerin tamamı | Mac'te henüz tamamı raporlanmadı; yeniden çalıştırılacak |
| Norminette, allocation failure ve tam bellek temizliği | Tamamlandı sayılmıyor |

Texture kontrolü `main` akışında ertelendi. Bu rehber gerçek ama çok küçük test XPM'leri üretir; böylece kontrol tekrar bağlandığında geçerli haritaların yolları da kullanılabilir. Texture yolunun okunabilmesi, dosyanın MLX tarafından görüntü olarak yüklenmesinin doğrulandığı anlamına gelmez.

GNL değiştirilmiyor. EOF ile okuma hatasının ayrılmaması ve buffer allocation hatasında stash temizliği bilinen açık bulgulardır. Aşağıdaki normal testlerin geçmesi bu bulguları çözmez.

## 3. Derleme ve gereksiz relink kontrolü

Sırayla çalıştır; bir adım hata verirse önce onu çöz.

```bash
make
make
make re
```

Beklenen:

1. İlk make gerekiyorsa derler ve `cub3D` üretir.
2. İkinci make kaynaklar değişmediyse yeniden `cc ... -c` veya link komutu çalıştırmaz. `make -C libft` / `Nothing to be done` görülebilir.
3. `make re`, temizleyip yeniden derler; hata olmadan terminale döner.

Ayrı temizlik kontrolü, pozitif/negatif testlerden sonra yapılabilir:

```bash
make clean
ls cub3D
make fclean
test ! -e cub3D
echo $?
make
```

Beklenen: clean sonrasında binary durur; fclean sonrasında `test` sonucu `0`; son make yeniden binary üretir. `.o/.d` dosyalarının temizlendiğini de kendi kaynak klasörlerinde kontrol et. Bu, MLX arşivinin mutlaka yeniden üretildiğini kanıtlamaz; MLX'in sıfırdan derlenmesi ayrı kontroldür.

## 4. Test dosyalarını bir defada hazırla

Aşağıdaki bloğun tamamını proje kökündeki terminale yapıştır. Python gerektirmez; macOS terminalinde kullanılan shell, `sed` ve `awk` yeterlidir.

```bash
mkdir -p tests/parser

for face in north south west east
do
    case "$face" in
        north) color='#FF0000' ;;
        south) color='#00FF00' ;;
        west) color='#0000FF' ;;
        east) color='#FFFF00' ;;
    esac
    cat > "tests/parser/${face}.xpm" <<EOF
/* XPM */
static char *pixels[] = {
"2 2 1 1",
"x c ${color}",
"xx",
"xx"
};
EOF
done

cat > tests/parser/valid_N.cub <<'EOF'
NO ./tests/parser/north.xpm
SO ./tests/parser/south.xpm
WE ./tests/parser/west.xpm
EA ./tests/parser/east.xpm
F 220,100,0
C 0,100,200

11111
1N001
10001
11111
EOF

for direction in S E W
do
    sed "s/1N001/1${direction}001/" tests/parser/valid_N.cub > "tests/parser/valid_${direction}.cub"
done

sed 's/1N001/1N000/' tests/parser/valid_N.cub > tests/parser/open.cub
sed 's/1N001/10001/' tests/parser/valid_N.cub > tests/parser/no_player.cub
sed 's/1N001/1NS01/' tests/parser/valid_N.cub > tests/parser/two_players.cub
sed 's/1N001/1N201/' tests/parser/valid_N.cub > tests/parser/bad_character.cub
sed 's/1N001/1N 01/' tests/parser/valid_N.cub > tests/parser/space_hole.cub
awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/map_tab.cub
printf '11111\n1N\t01\n10001\n11111\n' >> tests/parser/map_tab.cub
sed '/^NO /d' tests/parser/valid_N.cub > tests/parser/missing_NO.cub
sed '/^C /d' tests/parser/valid_N.cub > tests/parser/missing_C.cub
sed 's|^NO .*|NO |' tests/parser/valid_N.cub > tests/parser/empty_texture_path.cub
sed 's/^F .*/F 256,0,0/' tests/parser/valid_N.cub > tests/parser/bad_rgb.cub
sed '/^NO /p' tests/parser/valid_N.cub > tests/parser/duplicate_NO.cub
sed '/^F /p' tests/parser/valid_N.cub > tests/parser/duplicate_F.cub
sed '/^F /s/^F /R /' tests/parser/valid_N.cub > tests/parser/unknown_config.cub
awk '{ print; if ($0 == "1N001") print "" }' tests/parser/valid_N.cub > tests/parser/map_gap.cub
awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/no_map.cub
: > tests/parser/empty.cub
cp tests/parser/valid_N.cub tests/parser/wrong_extension.txt
cp tests/parser/valid_N.cub tests/parser/after_map.cub
printf 'NO ./tests/parser/north.xpm\n' >> tests/parser/after_map.cub

awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/disconnected_open.cub
cat >> tests/parser/disconnected_open.cub <<'EOF'
1111111
1N11000
1111111
EOF

awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/ragged_closed.cub
cat >> tests/parser/ragged_closed.cub <<'EOF'
11111
1N111
111
EOF

awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/ragged_open.cub
cat >> tests/parser/ragged_open.cub <<'EOF'
11111
1N001
111
EOF

awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/offset_player.cub
cat >> tests/parser/offset_player.cub <<'EOF'
1111111
1000001
1000N01
1111111
EOF

awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/no_final_newline.cub
printf '11111\n1N001\n10001\n11111' >> tests/parser/no_final_newline.cub

cat > tests/parser/reordered.cub <<'EOF'
C 0,100,200

F 220,100,0
  EA ./tests/parser/east.xpm
WE ./tests/parser/west.xpm

SO ./tests/parser/south.xpm
NO ./tests/parser/north.xpm

11111
1N001
10001
11111
EOF
```

## 5. Argüman ve dosya testleri

Komutların her birinin hemen ardından `echo $?` var. Üçünde de beklenen çıkış `1`.

```bash
./cub3D
echo $?

./cub3D tests/parser/valid_N.cub tests/parser/valid_S.cub
echo $?

./cub3D tests/parser/wrong_extension.txt
echo $?
```

Beklenen mesajlar:

- İlk iki çağrı: `Error` + tek map dosyası verilmesi gerektiği açıklaması.
- `.txt`: `Error` + dosya adının `.cub` ile bitmesi gerektiği açıklaması.

Olmayan dosyayı denemeden önce aşağıdaki kontrolün `1` döndürdüğünü gör. `0` dönüyorsa dosya zaten var; silmek yerine başka bir olmayan isim seç.

```bash
test -e tests/parser/not_created.cub
echo $?
```

Ardından:

```bash
./cub3D tests/parser/not_created.cub
echo $?
```

Beklenen: `Error`, `Could not open map file.`, çıkış `1`.

## 6. Geçerli harita ve iki kapanış yolu

```bash
./cub3D tests/parser/valid_N.cub
```

Pencere açılmalı. Pencere odaktayken ESC'ye bas. Terminale dönünce:

```bash
echo $?
```

Beklenen: `0`.

Aynı haritayı tekrar aç; bu kez kırmızı çarpıyla kapat:

```bash
./cub3D tests/parser/valid_N.cub
```

Kapanınca:

```bash
echo $?
```

Beklenen: `0`. Çıkış kodu tek başına leak olmadığını kanıtlamaz.

## 7. Oyuncu konumu ve dört başlangıç yönü

Yalnız pencerenin açılması actor değerlerini kanıtlamaz. Değerleri görmek için `main.c` içinde, parse başarılı dalında `start_game(&data);` öncesine geçici olarak ekle:

```c
printf("pos=(%.1f, %.1f) dir=(%.1f, %.1f) "
    "plane=(%.2f, %.2f)\n",
    data.actor.location_x, data.actor.location_y,
    data.actor.look_x, data.actor.look_y,
    data.actor.camera_plane_x, data.actor.camera_plane_y);
```

Kaydet ve derle:

```bash
make
```

Sonra bütün yönleri çalıştır. Her pencereyi kapatınca sonraki açılır:

```bash
for direction in N S E W
do
    ./cub3D "tests/parser/valid_${direction}.cub"
    printf '%s çıkış kodu: %s\n' "$direction" "$?"
done
```

| Yön | Konum | Bakış `(look_x, look_y)` | Kamera düzlemi | Çıkış |
|---|---|---|---|---:|
| N | `(1.5, 1.5)` | `(0, -1)` | `(0.66, 0)` | 0 |
| S | `(1.5, 1.5)` | `(0, 1)` | `(-0.66, 0)` | 0 |
| E | `(1.5, 1.5)` | `(1, 0)` | `(0, 0.66)` | 0 |
| W | `(1.5, 1.5)` | `(-1, 0)` | `(0, -0.66)` | 0 |

`-0.00` ile `0.00` sayısal olarak aynı sıfırdır; bu tek başına hata değildir. Kamera düzlemi uzunluğu motor ekibiyle değiştirilirse tablodaki `0.66` da güncellenmeli.

X/Y karışmasını yakalamak için simetrik olmayan konum testi:

```bash
./cub3D tests/parser/offset_player.cub
```

Beklenen:

```text
pos=(4.5, 2.5) dir=(0.0, -1.0) plane=(0.66, 0.00)
```

Pencereyi kapat; çıkış `0` olmalı. Sütun x, satır y; `+0.5` hücrenin merkezidir.

**Bu bölüm bitince geçici printf bloğunu kaldır, dosyayı kaydet ve `make` çalıştır.** Debug kodunu final teslimde unutma. Geçici ekleme sırasında da 25 satır sınırını aşma; mevcut main farklıysa fonksiyonu say.

## 8. Geçersiz haritaları topluca çalıştır

Bu döngüdeki her test `Error` ve açıklama vermeli, çıkış kodu `1` olmalı ve pencere açmamalı. Pencere açılması o negatif testin başarısız olduğuna işarettir.

```bash
for test in open no_player two_players bad_character space_hole map_tab \
    missing_NO missing_C empty_texture_path bad_rgb duplicate_NO duplicate_F \
    unknown_config map_gap no_map empty after_map disconnected_open ragged_open
do
    printf '\nTEST: %s\n' "$test"
    ./cub3D "tests/parser/${test}.cub"
    printf 'Çıkış kodu: %s\n' "$?"
done
```

| Test | Bilerek bozulan giriş | Beklenen açıklama / davranış |
|---|---|---|
| `open` | Oyuncunun eriştiği zemin sağ sınırdan dışarı açık | Map is not closed |
| `no_player` | Hiç N/S/E/W yok | Map has no player start position |
| `two_players` | N ve S birlikte var | Map has more than one player start position |
| `bad_character` | Haritada `2` var | Geçersiz map karakteri |
| `space_hole` | Yürünebilir hücreye literal boşluk komşu | Map is not closed |
| `map_tab` | Harita satırında gerçek tab var | Geçersiz map karakteri |
| `missing_NO` | NO tanımı yok | Config is incomplete before the map |
| `missing_C` | Ceiling tanımı yok | Config is incomplete before the map |
| `empty_texture_path` | NO var, yolu boş | Texture path is empty |
| `bad_rgb` | Floor bileşeni 256 | 0–255 aralığı hatası |
| `duplicate_NO` | İki NO satırı | Wall texture is already set |
| `duplicate_F` | İki F satırı | Color is already set |
| `unknown_config` | F yerine R identifier'ı | Bilinmeyen config; map başlamamalı |
| `map_gap` | Haritanın ortasında boş satır | Unexpected content after the map |
| `no_map` | Tanımlar var, harita yok | Map is missing |
| `empty` | Sıfır byte dosya | Map is missing |
| `after_map` | Haritanın ardından NO satırı | Config cannot appear after the map |
| `disconnected_open` | Oyuncudan kopuk başka zemin bölgesi dışarı açık | Map is not closed |
| `ragged_open` | Kısa satırın padding boşluğu zemine komşu | Map is not closed |

Mesajların sözcükleri daha sonra değişebilir; esas ölçüt açık hata + doğru çıkış + pencere açılmaması + çökmemedir. Ancak testin yanlış bir nedenle, örneğin geçersiz texture yolundan düşmediğini de kontrol et.

Özellikle `disconnected_open` testi önemlidir: yalnız oyuncudan flood fill yapan eski kontrol bu haritayı kaçırabiliyordu.

## 9. Farklı ama geçerli haritalar

```bash
for test in ragged_closed no_final_newline reordered
do
    printf '\nTEST: %s\n' "$test"
    ./cub3D "tests/parser/${test}.cub"
    printf 'Çıkış kodu: %s\n' "$?"
done
```

Her pencereyi kapat. Üçünde de beklenen çıkış `0`.

- `ragged_closed`: satır uzunlukları farklı ama yürünebilir alan kapalı. Her düzensiz haritayı reddetme.
- `no_final_newline`: son satırda newline yok; yine kabul edilmeli.
- `reordered`: tanımlar farklı sırada, aralarda boş satırlar ve bir tanımın başında boşluklar var; map yine son sırada.

## 10. Ek RGB testleri

Aşağıdaki değerlerin hepsi reddedilmeli; her çağrıda çıkış `1` olmalı:

```bash
for rgb in '256,0,0' '-1,0,0' '+1,0,0' '1,2' '1,,2' '1,2,3,4' '1,a,2' '999999999999999999,0,0' '1,2,3x'
do
    sed "s/^F .*/F ${rgb}/" tests/parser/valid_N.cub > tests/parser/rgb_bad.cub
    printf '\nRGB: %s\n' "$rgb"
    ./cub3D tests/parser/rgb_bad.cub
    printf 'Çıkış kodu: %s\n' "$?"
done
```

Sınır değerler kabul edilmeli; her pencereyi kapat:

```bash
for rgb in '0,0,0' '255,255,255' ' 0 , 255 , 0 '
do
    sed "s/^F .*/F ${rgb}/" tests/parser/valid_N.cub > tests/parser/rgb_valid.cub
    printf '\nRGB: %s\n' "$rgb"
    ./cub3D tests/parser/rgb_valid.cub
    printf 'Çıkış kodu: %s\n' "$?"
done
```

Beklenen: üçünde de normal kapanış `0`. Bu test kabul/red davranışını ölçer; siyah pencerede renklerin çizildiğini kanıtlamaz. Ceiling için aynı testleri `s/^F .*/.../` yerine `s/^C .*/C .../` kullanarak ayrıca uygulayabilirsin.

## 11. Texture kontrolü tekrar bağlandığında

Bu bölüm **ertelenmiş kontrol tekrar bağlandıktan sonra** uygulanacak. Şu an eksik texture'ın kabul edilmesi bu testin geçtiği anlamına gelmez.

```bash
sed 's|^NO .*|NO ./tests/parser/not_existing_texture.xpm|' tests/parser/valid_N.cub > tests/parser/missing_texture.cub
: > tests/parser/empty_texture.xpm
sed 's|^NO .*|NO ./tests/parser/empty_texture.xpm|' tests/parser/valid_N.cub > tests/parser/empty_texture_file.cub

for test in missing_texture empty_texture_file
do
    ./cub3D "tests/parser/${test}.cub"
    printf '%s çıkış kodu: %s\n' "$test" "$?"
done
```

`not_existing_texture.xpm` gerçekten bulunmamalı. Beklenen: Error, açıklama, exit `1`, pencere açılmaması. Buradaki boş dosya testi, boş **yol metni** testinden farklıdır.

Okunabilir ama bozuk XPM testi ise MLX texture yükleme aşaması tamamlanınca anlamlıdır:

```bash
printf 'this is not an XPM\n' > tests/parser/broken.xpm
sed 's|^NO .*|NO ./tests/parser/broken.xpm|' tests/parser/valid_N.cub > tests/parser/broken_texture.cub
./cub3D tests/parser/broken_texture.cub
echo $?
```

Beklenen: görüntü yükleme hatası ve temiz hata çıkışı. Yalnız bir byte okuyabilen yol kontrolü bu dosyanın bozuk olduğunu belirleyemez.

## 12. Büyük harita, Norm ve bellek kontrolleri

### Büyük kapalı harita

```bash
awk 'NR <= 7 { print }' tests/parser/valid_N.cub > tests/parser/large.cub
awk 'BEGIN {
    size = 500;
    for (y = 0; y < size; y++) {
        row = "";
        for (x = 0; x < size; x++) {
            if (y == 0 || x == 0 || y == size - 1 || x == size - 1)
                row = row "1";
            else if (y == 1 && x == 1)
                row = row "N";
            else
                row = row "0";
        }
        print row;
    }
}' >> tests/parser/large.cub
./cub3D tests/parser/large.cub
```

Beklenen: stack taşması/segmentation fault olmadan pencere açılması; normal kapatınca `0`. Eski recursive closure büyük haritada stack taşırabiliyordu. Bu test sınırsız boyut garantisi veya tam raycasting performans ölçümü değildir.

### Norminette

Araç kuruluysa proje kökünde:

```bash
norminette main.c cub3d.h src/parser/*.c gnl/get_next_line.c gnl/get_next_line_utils.c gnl/get_next_line.h
```

Beklenen hedef: teslim kaynaklarında Norm hatası olmaması. Henüz bu hedef doğrulandı sayılmıyor. Kendi libft teslimin de ayrıca denetlenmeli. Üçüncü taraf MiniLibX kaynaklarını sırf bizim dosya/fonksiyon sınırımıza uydurmak için yeniden yazma.

Proje içi ek kurallar: static yardımcılar dâhil C dosyasında en fazla 5 fonksiyon; imza, süslü parantezler, boşluk ve yorum satırları dâhil fonksiyonda en fazla 25 fiziksel satır. Mevcut GNL utils içindeki `ft_substr` için 26 satırlık açık bulgu bulunuyor; GNL'ye dokunmama kararımız nedeniyle bu kapanmış sayılmıyor.

### Bellek erişimi için isteğe bağlı sanitizer koşusu

Bu ayrı bir debug derlemesidir:

```bash
make re CFLAGS="-Wall -Wextra -Werror -g -fsanitize=address,undefined -fno-omit-frame-pointer"
./cub3D tests/parser/valid_N.cub
```

Pencereyi kapat; sanitizer mesajlarını incele. Ardından bölüm 8'deki negatif döngüyü de bu binary ile çalıştırabilirsin. Test sırasında sanitizer hatası çıkarsa, çıkış kodu 1 olsa bile bu başarılı parser reddi değildir.

Sanitizer temizliği **tam bellek sızıntısı ispatı değildir**. MLX ve işletim sistemi kaynakları ayrıca değerlendirilir. Bu rehberde malloc/read failure injection yapılmıyor; GNL'in bilinen hata yolları bu yüzden açık kalır.

Normal derlemeye dön:

```bash
make re
```

## 13. Her tekrarda dolduracağın kısa kayıt

Tarih ve commit'i kaydet:

```bash
date
git rev-parse --short HEAD
```

Sonuçları aşağıdaki tabloya yaz; çalıştırmadığın testi GEÇTİ olarak işaretleme.

| Kontrol | GEÇTİ / KALDI / ÇALIŞTIRILMADI | Not |
|---|---|---|
| make, ikinci make, make re | | |
| clean / fclean | | |
| Argüman, uzantı ve olmayan dosya | | |
| Geçerli map / ESC / çarpı | | |
| N / S / E / W actor değerleri | | |
| Farklı x/y konum testi | | |
| 19 negatif map/config testi | | |
| Düzensiz kapalı map / newline'sız son satır / farklı config sırası | | |
| RGB negatifleri ve sınırları | | |
| Texture yolları — kontrol bağlandıysa | | |
| Bozuk XPM — loader tamamlandıysa | | |
| Büyük map | | |
| Norm / 5 fonksiyon / 25 satır | | |
| Sanitizer ve ayrı bellek incelemesi | | |
| Geçici printf kaldırıldı | | |

Günlük kısa tekrar için: make'i iki kez çalıştır, argüman testlerini, N/S/E/W testlerini ve 19 negatif testi uygula. Daha geniş testleri parser değişikliklerinden sonra tekrarla.

Derleme + normal çıkış + bu testlerin geçmesi, tüm cub3D mandatory bölümünün tamamlandığı anlamına gelmez. Texture yükleme, render ve hareket motor ekibi kapsamında ayrıca doğrulanmalı.
