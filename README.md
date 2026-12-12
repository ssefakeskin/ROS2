# ROS2

ROS 2 ve gömülü robotik projelerinin bir araya getirildiği derleme repo.

Bu repo **Sefa İsmail Keskin** ([@ssefakeskin](https://github.com/ssefakeskin)) tarafından derlenmiştir.
Projelerin yazarı ve telif sahibi **Mustafa Eren Başol**'dur; orijinal repolar aşağıdaki tabloda bağlantılıdır.
Kaynak dosyalar, yazar bilgileri ve lisanslar değiştirilmemiştir.

## Projeler

| Proje | Açıklama | Teknolojiler | Orijinal repo | Lisans |
|---|---|---|---|---|
| [kasva_ws](kasva_ws) | Diferansiyel sürüşlü robot için ROS 2 çalışma alanı: çizgi takibi, engelden kaçma, odometri, kamera ve lidar, simülasyon | Python, OpenCV, Gazebo, RViz, Xacro | [kasva_ws](https://github.com/merenbasol42/kasva_ws) | MIT |
| subsys_ws | ESP32 motor kontrol firmware'i: hız komutu, enkoder ve PID | C++, micro-ROS, PlatformIO | [subsys_ws](https://github.com/merenbasol42/subsys_ws) | Belirtilmemiş |
| btkamr_edu | Mobil robot eğitimi: URDF, Gazebo simülasyonu, haritalama ve otonom navigasyon | ROS 2 Jazzy, Nav2, SLAM Toolbox, AMCL | [btkamr_edu](https://github.com/merenbasol42/btkamr_edu) | Belirtilmemiş |
| [minros](minros) | Gömülü sistemler için header-only, dinamik bellek kullanmayan pub/sub kütüphanesi | C++17 | [minros](https://github.com/merenbasol42/minros) | MIT |
| [minrospy](minrospy) | minros ile aynı wire protokolünü konuşan Python portu | Python | [minrospy](https://github.com/merenbasol42/minrospy) | MIT |
| [minros_experimental](minros_experimental) | ESP32-S3 firmware'i, ölçüm araçları ve C++/Python uyumluluk testleri | C++, Python, PlatformIO | [minros_experimental](https://github.com/merenbasol42/minros_experimental) | MIT |

`subsys_ws` ve `btkamr_edu` lisans belirtmediği için kopyalanmamış, orijinal repolarına submodule olarak bağlanmıştır.

## Kurulum

```bash
git clone --recurse-submodules https://github.com/ssefakeskin/ROS2.git
cd ROS2
```

Bir ROS 2 çalışma alanını derlemek için (ör. `btkamr_edu`):

```bash
cd btkamr_edu/app_ws
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

minros / minrospy wire protokolü uyumluluk testi, repo kökünden:

```bash
MINROS_INC="$PWD/minros" MINROSPY_SRC="$PWD/minrospy" bash minros_experimental/conformance/run.sh
```

## Lisans

Her proje kendi lisansına tabidir. MIT lisanslı projelerin `LICENSE` dosyaları kendi klasörlerindedir.
