# Только для изолированной тестовой VM

IGD.c рассчитан на конкретную конфигурацию Q35 с OVMF, VFIO и тестовым 8086:5912 в 00:02.0. Код выполняет прямые записи PCI и GGTT. Не запускать на физическом компьютере или на других конфигурациях. Проверки fw_cfg и адреса BAR сами по себе не гарантируют безопасность. Требуется отдельный способ вернуть устройство хосту. См. TEST-03.md.

Для воспроизведения сборки из исходников использовались clang и GNU ld с поддержкой i386pep.

```sh
clang -target x86_64-pc-windows-msvc -O2 -ffreestanding -fno-stack-protector -mno-red-zone -fno-builtin -c IGD.c -o IGD.obj
ld -mi386pep --subsystem 11 --entry entry --image-base 0x10000000 --disable-auto-import -o MavIGD.efi IGD.obj
```

По умолчанию EFI заполняет первые 16 МиБ. Для опыта [TEST-08](../../TEST-08.md) добавьте к команде clang флаг `-DKBL_FULL_RESERVATION`. Этот вариант заполняет и проверяет все 16 384 записи в пределах выделенных 64 МиБ.

mock.py подменяет таблицу массивом и проверяет границу записи. В отдельном каталоге с копиями IGD.c и mock.py на macOS выполните

```sh
python3 mock.py
for variant in -UKBL_FULL_RESERVATION -DKBL_FULL_RESERVATION; do
  clang -arch x86_64 -Wl,-pagezero_size,0x10000 "$variant" mock.c -o sim && ./sim || exit 1
done
```

Для отдельного теста 32 МиБ из TEST-11 задайте одновременно `-DKBL_FULL_RESERVATION -DKBL_32_MIB`. Размер из fw_cfg должен быть ровно 32 МиБ, что в тестовой VM соответствовало x-igd-gms=1. Проверку mock.c с теми же двумя флагами выполняли и для границы в 8192 страницы. Модуль предназначен исключительно для VM.
