# Monster Pusat Rapid Pro — Linux / OpenRGB Desteği

**Monster Pusat Rapid Pro** klavyesi için Linux'ta doğal RGB kontrolü.

Bu depo, OpenRGB sürücüsünü ve tek başına çalışan bir komut satırı
aracını içerir. Böylece klavye, yamalı bir çekirdek sürücüsü veya Windows
yazılımı olmadan OpenRGB ile kullanılabilir.

| | |
|---|---|
| Üretici / Ürün | `0C45:8501` (SONiX USB DEVICE) |
| HID arayüzü | usage page `0xFF1C`, usage `0x0092` (vendor) |
| Çekirdek aygıtı | bu makinede `/dev/hidraw8` |
| Düzen | Türkçe Q, tenkeyless (TKL), 89 ışıklı tuş |
| Durum | Doğrudan (Direct) tuş başına mod ve 18 donanım efekti doğrulandı |

---

## Özellikler

* **Direct mod** — yerel olarak desteklenen bir klavye gibi gerçek tuş başına RGB.
* **18 OEM donanım efekti** — Corrugated, Cloud, Serpentine, Spectrum, Breath,
  Normal, Reaction, Ripples, Traverse, Stars, Flowers, Roll, Wave Bar,
  Cartoon, Rain, Scan, Surmount ve Speed; parlaklık, hız ve yön kontrolleriyle.
* **Doğru Türkçe tuş adları** — `ı`, `ğ`, `ü`, `ş`, `İ`, `ö`, `ç` ve ayrı `<`
  tuşu, ABD klavye tuşları yerine doğru şekilde gösterilir.
* **Tek başına araç** — OpenRGB arayüzü çalıştırmadan ışıklandırmayı kontrol edin.

---

## Kurulum

### Seçenek A — OpenRGB sürücüsü (önerilen)

1. [OpenRGB](https://github.com/OpenRGB/OpenRGB) deposunu kopyalayın.
2. `driver/` dizinini `Controllers/EVisionKeyboardController/` içine kopyalayın:

   ```sh
   cp -r driver/PusatRapidProController \
       OpenRGB/Controllers/EVisionKeyboardController/
   ```

3. Türkçe tuş adlarını OpenRGB çekirdeğine ekleyin. Yama
   [`docs/openrgb-key-names.patch`](docs/openrgb-key-names.patch) dosyasındadır:

   ```sh
   cd OpenRGB
   patch -p1 < ../docs/openrgb-key-names.patch
   ```

   Sürücü bu yama olmadan da derlenir — yalnızca Türkçe harfler için genel
   tuş adları kullanılır.

4. Derleyip kurun:

   ```sh
   cd OpenRGB
   qmake6 OpenRGB.pro
   make -j"$(nproc)"
   sudo make install
   ```

### Seçenek B — yalnızca komut satırı aracı

```sh
git clone https://github.com/AtaberkCelil/Pusat-rapid-pro-linux-openrgb-support.git
cd Pusat-rapid-pro-linux-openrgb-support/scripts
chmod +x pusat_rgb.py
```

Klavyenin vendor HID düğümü yazılabilir olmalıdır. Çoğu sistemde:

```sh
sudo chmod 0666 /dev/hidraw8
```

Kalıcı çözüm için bir udev kuralı oluşturun:

```sh
echo 'KERNEL=="hidraw8", ATTRS{idVendor}=="0c45", ATTRS{idProduct}=="8501", MODE="0666"' \
  | sudo tee /etc/udev/rules.d/99-pusat-rapid-pro.rules
sudo udevadm control --reload-rules && sudo udevadm trigger
```

---

## Kullanım

### OpenRGB arayüzü

OpenRGB'yi başlatın, **Monster Pusat Rapid Pro** aygıtını seçin, **Direct**
modu seçin ve her tuşu tek tek boyayın ya da donanım efektlerinden
birini seçin.

### Komut satırı (OpenRGB)

```sh
# algılanan aygıtları listele
openrgb --list-devices

# Direct modda tüm tuşları kırmızı boya
openrgb -d 0 -m Direct -c ff0000

# bir donanım efekti çalıştır
openrgb -d 0 -m Cloud -c 00ff00

# tuş başına renkler (tuş sırasına göre birer renk)
openrgb -d 0 -m Direct -c ff0000,00ff00,0000ff
```

### Tek başına araç

```sh
# aygıt durumunu ve tüm tuş haritasını göster
./pusat_rgb.py list

# her şeyi tek renge boya
./pusat_rgb.py solid ff0000

# her klavye satırını farklı bir renge boya (düzeni doğrulamak için kullanışlı)
./pusat_rgb.py rowcolours

# bir donanım efekti çalıştır
./pusat_rgb.py effect cloud 00ff00

# belirli firmware slotlarını boya
./pusat_rgb.py slots 93 94 96

# varsayılan efekti geri yükle
./pusat_rgb.py restore
```

---

## Tuş haritası

Yazılım, LED'leri fiziksel sıraya göre adreslemez. **21 sütun × 6 satır**
mantıksal bir ızgara kullanır, dolayısıyla bir tuşun firmware slot numarası:

```
slot = satır * 21 + sütun
```

Klavye, 89 ışıklı tuşlu Türkçe Q tenkeyless düzenindedir. Aşağıdaki eşleme,
tek tek firmware slotları aydınlatılıp tuş başlıkları okunarak doğrulanmıştır.

### Satır 0 — fonksiyon satırı (16 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 0 | Esc | | 5 | F5 | | 10 | F10 |
| 1 | F1 | | 6 | F6 | | 11 | F11 |
| 2 | F2 | | 7 | F7 | | 12 | F12 |
| 3 | F3 | | 8 | F8 | | 14 | Print Screen |
| 4 | F4 | | 9 | F9 | | 15 | Scroll Lock |
| | | | | | | 16 | Pause / Break |

### Satır 1 — rakam satırı (17 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 21 | `` ` `` | | 29 | 8 | | 35 | Insert |
| 22 | 1 | | 30 | 9 | | 36 | Home |
| 23 | 2 | | 31 | 0 | | 37 | Page Up |
| 24 | 3 | | 32 | - | | | |
| 25 | 4 | | 33 | = | | | |
| 26 | 5 | | 34 | Backspace | | | |
| 27 | 6 | | | | | | |
| 28 | 7 | | | | | | |

### Satır 2 — QWERTY satırı (16 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 42 | Tab | | 48 | Y | | 54 | Ü |
| 43 | Q | | 49 | U | | 56 | Delete |
| 44 | W | | 50 | ı | | 57 | End |
| 45 | E | | 51 | O | | 58 | Page Down |
| 46 | R | | 52 | P | | | |
| 47 | T | | 53 | Ğ | | | |
| | | | | | | | |

### Satır 3 — ana satır (14 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 63 | Caps Lock | | 68 | G | | 73 | Ş |
| 64 | A | | 69 | H | | 74 | İ |
| 65 | S | | 70 | J | | 75 | `,` |
| 66 | D | | 71 | K | | 76 | Enter (ISO) |
| 67 | F | | 72 | L | | | |

### Satır 4 — shift satırı (15 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 84 | Left Shift | | 89 | V | | 95 | `.` |
| 85 | `<` | | 90 | B | | 96 | `/` |
| 86 | Z | | 91 | N | | 97 | Right Shift |
| 87 | X | | 92 | M | | 99 | Up Arrow |
| 88 | C | | 93 | Ö | | | |
| | | | 94 | Ç | | | |

### Satır 5 — alt satır (11 tuş)

| Slot | Tuş | | Slot | Tuş | | Slot | Tuş |
|---|---|---|---|---|---|---|---|
| 105 | Left Ctrl | | 109 | Right Alt | | 119 | Left Arrow |
| 106 | Left Win | | 110 | Fn | | 120 | Down Arrow |
| 107 | Left Alt | | 111 | Menu | | 121 | Right Arrow |
| 108 | Space | | 113 | Right Ctrl | | | |

### LED'si olmayan slotlar

Yazılım 126 slot sunuyor. Aşağıdaki 23 slotun bu klavyede fiziksel LED'si
yoktur; yazılımın desteklediği ama bu TKL modelinde bulunmayan sayısal
klavye ve diğer düzenlere aittirler.

```
17-20, 38-41, 55, 59-62, 77-79, 83, 98, 100-104, 112, 114-118, 122-125
```

---

## Protokol notları

Tüm paketler report ID `4` ile 64 bayttır.

| Konum | Boyut | Anlam |
|---|---|---|
| 0 | 1 | Report ID (`0x04`) |
| 1 | 2 | İstek sağlaması, little endian — 3..63 baytlarının toplamı |
| 3 | 1 | Komut |
| 4 | 1 | Yük boyutu |
| 5 | 2 | Ofset, little endian |
| 7 | 1 | Durum (`0x00` = başarılı, `0xFF` = hata, `0xFE` = aktarım sonu) |
| 8 | 56 | Yük |

### Komutlar

| Kod | Ad | Amaç |
|---|---|---|
| `0x01` | Begin | Yapılandırma işlemini başlat |
| `0x02` | End | Yapılandırmayı uygula |
| `0x03` | Yetenekleri oku | `AA 55 00 00 0D 7E 18` döndürür |
| `0x05` | Yapılandırmayı oku | Ofset 0'dan 34 bayt okur |
| `0x06` | Yapılandırmayı yaz | 34 baytlık yapılandırma bloğunu yazar |
| `0x09` | Renk setini oku | Her zaman sıfır döndürür, geri okuma için kullanılamaz |
| `0x0B` | Renk setini yaz | Tuş başına RGB yazar, 126 slot × 3 bayt |
| `0x1B` | Tuş haritasını oku | 126 baytlık tuş ızgarasını döndürür |

### Yapılandırma bloğu (34 bayt)

| Konum | Anlam |
|---|---|
| 0 | Profil |
| 1 | Efekt modu |
| 2 | Parlaklık (0..5) |
| 3 | Hız (0..5) |
| 4 | Yön |
| 5 | Rastgele renk bayrağı |
| 6..8 | Efekt rengi RGB |
| 9 | Renk ofseti |
| 18 | LED modu |
| 25..26 | Etkin özel renk seti |

Yazarken 19..33 baytları korunmalıdır.

### Efekt modları

| Değer | Efekt | Değer | Efekt |
|---|---|---|---|
| `0x01` | Corrugated | `0x0A` | Stars |
| `0x02` | Cloud | `0x0B` | Flowers |
| `0x03` | Serpentine | `0x0C` | Roll |
| `0x04` | Spectrum | `0x0D` | Wave Bar |
| `0x05` | Breath | `0x0E` | Cartoon |
| `0x06` | Normal | `0x0F` | Rain |
| `0x07` | Reaction | `0x10` | Scan |
| `0x08` | Ripples | `0x11` | Surmount |
| `0x09` | Traverse | `0x12` | Speed |
| | | `0x14` | Özel / Direct |

### Direct mod

1. Begin/End işlemi içinde mod `0x14` olacak şekilde yapılandırmayı yazın.
2. Yine Begin/End işlemi içinde komut `0x0B` ile 378 bayt
   (126 slot × RGB) yazın.

### Zamanlama notu

Klavye yapılandırma yazmalarını eşzamanlı olarak uygular. Bir yazma
aygıtta yaklaşık yarım saniye sonra görünür olur; yazmalar sırayla işlenir
ve son yazan kazanır. Bir değişikliğin uygulandığını doğrulamak için
yapılandırmayı geri okuyun.

Klavye bileşik (composite) bir HID aygıtıdır: vendor arayüzü, 3 baytlık
canlı raporlarla aynı düğümü paylaşır. Okurken 64 bayttan farklı uzunluktaki
her raporu atlayın ve komut baytının istekle eşleştiğini denetleyin.

---

## Sorun giderme

**Aygıt algılanmıyor**

* `lsusb | grep -i 0c45` çıktısında `0c45:8501` olduğunu doğrulayın.
* `/dev/hidraw*` izinlerini kontrol edin — vendor arayüzü yazılabilir olmalı.
* `openrgb --list-devices` komutunu OpenRGB'yi kullanacağınız kullanıcıyla çalıştırın.

**Işıklandırma değişmiyor**

* Klavye yazmaları sıraya alır; kontrol etmeden önce bir saniye bekleyin.
* Önyükleme klavyesi arayüzünü değil, vendor düğümünü kullandığınızdan emin olun
  (rapor tanımında `0xFF1C` usage page bulunmalı).

**Tuşlar yanlış yerde**

* `./pusat_rgb.py rowcolours` çalıştırıp yukarıdaki tuş haritasıyla karşılaştırın.

---

## Güvenlik

Üreticinin Windows uygulamasındaki yazılım güncelleyici **desteklenmez** ve
çalıştırılmamalıdır. Bu proje yalnızca ışıklandırma yapılandırmasını ve
tuş başına renk tamponunu yazar.
