UNDERTALE: MEGA DRIVE EDITION — СБОРКА БЕЗ ПК

Ты можешь использовать облачную сборку GitHub Actions с телефона Android.
Нужен аккаунт GitHub (бесплатного тарифа достаточно для такого небольшого проекта).

1. Открой https://github.com/new и создай Public repository.
   Название, например: undertale-mega-drive-demo.
2. Распакуй ZIP проекта на телефоне.
3. В браузере GitHub открой Add file -> Upload files и загрузи ВСЕ файлы и папки
   проекта в корень репозитория. Важно: папка .github тоже должна загрузиться.
4. Нажми Commit changes.
5. Открой вкладку Actions в репозитории. Выбери workflow "Build Mega Drive ROM".
6. Нажми Run workflow. Дождись зелёной галочки.
7. Открой завершённый запуск workflow и скачай artifact
   "undertale-mega-drive-rom". GitHub скачает ZIP с rom.bin внутри.
8. Распакуй artifact на телефоне и открой rom.bin через GenPlusDroid.

Если сборка завершится ошибкой, пришли скриншот красного лога — помогу исправить.

Это исходный прототип фанатской игры, а не официальный порт UNDERTALE.
