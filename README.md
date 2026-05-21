# DisplayingLoadPCResourcesApp

Система для мониторинга ресурсов Linux в реальном времени. Бэкенд на C++ собирает метрики системы (CPU, память, сеть, процессы) и отправляет их через WebSocket. Фронтенд на TypeScript отображает данные в виде графика и таблиц.

## Возможности

- Мониторинг загрузки CPU в реальном времени (график)
- Отслеживание использования памяти (RAM)
- Статистика сети (RX/TX трафик)
- Список активных процессов (PID и имя)
- Автоматическое обновление данных каждую секунду
- Приятный тёмный интерфейс

## Технологии

### Бэкенд
- C++20
- Crow (WebSocket библиотека)
- CMake
- Работа с `/proc` файловой системой Linux

### Фронтенд
- TypeScript
- Chart.js (графики)
- Vite (сборка)
- CSS3 (адаптивный дизайн)

## Установка и запуск

### Требования
- Linux (Ubuntu/Debian)
- Компилятор с поддержкой C++20 (g++ 10+)
- CMake 3.16+
- Node.js 20+

### Сборка проекта
Клонирование репозитория
```
git clone https://github.com/LeoGNZV/DisplayingLoadPCResourcesApp.git
cd DisplayingLoadPCResourcesApp
```

Установка библиотек для backend
```
cd ./backend
mkdir -p third_party
cd third_party
git clone https://github.com/CrowCpp/Crow.git
```

Сборка бэкенда
```
cd ../
mkdir build && cd build
cmake ..
make -j
```
Запуск сервера
```
./monitor_backend
```
На другом терминале
Установка нужных библиотек и запуск проекта
```
cd frontend
npm install
npm run dev
```
После запуска откройте в браузере: ```http://localhost:5173```
```
├── backend/                 # Бэкенд на C++
│   ├── include/            # Заголовочные файлы
│   ├── src/                # Исходные файлы
│   └── CMakeLists.txt      # Конфигурация сборки
├── frontend/               # Фронтенд на TypeScript
│   ├── src/                # Исходные файлы
│   ├── index.html          # Главная страница
│   ├── package.json        # Зависимости
│   └── vite.config.ts      # Конфигурация Vite
└── README.md
```
