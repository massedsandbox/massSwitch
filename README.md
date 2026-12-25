<div align="center">

<img src="assets/icon.svg" width="112" alt="massSwitch logo">

# massSwitch

### 🔴 Switch. На твоём ПК. 🔵

Нативная реконструкция интерфейса Nintendo Switch для Windows.

![Build](https://img.shields.io/badge/Build-1-00b7b5?style=for-the-badge)
![Platform](https://img.shields.io/badge/Windows-x64%20%7C%20x86-0078D4?style=for-the-badge)
![Engine](https://img.shields.io/badge/C%2B%2B-Native-e60012?style=for-the-badge)

**[🌐 Сайт проекта](https://massedsandbox.github.io/massSwitch/) · [📦 Релизы](https://github.com/massedsandbox/massSwitch/releases) · [⚙️ Сборки](https://github.com/massedsandbox/massSwitch/actions)**

</div>

---

## Знакомый интерфейс. Новая платформа.

massSwitch переносит атмосферу консольного HOME-меню на обычный компьютер — от современных Windows 11 до классической Windows XP.

Это самостоятельное приложение, а не веб-страница или эмулятор консоли.

## ✨ Возможности

| | Возможность | Описание |
|---|---|---|
| 🏠 | HOME | Плитки приложений и плавная прокрутка |
| 🎬 | Анимации | Заставка запуска и переходы интерфейса |
| 👤 | Пользователи | Локальные профили, выбор аккаунта и аватарка Марио |
| 🌗 | Темы | Basic White и Basic Black |
| ⚙️ | Настройки | Локальные параметры интерфейса и пользователей |
| 🌐 | Браузер | Встроенный Microsoft WebView2 |
| ♟️ | massChess | Шахматы внутри стандартной версии |

## 📦 Три версии — один проект

| | Standard | Lite | XP |
|---|:---:|:---:|:---:|
| Windows | 10 / 11 | 7 SP1 | XP SP3 |
| Архитектура | x64 | x86 | x86 |
| Графика | Direct2D | GDI | GDI |
| HOME и профили | ✓ | ✓ | ✓ |
| Светлая и тёмная темы | ✓ | ✓ | ✓ |
| Браузер и massChess | ✓ | — | — |

> Lite и XP используют общий облегчённый движок с целевой частотой 30 FPS. Некоторые элементы интерфейса и настройки упрощены. Совместимость со старыми системами требует дополнительного тестирования.

## 🚀 Быстрый старт

1. Откройте [Releases](https://github.com/massedsandbox/massSwitch/releases) или [GitHub Actions](https://github.com/massedsandbox/massSwitch/actions).
2. Скачайте архив для своей системы и полностью распакуйте его.
3. Запустите соответствующий EXE.

Для встроенного браузера Standard требуется [Microsoft Edge WebView2 Runtime](https://developer.microsoft.com/microsoft-edge/webview2/). Артефакты Actions могут требовать авторизации GitHub.

## 🎮 Управление

| Клавиша | Действие |
|---|---|
| Стрелки | Навигация |
| Enter | Выбор |
| Esc | Назад / выход из браузера |

## 🛠️ Технологии

- C++17 и Win32
- Direct2D / DirectWrite — стандартная версия
- GDI — облегчённые x86 версии
- WebView2 — встроенный браузер
- GitHub Actions — автоматическая компиляция

## 📂 Структура проекта

```text
massSwitch/
├── assets/             # Иконка и ресурсы
├── src/
│   ├── main.cpp        # Standard x64
│   ├── browser.h       # Встроенный браузер
│   └── legacy.cpp      # Lite и XP x86
├── docs/               # Сайт проекта
└── .github/workflows/  # Автоматические сборки
```

## ⚠️ Статус проекта

**Build 1** — экспериментальный выпуск. Не все функции оригинальной консоли реализованы. massSwitch не запускает коммерческие игры Nintendo Switch и не предоставляет доступ к Nintendo eShop или Nintendo Switch Online.

Независимый фанатский проект, не связанный с Nintendo. Названия и товарные знаки принадлежат соответствующим правообладателям.

---

<div align="center">

### С любовью, massProject. ❤️

**[massSwitch](https://github.com/massedsandbox/massSwitch) · [massPS4](https://github.com/massedsandbox/massPS4) · [massPS5](https://github.com/massedsandbox/massPS5) · [massXbox360](https://github.com/massedsandbox/massXbox360) · [massChess](https://github.com/massedsandbox/massChess)**

</div>
