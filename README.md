# Лабораторна робота №8 — Варіант 12
## Система відеоспостереження (C++20, SQLite, sqlite_orm)

### Модель даних
- `Camera` — основна сутність: id, name, location, ipAddress, status.
- `Event` — залежна сутність: id, cameraId (FOREIGN KEY), eventType, eventTime, description, confidence.
- Зв'язок: одна камера має багато зареєстрованих подій (1:N).

### Структура
- `include/Models.h` — моделі Camera та Event.
- `include/Database.h` — ORM-відображення та ввімкнення foreign keys.
- `include/CameraRepository.h`, `src/CameraRepository.cpp` — Repository та CRUD.
- `include/RawSQLite.h`, `src/RawSQLite.cpp` — порівняльна реалізація через SQLite C API.
- `src/main.cpp` — тестові дані, запити, JOIN, агрегати й транзакції.

### Збирання у Windows (поточний preset для MSYS2 UCRT64)
У PowerShell із каталогу проєкту:
```powershell
cmake --preset default
cmake --build --preset default
.\build\VideoSurveillanceORM.exe
```
Preset очікує:
- CMake та Ninja у PATH;
- компілятор `C:/msys/ucrt64/bin/g++.exe`;
- vcpkg у `C:/vcpkg`;
- triplet `x64-mingw-dynamic`.

Якщо шляхи відрізняються, відредагуйте `CMakePresets.json`.
vcpkg у manifest-режимі встановить `sqlite3` та `sqlite-orm` під час конфігурації.

### Що демонструє програма
1. INSERT і SELECT за id через SQLite C API з prepared statements.
2. CRUD основної сутності через Repository.
3. ORM-схему двох таблиць і зв'язок FOREIGN KEY.
4. П'ять камер та п'ятнадцять подій.
5. Фільтрацію, сортування, LIMIT, COUNT, AVG, GROUP BY та INNER JOIN.
6. COMMIT успішної транзакції, ROLLBACK через навмисно неправильний зовнішній ключ і демонстрацію часткового збереження без транзакції.

База `video_surveillance.db` створюється в робочому каталозі. Демонстраційний набір камер і подій очищується та створюється заново під час запуску, тому тестові записи не накопичуються.
