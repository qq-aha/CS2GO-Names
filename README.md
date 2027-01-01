# CS2GO Names

Модуль Metamod:Source для выделенного сервера Counter-Strike 2. Если в ответе A2S_PLAYER есть пустые имена, модуль собирает список подключённых игроков и ботов по игровым слотам. Мониторинги получают имена на обычном игровом порту.

**Статус 1.0.0-rc.1** · Проверена исходная Windows-сборка на CS2 с Metamod 2.0.0-dev+1496. Новые сборки из репозитория и Linux требуют проверки на игровом сервере.

## Скачать

[Windows x64](https://github.com/qq-aha/CS2GO-Names/releases/download/v1.0.0-rc.1/CS2GO-Names-Windows-x64.zip) · [Linux SteamRT3](https://github.com/qq-aha/CS2GO-Names/releases/download/v1.0.0-rc.1/CS2GO-Names-SteamRT3-x64.zip) · [Linux SteamRT4](https://github.com/qq-aha/CS2GO-Names/releases/download/v1.0.0-rc.1/CS2GO-Names-SteamRT4-x64.zip)

[Описание выпуска, исходники и SHA-256](https://github.com/qq-aha/CS2GO-Names/releases/tag/v1.0.0-rc.1). Для Linux выбирайте версию Steam Runtime, которую использует ваш хостинг.

## Установка

1. Установите Metamod:Source 2.x для CS2. Остановите сервер и отключите прежний ServerListPlayersFix, если он установлен.
2. Распакуйте ZIP своей платформы прямо в `game/csgo/addons/`. Проверьте путь `game/csgo/addons/metamod/cs2gonames_mm.vdf`.
3. Запустите сервер. Введите `meta list` и найдите **CS2GO Names**. Сравните имена из `status` со свежим ответом мониторинга.

CounterStrikeSharp, ключ API и дополнительные порты не требуются. Модуль делает игровые имена публичными. Он не передаёт SteamID или IP игроков в списке A2S_PLAYER.

## Когда сервер пуст

Модуль не добавляет ботов и не меняет конфигурацию. Если боты должны играть без людей, в server.cfg можно указать

```cfg
sv_hibernate_when_empty 0
bot_join_after_player 0
```

Это увеличивает нагрузку на пустой сервер. Отключённые при гибернации боты не отображаются.

## Границы работы

- При наличии пустого имени пересобирается весь список. Очки берутся из игры, время считается с первого наблюдения слота на карте. При быстрой замене бота в том же слоте его время может сохраниться.
- Штатный ответ остаётся при несовпадении числа строк, возрасте состава от 3 секунд, фрагментации, нехватке буфера или размере нового ответа свыше 1400 байт.
- В журнале seen показывает число замеченных ответов, changed — заменённых, slots — наблюдаемых игроков. История рейтинга на сайтах не изменяется.

## Удаление

Остановите сервер. Удалите только `addons/metamod/cs2gonames_mm.vdf` и `addons/cs2gonames_mm/`. Перезапустите сервер.

## Разработка

[Сборка и проверка](BUILD.md) · [Лицензия GPLv3](LICENSE) · [CS2GO.RU](https://cs2go.ru)

Основа — [Source2ZE/ServerListPlayersFix, Poggu](https://github.com/Source2ZE/ServerListPlayersFix/tree/70fb33c9ca949976c41d85860d87d6f416d78768). Изменения CS2GO от 01.01.2027 — список подключённых слотов, обработчик KHook для GetNextOutgoingPacket, проверка A2S_PLAYER и упаковка. Авторские уведомления сохранены.
