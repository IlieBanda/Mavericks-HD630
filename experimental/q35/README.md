# Только для изолированной тестовой VM

IGD.c рассчитан на конкретную конфигурацию Q35 с OVMF, VFIO и тестовым 8086:5912 в 00:02.0. Код выполняет прямые записи PCI и GGTT. Не запускать на физическом компьютере или на других конфигурациях. Проверки fw_cfg и адреса BAR сами по себе не гарантируют безопасность. Требуется отдельный способ вернуть устройство хосту. См. TEST-03.md.

Для воспроизведения сборки из исходников использовались clang и GNU ld с поддержкой i386pep.

```sh
clang -target x86_64-pc-windows-msvc -O2 -ffreestanding -fno-stack-protector -mno-red-zone -fno-builtin -c IGD.c -o IGD.obj
ld -mi386pep --subsystem 11 --entry entry --image-base 0x10000000 --disable-auto-import -o MavIGD.efi IGD.obj
```

mock.py генерирует проверку логики fw_cfg и резервирования для macOS x86_64. Устройства и записи в настоящую GGTT она не тестирует.
