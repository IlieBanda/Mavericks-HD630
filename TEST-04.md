# Установленный Mavericks 10.9.5 на HD 630

Проверено на отдельной копии системного диска с конфигурацией TEST-03 и UEFI → Output → Resolution = 1920x1080. Система загрузилась с тома Mavericks. Версия 13F34, kextstat показал AppleIntelKBLGraphicsFramebuffer 10.2.5. В памяти вывода HD 630 восстановлен Finder 1920×1080 без полей. Пользователь подтвердил физический вывод. Виртуальная VGA осталась подключена. При смене режима в журнале хоста были ошибки DMA, в последующих выборках новые ошибки не наблюдались.

## Эксперимент с ускорителем

Рабочая система продолжает использовать framebuffer. Следующие команды предназначены только для статической проверки локальных копий. Переменная S указывает на каталог Extensions Sierra 16G29. Аргумент base указывает на дерево Mavericks с mach_kernel и System/Library/Extensions, рядом с base лежат IOKit*.exports.

```sh
mkdir -p offline
for n in IOAcceleratorFamily2 AppleIntelKBLGraphics; do
    python3 accel_locks.py "$S/$n.kext/Contents/MacOS/$n" "offline/$n"
done
python3 accel_pair.py base offline/IOAcceleratorFamily2 offline/AppleIntelKBLGraphics
```

В паре Sierra поставщик IOAcceleratorFamily2 покрывает отсутствующие у старого поставщика имена. При переносе потребуется отдельно проверить старых потребителей, в том числе совместимость с IOSurface и протоколом пользовательских клиентов. В копиях переименованы импорты IOLockWakeup_darwin14 и IOLockSleep_darwin14. Проверено 5 и 6 релокаций соответственно. Изменение нарушает подписи. В [Mavericks](https://github.com/apple-oss-distributions/xnu/blob/xnu-2422.115.4/iokit/Kernel/IOLocks.cpp#L61) и [Sierra](https://github.com/apple-oss-distributions/xnu/blob/xnu-3789.70.16/iokit/Kernel/IOLocks.cpp#L66) различается политика приоритета сна. Нужна проверка семантики.

В инвентаризации 6 отсутствующих имён у семейства и 4 у ускорителя. Две перегрузки IOService::init общие. Остаются OSSerialize::binaryWithCapacity, IOUserClient::copyClientEntitlement, __os_log_default, __os_log_internal, _gpu_accumulate_time, _gpu_describe и две init. Контроль разрешений IOUserClient необходимо сохранить. Следующий тест — проверка линковки без загрузки в изолированной среде. Список имён не учитывает ограничения KPI, версий, таблиц методов и ABI. Аппаратный рендеринг не подтверждён.
